#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/collision.h"
#include "structs/particle.h"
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
#include "game/moby.h"
#include "game/collision.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/animation.h"
#include "globals/hero_part_state.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_shot_model_id_l26 __attribute__((sda));
extern int g_ripple_surfaces_l26 __attribute__((sda)), g_ripple_surface_count_l26 __attribute__((sda));
extern CollisionHit g_collision_hit_l26;
extern WeaponRow g_weapon_table_l26[];

extern ScenePlaybackState g_scene_playback_state_l26;
extern int g_current_map_index[] __attribute__((sda));
extern float g_part_offset_positions[][4] SDATA(D_L26_001A9450);
/* Min/max pairs: the first three lower bounds are read through $gp, every other bound absolute.
   The upper bounds are the second words of their pairs ([1]); the offset form keeps those absolute
   macro loads out of call delay slots, as in retail. */
extern float g_part_acceleration_params[] __attribute__((sda));
extern float g_part_acceleration_params_gp SDATA(D_L26_001A9420);
extern unsigned int g_part_color_range[] __attribute__((sda));
extern unsigned int g_part_color_range_gp SDATA(D_L26_001A9428);
extern int g_part_kind_range[] __attribute__((sda));
extern int g_part_kind_range_gp SDATA(D_L26_001A9430);
extern int g_part_duration_range[] __attribute__((sda));
extern int g_part_size_range[] __attribute__((sda));

/* Walks the hero's part objects (sets flag 0x800 on id 0xE29, calls ship_update_parts for id 0xD54,
   passes id 4000 objects with private data to moby_pulse_glow) and, while g_current_map_index is 26, the
   hero mode is 0 and its timer below 260, emits eight particles from part 3's transform with
   ranged colour, kind, duration and size. */
void hero_update_part_objects(void) {
    Vec4 transform[4];
    Vec4 position;
    Vec4 velocity;
    Vec4 acceleration;
    ScenePlaybackState *hero;
    char **slot;
    char *object;
    Particle *effect;
    unsigned int color;
    int kind;
    int duration;
    int size;
    int i;
    int j;
    int flags = -1;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l26.count; i++) {
        hero = &g_scene_playback_state_l26;
        slot = (char * *)&hero->objects[i];
        object = *slot;
        if (object && ((Moby *)object)->oclass == MOBY_CLASS_SCENE_ACTOR) {
            ((Moby *)object)->flags |= 0x800;
        }
        if (((Moby *)object)->oclass == MOBY_CLASS_PLAYER_SHIP) ship_update_parts(object);
        if (object && ((Moby *)object)->oclass == MOBY_CLASS_TV_SCREENS && ((Moby *)object)->pvars)
            moby_pulse_glow(object, (float *)(((Moby *)object)->pvars + 0xC),
                              (int)0x80AAAAD2, (int)0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY && g_scene_playback_state_l26.selected == 0 && g_scene_playback_state_l26.frame < 260) {
        object = g_scene_playback_state_l26.objects[3];
        moby_transform_joint_point(object, 0, transform);
        object += 0x10;
        qcopy((transform + 3), object);
        for (j = 0; j < 8; j++) {
            transform_vector(&position, g_part_offset_positions[j & 1], transform);
            vec_scale_to_length(&velocity, transform, PER_SEC(4));
            velocity.f[3] = g_part_acceleration_params_gp;
            qzero_nc(&acceleration);
            acceleration.f[3] = g_part_acceleration_params[1];
            color = FastTweenColor(g_part_color_range_gp, g_part_color_range[1], math_random_float_range(0.0f, 1.0f));
            {
                unsigned int rgb = color & 0xFFFFFF;
                kind = math_random_int_range(g_part_kind_range_gp, g_part_kind_range[1]);
                duration = math_random_int_range(g_part_duration_range[0], g_part_duration_range[1]);
                size = math_random_int_range(g_part_size_range[0], g_part_size_range[1]);
                effect = part_spawn_trail(&position, &velocity, &acceleration, color, rgb,
                                       kind, duration, size, flags);
                if (effect) effect->draw_range = FloatToInt(2.0f) - 16;
            }
        }
    }
}

/* Samples the record's plane at its own position and returns the resident height. */
float coll_sample_height_at_position(Moby *moby, void *plane_in, void *plane_out) {
    float sample[4];

    FastVecSub(sample, plane_in, moby->position);
    vec_transform_by_object_or_given(moby, sample, sample, plane_out);
    return fast_arc_tan(sample[0], sample[1]);
}

/* Scales the three vertices of the record's triangle, ordering the middle pair
   by the caller's flag. */
void vec_scale_triangle_vertices(u8 *tri, int swap_order) {
    vec_scale_to_length(tri, tri, 1.0f);
    if (swap_order != 0)
        FastVecCross(tri + 0x10, tri + 0x20, tri);
    else
        FastVecCross(tri + 0x10, tri, tri + 0x20);
    vec_scale_to_length(tri + 0x10, tri + 0x10, 1.0f);
    FastVecCross(tri + 0x20, tri + 0x10, tri);
}

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l26(Moby *moby) {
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
        (&g_weapon_table_l26[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l26, g_ripple_surface_count_l26, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->flight = 1;
            vec_clear_128(vars->velocity);
            vars->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_collision_hit_l26.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l26 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l26.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left <= 0x121) {
                    model = g_collision_hit_l26.moby;
                    if (((int)model->update) != g_shot_model_id_l26 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        moby->command = 1;
                        qcopy(moby->position, &g_collision_hit_l26.point);
                        reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l26.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l26.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l26.surface >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &g_collision_hit_l26.point);
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l26.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l26.normal, 1.0f);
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
void bomb_glove_shot_update_plain_l26(Moby *moby) {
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
    frame.packet.damage = (&g_weapon_table_l26[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        hit = g_collision_hit_l26.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l26.moby;
                if (((int)model->update) != g_shot_model_id_l26 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    moby->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l26.point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l26.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l26.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l26.surface > 0) {
                moby->command = 1;
                qcopy(position, &g_collision_hit_l26.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l26.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l26.normal, 1.0f);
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

/* Implemented in looping_effect_update.c. */
