#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "pvars/path_follower_ai.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/armed_enemy.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "globals/sky_entry.h"
extern void AttachManipulator(struct Moby *moby, u32 joint_id, struct Manipulator *part);
extern void DeleteMoby(void *object);
extern void moby_copy_joint_transform_to_object(struct Moby *source, struct Moby *dest, int joint_index,
    int flip_mask);
extern float moby_get_anim_value(struct Moby *moby);
extern void moby_set_anim_type_three(void *moby, int unused_a1, int unused_a2);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);
extern void *moby_spawn_scaled_effect(void *data, float scale);
extern int moby_step_controller(struct Moby *self, void *target, float amount);
#include "game/math.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "pvars/bomb_glove_shot.h"

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_debris_model_id_l02 __attribute__((sda));
extern int g_ripple_surfaces_l02 __attribute__((sda)), g_ripple_surface_count_l02 __attribute__((sda));
extern CollisionHit g_collision_hit_l02;
extern WeaponRow g_weapon_table_l02[];

extern int coll_sweep_from_object(char *, void *, float, int, float, float, int, int, int);

extern void armed_enemy_release_held_object(Moby *, VecQuad *);

extern void enemy_release_effect_record(char *);

extern int armed_enemy_has_partner_in_group(char *);

extern void moby_set_controller_speed_limits(float, float, float, float);

/* Stores the quadword the caller passes into the record at +0xF0. */
/* path_enemy_start_fall is a near miss: nonmatching/levels/func_L02_003CADA8.c */
/* Stores the quadword the caller passes into the record at +0xB0. */
/* platform_start_fall is a near miss: nonmatching/levels/func_L02_003D01F0.c */
/* Callers also supply a candidate pointer; this predicate only inspects arg0. */
/* Tells whether the enemy is holding its extra object and is in one of its attack states. */
int armed_enemy_is_holding_in_attack(Moby *self, void *candidate) {
    int result = 0;
    if ((int)((ArmedEnemyVars *)self->pvars)->child != 0) {
        unsigned char state_byte = self->state;
        if (state_byte == 0x13 || state_byte == 4 || self->behavior == ARMED_ENEMY_FIGHTS ||
            state_byte == 0x10 || state_byte == 0x11 || state_byte == 0x12)
            result = 1;
    }
    return result;
}

/* Walks the enemy along its path toward a point and turns it to face the way it is going. Returns the path result. */
int enemy_follow_path_toward_point(Moby *self, int target_point) {
    float turn_angle;
    PathFollowerAiVars *state = self->pvars;
    int result = ComputeRegionRouteHeading(self->position, target_point, &turn_angle, state->route_nodes, state->route_length,
                              &state->route_node, &state->route_next, 0.0f, state->move.radius);
    moby_step_controller(self, target_point, turn_angle);
    return result;
}

/* Sends the enemy back to its idle pose, with or without its held object. */
void armed_enemy_return_to_idle(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    if ((int)(void *)state->child != 0) {
        moby_set_state(self, 4, ARMED_ENEMY_WANDERS);
        if (self->next_seq != 0)
            anim_start_blended(self, 0, 0, 0xA);
    } else {
        moby_set_state(self, 5, ARMED_ENEMY_WANDERS);
        if (self->next_seq != 1)
            anim_start_blended(self, 1, 0, 0xA);
    }
}

/* End-of-frame upkeep for the enemy: counts timers, moves the held object and checks for hits. */
void armed_enemy_finish_frame(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    FastDecTimer(&state->timer);
    if (self->state_time < 0xFFFF)
        self->state_time++;
    if ((int)(void *)state->child != 0) {
        moby_copy_joint_transform_to_object(self, state->child, 2, 0);
        state->child->flags &= 0xFFFD;
    }
    joint_turn_set_cheat_scale(self, &state->joint4_turn, 4, 1, 3.5f);
    coll_sweep_from_object(self, self->position, 1.5f, 0x4000000, 1.0f, 1.0f, 0, 1, 0);
}

extern void refresh_moby_spatial_bounds(char *);

/* Creates the extra object (moby class 2520) the enemy carries and copies the enemy's settings to it. */
void armed_enemy_spawn_held_object(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    state->child = CreateMoby(0x9D8 /* moby class 2520 */);
    if ((void *)state->child != 0) {
        state->child->update_dist = self->update_dist;
        state->child->draw_dist = (u16)self->draw_dist;
        state->child->in_view = 1;
        state->child->light =
            self->light;
        refresh_moby_spatial_bounds((void *)state->child);
        state->child->collision = 0;
        *(int *)(state->child->pvars + 0x3C) = 1;
    }
}

typedef struct {
    float x, y, z, w;
    float pad[12];
} Record40;

/* sda in this -G0 unit gives retail's macro load (`lui $r,%hi ; lw $r,%lo($r)`, one register); a plain
   declaration splits it into two registers and interleaves the loads. */
