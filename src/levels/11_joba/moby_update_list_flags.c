#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/animation.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shot_model_id_l11 __attribute__((sda));
extern int g_ripple_surfaces_l11 __attribute__((sda)), g_ripple_surface_count_l11 __attribute__((sda));
extern CollisionHit g_collision_hit_l11;
extern WeaponRow g_weapon_table_l11[];


extern MobList g_scene_playback_state;
extern int g_current_map_index __attribute__((sda));
extern void level_start_progress_cue(void *);

/* Walks the level's list of mobs like level_update_moby_list_effects; when the game state is 0xB and the
   list's word at +0x30 is 2 it queues level_start_progress_cue. */
/* Goes through all the objects in the level every frame and flags or updates a few special
   kinds, such as the TV screens. */
void moby_update_list_flags(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state.count; i++) {
        Moby *mob = g_scene_playback_state.mobs[i];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && mob->pvars != 0)
            moby_pulse_glow(mob, (unsigned char *)(unsigned int)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_JOBA && g_scene_playback_state.mode == 2)
        gfx_add_draw_callback_first(level_start_progress_cue, 0);
}


/* Checks a movement from an object toward a point, using the vector between them. */
int coll_check_move_to_point(Moby *moby, void *destination)
{
    char *position = moby->position;
    float offset[4];

    FastVecSub(offset, destination, position);
    return coll_update_controller(moby, position, offset);
}


/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l11(Moby *moby) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BombGloveShotVars *vars = moby->pvars;
    char *position = moby->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, vars->velocity, position);
    part_steer_effect_direction(vars->effect_slot, vars->velocity, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(vars->velocity, vars->velocity);
    vec_add_object_direction_scaled(position, vars->velocity, PER_SEC_SQ(11));
    part_emit_sparkle(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l11[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        if (!GetCollHitMaterial() && vars->velocity[2] < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l11, g_ripple_surface_count_l11, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->flight = 1;
            vec_clear_128(vars->velocity);
            vars->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_collision_hit_l11.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, PER_SEC(3));
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l11 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l11.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left <= 0x121) {
                    model = g_collision_hit_l11.moby;
                    if (((int)model->update) != g_shot_model_id_l11 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        moby->command = 1;
                        qcopy(moby->position, &g_collision_hit_l11.point);
                        reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l11.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l11.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l11.surface >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &g_collision_hit_l11.point);
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l11.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l11.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (moby->command) {
        effect_slot_free(vars->effect_slot);
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l11(Moby *moby) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BombGloveShotVars *vars = moby->pvars;
    char *position = moby->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, vars->velocity);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(moby);
    frame.packet.source = moby;
    frame.packet.flags = 0x830000;
    if (vars->time_left < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l11[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        hit = g_collision_hit_l11.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l11.moby;
                if (((int)model->update) != g_shot_model_id_l11 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    moby->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l11.point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l11.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l11.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l11.surface > 0) {
                moby->command = 1;
                qcopy(position, &g_collision_hit_l11.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l11.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l11.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        moby->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (moby->command) {
        effect_slot_free(vars->effect_slot);
        if (vars->flight < 20)
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(moby, &frame.velocity, &frame.normal);
    }
}