extern SkyEntry *g_tie_table_l02 __attribute__((sda));

extern SkyEntry *g_tie_table_end_l02 __attribute__((sda));

extern Record40 *g_tfrag_render_data_l02 __attribute__((sda));

extern int g_sky_wide_record_count __attribute__((sda));

/* Walks the two record tables and shifts each record's x by one period (2000, and 2048000 for the
   second table, whose limit is scaled by 1024): down while x > 0 for the records on the flagged side
   of the limit (z below it when flag is set), up while x < 0 for the others. */
/* Shifts the sky and track records sideways by one full period so they wrap around, depending on which side of the limit they are on. */
void sky_shift_records_by_period(int flag, float limit) {
    SkyEntry *record;
    int i;

    for (record = g_tie_table_l02; record != g_tie_table_end_l02; record++) {
        int flagged = record->unk_008 < limit ? flag : !flag;

        if (flagged) {
            if (record->unk_000 > 0.0f)
                record->unk_000 -= 2000.0f;
        } else {
            if (record->unk_000 < 0.0f)
                record->unk_000 += 2000.0f;
        }
    }
    limit *= 1024.0f;
    for (i = 0; i < g_sky_wide_record_count; i++) {
        Record40 *wide_record = &g_tfrag_render_data_l02[i];
        int flagged = wide_record->z < limit ? flag : !flag;

        if (flagged) {
            if (wide_record->x > 0.0f)
                wide_record->x -= 2048000.0f;
        } else {
            if (wide_record->x < 0.0f)
                wide_record->x += 2048000.0f;
        }
    }
}

/* Multiplies two 3x3 rotation matrices and keeps the fourth column of the result unchanged. */
ASM_FUNC("asm/levels", mat_multiply_rotation);


extern ScenePlaybackState g_scene_playback_state_l02;

/* sda in this -G0 unit gives the bare-symbol load: retail has it as `lui`/`lw` after the loop and,
   as the filler of the first branch's delay slot, as the one-instruction `$gp` form gas makes of
   it there. */
extern int g_current_map_index __attribute__((sda));

extern void cutscene_draw_intro_overlays(void *);

/* Walks the level's list of mobs (the same walk as level_update_mob_list_by_type): the ones of type 0xE29 get
   the 0x800 flag, the ones of type 0xD54 are handed to ship_update_parts and the ones of type 0xFA0
   that hold a 0x68 pointer give that pointer's block (from +0xC) to moby_pulse_glow; the 0xD54
   test reads the type without the null check, as retail does. When the game state is 2 and the
   list's word at +0x30 is 2 as well, it then queues cutscene_draw_intro_overlays. */
/* Goes through every moby in the level and flags, updates or sets up the special ones, then queues the intro overlay. */
void level_update_moby_list_effects(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l02.count; i++) {
        Moby *mob = g_scene_playback_state_l02.objects[i];

        if (mob != 0 && mob->oclass == MOBY_CLASS_SCENE_ACTOR)
            mob->flags |= 0x800;
        if (mob->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(mob);
        if (mob != 0 && mob->oclass == MOBY_CLASS_TV_SCREENS && mob->pvars != 0)
            moby_pulse_glow(mob, (u8 *)mob->pvars + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_scene_playback_state_l02.selected == 2)
        gfx_add_draw_callback_first(cutscene_draw_intro_overlays, 0);
}

/* Projects the sky effects to the screen and submits them for drawing. */
ASM_FUNC("asm/levels", gfx_draw_sky_effects);

ASM_FUNC("asm/levels", _ssp_load_tex);

/* A Bomb Glove bomb in the air: it falls, leaves a trail and goes off when it hits something or its time is up. In water it makes a splash and sinks. */
void bomb_glove_shot_update_l02(Moby *moby) {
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
        (&g_weapon_table_l02[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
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
            RippleDisturb(g_ripple_surfaces_l02, g_ripple_surface_count_l02, 1,
                moby->position[0], moby->position[1], 0.5f, -0.35f);
            vars->flight = 1;
            vec_clear_128(vars->velocity);
            vars->velocity[2] = -PER_SEC(1.5f);
            frame.position.f[0] = moby->position[0];
            frame.position.f[1] = moby->position[1];
            frame.position.f[2] = g_collision_hit_l02.point.f[2];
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
            /* The hit branch re-reads the &g_collision_hit_l02 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l02.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left <= 0x121) {
                    model = g_collision_hit_l02.moby;
                    if (((int)model->update) != g_debris_model_id_l02 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                        moby->command = 1;
                        qcopy(moby->position, &g_collision_hit_l02.point);
                        reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l02.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l02.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l02.surface >= 1) {
                    moby->command = 1;
                    qcopy(moby->position, &g_collision_hit_l02.point);
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l02.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l02.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        moby->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (moby->command) {
        effect_slot_free(vars->effect_slot);
        part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
    }
}

/* A Bomb Glove bomb in the air, the plain kind: it falls and goes off when it hits something or its time is up. The explosion depends on how long it flew. */
void bomb_glove_shot_update_plain_l02(Moby *moby) {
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
    frame.packet.damage = (&g_weapon_table_l02[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, vars->velocity);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)moby->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    vars->flight++;
    if (CollLine(&frame.old, position, 0x10, moby, &frame.packet)) {
        hit = g_collision_hit_l02.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || vars->time_left < 0x122) {
                model = g_collision_hit_l02.moby;
                if (((int)model->update) != g_debris_model_id_l02 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    moby->command = 1;
                    {
                        void *source = &g_collision_hit_l02.point;
                        void *dest = moby->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l02.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l02.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l02.surface > 0) {
                moby->command = 1;
                qcopy(position, &g_collision_hit_l02.point);
                reflect_vector(&frame.velocity, vars->velocity, &g_collision_hit_l02.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l02.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&vars->time_left)) {
        moby->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, vars->velocity);
    }
    if (moby->command) {
        effect_slot_free(vars->effect_slot);
        if (vars->flight < 20)
            part_spawn_big_explosion(moby, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(moby, &frame.velocity, &frame.normal);
    }
}

extern u16 *g_moby_group_lists_l02[];

/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
extern Moby *g_moby_pool_start_l02[] __attribute__((sda));
extern int g_moby_group_count_l02[] __attribute__((sda));

/* Returns the first entity of the group's id list whose state byte is 0x17, or 0. */
u8 *group_find_entity_in_state(int group) {
    u16 *entry;
    Moby *entity;

    for (entry = g_moby_group_lists_l02[group];
         (u8)group != 0xFF && group <= g_moby_group_count_l02[0] && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == g_moby_group_lists_l02[group]);
         entry++) {
        entity = &g_moby_pool_start_l02[0][*entry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->state == 0x17)
            return entity;
    }
    return 0;
}

/* Resets the actor's aim record and hands its descriptor to the object system. */

extern void armed_enemy_drop_held_and_reset(Moby *, int, int);

/* Picks the idle variant the actor should play, from its distance and heading. */
/* Starts a close-range attack when the target is near and in front. Returns 1 if an attack began. */
int armed_enemy_try_close_attack(Moby *object) {
    ArmedEnemyVars *state = object->pvars;
    float dist;
    float ang;

    if (armed_enemy_has_partner_in_group(object) != 0)
        return 0;
    dist = 100.0f;
    ang = 1.0f;
    if (state->partner != 0) {
        dist = vec_distance_xy(object->position, state->partner->position);
        ang = fast_arc_tan(state->partner->position[0] - object->position[0],
                            state->partner->position[1] - object->position[1]);
    }
    if (dist < 4.0f) {
        if (FastDiffRots(ang, object->rot[2]) < DEG_PER_SEC(900)) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(object, ARMED_ENEMY_LAUGHS, ARMED_ENEMY_GESTURES);
                if (object->next_seq != 7)
                    anim_start_blended(object, 7, 0, 0xA);
            } else if ((int)(void *)state->child != 0) {
                moby_set_state(object, ARMED_ENEMY_ENDS_SWING, ARMED_ENEMY_IS_PUSHED);
                if (object->next_seq != 0xD)
                    anim_start_blended(object, 0xD, 8, 0xF);
            } else {
                moby_set_state(object, ARMED_ENEMY_ENDS_SPIN, ARMED_ENEMY_IS_PUSHED);
                if (object->next_seq != 0xA)
                    anim_start_blended(object, 0xA, 8, 0xF);
            }
            return 1;
        }
    }
    return 0;
}

/* Chooses the variant the actor plays from how far along the path it has come. */
void armed_enemy_update_attack_variant(Moby *object) {
    float start[4], end[4], closest[4], remaining[4], span[4];
    ArmedEnemyVars *state;
    float time, fraction;

    time = moby_get_anim_value(object);
    state = object->pvars;
    if (19.0f <= time && time <= 31.0f) {
        moby_transform_joint_to_world(object, 0, start);
        moby_transform_joint_to_world(object, 1, end);
        coll_project_point_on_segment(closest, start, end, state->partner->position);
        FastVecSub(remaining, closest, end);
        FastVecSub(span, start, end);
        fraction = FastVecLength(remaining);
        fraction /= FastVecLength(span);
        if (fraction < 0.0f)
            fraction = 0.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        if (coll_sweep_from_object(object, closest, fraction * 0.35f + 0.15f, 0x10001, (float)state->info.damage, 1.0f, 0, 1, 0) &&
            state->unk_2F8 == 0) {
            PlayMobySound(5, 0, object);
            state->unk_2F8 = 1;
        }
        coll_sweep_from_object(object, end, 0.5f, 0x10001, (float)state->info.damage, 1.0f, 0, 1, 0);
    }
}

/* `sda` on an array of unknown size: each use is a fresh absolute `lui`/`addiu`, as retail has
   it, where a plain declaration is kept in a saved register across the calls. */
extern Vec4 g_zero_vector_l02 __attribute__((sda));

/* When the actor is drawn and still holds its sub-object, builds a vector from 0.1 and 1/6,
   offsets it by the vector at g_zero_vector_l02 and passes both to part_spawn_flying_fragment with the
   sub-object's +0x10 and +0xF0 records; then releases the sub-object in every case. The
   caller's quadword is copied to the stack (as retail does) and not read again. */
/* Lets go of the object the enemy holds: spawns a small burst for it and frees it. */
void armed_enemy_release_held_object(Moby *self, VecQuad *pos) {
    ArmedEnemyVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0 && (void *)state->child != 0) {
        vec_random_direction(vec, PER_SEC(6), PER_SEC(10));
        FastVecAdd(vec, vec, &g_zero_vector_l02);
        part_spawn_flying_fragment(self, 0x9D8, state->child->position, state->child->rot,
                    0, 0, vec, &g_zero_vector_l02, &g_zero_vector_l02, PER_SEC_SQ(10));
    }
    DeleteMoby(state->child);
    state->child = 0;
}

/* Brings the actor into its armed state and re-registers its sub-object. */
void armed_enemy_setup(Moby *self, int delay) {
    ArmedEnemyVars *state = self->pvars;

    state->partner_state = 0;
    state->info.health = (float)state->info.max_health;
    moby_set_controller_speed_limits(PER_SEC_SQ(20), PER_SEC(6.2f), DEG(0.2f),
                PER_SEC(DEG(1440)));
    moby_set_state(self, ARMED_ENEMY_STANDS, 1);
    if (self->next_seq != 0)
        anim_start_blended(self, 0, 0, 0xA);
    self->collision = self->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    self->death_count = 0;
    self->in_view = 1;
    self->flags = (self->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    armed_enemy_spawn_held_object(self);
    state->delay = delay;
    state->reaction.flags = 0;
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(self, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                    state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if ((void *)state->child != 0) {
        int red, green, blue;

        get_moby_color(self, &red, &green, &blue);
        set_moby_color(state->child, red, green, blue);
    }
}

extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);

/* Re-arms the actor: passes a copy of its sub-object's +0x10 quadword to armed_enemy_release_held_object and,
   while the effect record at +0x290 is not yet set up (byte +0x291 clear), resets and registers
   it, scales it by 0.0001 and starts the effect; then clears the word at +0x98. A clear flag1
   also calls moby_set_anim_type_three; a clear flag2 hands enemy_release_effect_record to part_queue_moby_for_glow,
   otherwise enemy_release_effect_record runs at once. */
/* Puts the enemy down: drops its held object, shrinks its effect and hides it. */
void armed_enemy_drop_held_and_reset(Moby *self, int flag1, int flag2) {
    ArmedEnemyVars *state = self->pvars;
    float vec[4];

    if ((void *)state->child != 0) {
        vec_copy(vec, state->child->position);
        armed_enemy_release_held_object(self, (VecQuad *)vec);
    }
    if (state->joint3_part.attached == 0) {
        FastMemSet(&state->joint3_part, 0, 0x40);
        AttachManipulator(self, 3, &state->joint3_part);
        state->joint3_part.scale.f[0] = state->joint3_part.scale.f[1] = state->joint3_part.scale.f[2] = 0.0001f;
        state->joint3_part.scale_on = 1;
        vec_random_direction(vec, PER_SEC(1), PER_SEC(3));
        part_spawn_masked_debris(self, 0x20, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    self->collision = 0;
    if (flag1 == 0)
        moby_set_anim_type_three(self, 0, -1);
    if (flag2 == 0)
        part_queue_moby_for_glow(self, 0, enemy_release_effect_record);
    else
        enemy_release_effect_record(self);
}

/* Same body as actor_pick_approach_point, with this function's own callees. */
/* Picks a random spot a few steps away from the target point for the enemy to walk to. */
void armed_enemy_pick_point_near_target(Moby *self, float *target_point) {
    ArmedEnemyVars *state;
    float angle;
    float radius;

    angle = fast_arc_tan(self->position[0] - target_point[0],
                          self->position[1] - target_point[1]);
    angle += math_random_float_range(-DEG(45), DEG(45));
    radius = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    state = self->pvars;
    qcopy(state->goal, target_point);
    state->goal[0] += radius * FastCos(angle);
    state->goal[1] += radius * FastSin(angle);
}
