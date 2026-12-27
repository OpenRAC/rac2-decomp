#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/animation.h"

/* Small-data controls: the four measured globals the level's script hooks share. */
extern s32 g_arena_intro_script_handle_a __attribute__((sda));

extern s32 g_arena_intro_script_handle_b __attribute__((sda));

extern s32 g_arena_intro_script_handle_c __attribute__((sda));

extern s32 g_arena_intro_script_handle_d __attribute__((sda));

extern void SetCamera5Mode(s32, s32);

extern u32 g_cinematic_phase_flag_l11[1];

extern CameraSystem g_camera_l11;

extern u8 *g_moby_pool_start_l11[3] __attribute__((sda));

extern u8 *g_moby_group_lists_l11[];

/* One class record of the measured class table: six halfwords, then the two flag
   bytes at 0x14 and 0x15.  The record is 26 bytes long. */
typedef struct {
    s16 half[6];
    u8 pad0[8];
    u8 flag14;
    u8 flag15;
    u8 pad1[4];
} JobaClassRecordView;

typedef struct {
    s32 count;
    JobaClassRecordView *records;
} JobaClassTableView;

/* The class table itself: an array of pointers to the per-class entries. */
extern u32 g_arena_challenge_table_2_l11 __attribute__((sda));

/* Checks the state's six counters against the class record and reports whether the
   class may still be used. */
/* Tells whether the current wave is finished: all fighters of the wave were used and none are left alive. */
s32 arena_is_wave_complete_l11(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->challenge;
    s32 cls = state->wave;
    JobaClassTableView *entry = ((JobaClassTableView **)&g_arena_challenge_table_2_l11)[index];
    JobaClassRecordView *rec = &entry->records[cls];
    u32 *counters = (u32 *)state->placed;
    s32 same = 1;
    s32 i;
    s32 result;
    for (i = 0; i < 6; i++) {
        same &= (counters[i] == (u32)rec->half[i]);
    }
    if (rec->flag14 != 0) {
        same &= (u32)state->placed[6];
    }
    if (rec->flag15 != 0) {
        same &= (u32)state->placed[7];
    }
    result = 0;
    if (state->enemies_left == 0) {
        if (same != 0) {
            result = 1;
        }
    }
    return result;
}

/* The group count and the entity table's base, as the walks below reach them: the count through
   $gp, the base as a bare symbol (a three-word `sda` array keeps the `lui`/`lw` pair). */
extern s32 g_moby_group_count_l11 __attribute__((sda));

extern Moby *D_L11_001B359C_abs[3] __attribute__((sda));

extern s32 arena_is_entity_far_in_direction(u8 *);


/* Claims the slot at the state's count (+0x18C) in its 0x120 table: an empty slot is taken as it
   is, a filled one only when moby_has_free_child_slot_state2 refuses its entity and the count is still below
   the class record's limit (byte 0x16), which then advances. The slot gets the first entity of the
   group's id list (state word 0xC4) that arena_is_entity_far_in_direction and moby_has_free_child_slot_state2 both accept;
   when the slot is still empty after that walk, the first entity that moby_has_free_child_slot_state2 accepts
   and that lies more than 30.0 from g_hero_position takes it. The table address is formed at each use
   (retail does), which lets GCSE hoist it ahead of the first walk. */
/* Picks the next fighter that will lead the current squad. */
void arena_choose_next_squad_member(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    JobaClassTableView *entry = ((JobaClassTableView **)&g_arena_challenge_table_2_l11)[state->challenge];
    JobaClassRecordView *rec = &entry->records[state->wave];
    u8 *slot = *(u8 **)((u8 *)state + (state->spawn_slot << 2) + 0x120);
    s32 ok = 0;
    u16 *listStart;
    u8 **slots;
    u16 *cursor;
    Moby *member;

    if (slot != 0) {
        if (moby_has_free_child_slot_state2(slot) == 0 && state->spawn_slot < *((u8 *)rec + 0x16) - 1) {
            ok = 1;
            state->spawn_slot = state->spawn_slot + 1;
        }
    } else {
        ok = 1;
    }
    if (ok) {
        if (*(s32 *)((u8 *)state + 0xC4) == 0xFF)
            return;
        listStart = (u16 *)g_moby_group_lists_l11[*(s32 *)((u8 *)state + 0xC4)];
        if (listStart == 0)
            return;
        for (cursor = listStart; (*(s32 *)((u8 *)state + 0xC4) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + 0xC4) <= g_moby_group_count_l11 && cursor != 0 &&
                    ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[*(s32 *)((u8 *)state + 0xC4)]);
             cursor++) {
            member = &D_L11_001B359C_abs[0][*cursor & 0x7FFF];
            if (member == 0)
                break;
            if (arena_is_entity_far_in_direction(member)) {
                if (moby_has_free_child_slot_state2(member)) {
                    slots = (u8 **)state->enemy_counts;
                    *(u8 **)((u8 *)slots + (*(s32 *)((u8 *)state + 0x18C) << 2)) = member;
                    break;
                }
            }
        }
        slots = (u8 **)state->enemy_counts;
        if (*(u8 **)((u8 *)slots + (*(s32 *)((u8 *)state + 0x18C) << 2)) == 0) {
            for (cursor = (u16 *)g_moby_group_lists_l11[*(s32 *)((u8 *)state + 0xC4)];
                 (*(s32 *)((u8 *)state + 0xC4) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + 0xC4) <= g_moby_group_count_l11 && cursor != 0 &&
                 ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[*(s32 *)((u8 *)state + 0xC4)]);
                 cursor++) {
                member = &D_L11_001B359C_abs[0][*cursor & 0x7FFF];
                if (member == 0)
                    break;
                if (moby_has_free_child_slot_state2(member)) {
                    if (vec_distance_xy(member->position, g_hero.motion.pos) > 30.0f) {
                        slots = (u8 **)state->enemy_counts;
                        *(u8 **)((u8 *)slots + (*(s32 *)((u8 *)state + 0x18C) << 2)) = member;
                        return;
                    }
                }
            }
        }
    }
}

/* The four angle and length constants the script reads through $gp. */
extern f32 g_arena_fighter_param_min __attribute__((sda));

extern f32 g_arena_fighter_param_max __attribute__((sda));

extern f32 g_arena_fighter_turn_step __attribute__((sda));

extern f32 g_arena_fighter_velocity_scale __attribute__((sda));

extern u8 *arena_get_center_point(u8 *);

extern void enemy_init_state(char *, int, int);

extern void security_robot_init(char *, int, int);

extern void smasher_robot_init(char *, int, int);

extern void flamethrower_robot_init(char *, int, int);

extern void drone_init_state(char *, int, int);

/* arms the script bridge over the measured buffers and starts it on the shared slot */
/* Starts the short intro script that moves the camera. */
void arena_start_intro_script(void) {
    s32 buffer[4];
    vec_clear_128(buffer);
    SetCamera5Pose(&g_arena_intro_script_handle_c, &g_arena_intro_script_handle_d, 1, 0, 0);
    SetCamera5Mode(2, 0x168);
    object_copy_vector_to_selected(&g_arena_intro_script_handle_a);
    cam_set_state_rotation(&g_arena_intro_script_handle_b);
}

/* Turns the script's angle around the actor and hands the result to the level's
   helpers when the angle is small enough. */
/* Keeps the intro script going and changes the arena state once the camera has turned far enough. */
void arena_update_intro_script(Moby *obj) {
    s32 objState;

    g_cinematic_phase_flag_l11[0] = 1;
    if (fast_vec_dist((unsigned char *)g_camera_l11.pos, &g_arena_intro_script_handle_a) < 0.01f) {
        objState = obj->state;
        if (objState == 4) {
            moby_set_state(obj, 7, -1);
        } else if (objState == 5) {
            moby_set_state(obj, 6, -1);
        }
        SetCamera5Mode(1, 0);
        object_copy_vector_to_selected(&g_arena_intro_script_handle_a);
        cam_set_state_rotation(&g_arena_intro_script_handle_b);
    }
}

/* Turns the script's angle around the actor, hands the result to the level's helpers
   and counts the class the script's identifier names. */
/* Places a fighter in the arena, turns it toward the middle and starts it. It also counts the fighter as used. */
s32 arena_place_and_start_fighter(Moby *object, Moby *fighter) {
    JobaArenaVars *state = object->pvars;
    f32 turnStep = g_arena_fighter_turn_step;
    f32 value;

    value = FastAddRotations(state->turn_phase, turnStep);
    state->turn_phase = value;
    value = FastCos(value);
    fighter->position[0] = g_arena_fighter_velocity_scale * value;
    value = FastSin(state->turn_phase);
    fighter->position[1] = g_arena_fighter_velocity_scale * value;
    FastVecAdd(fighter->position, fighter->position, arena_get_center_point(object));
    fighter->position[2] = math_random_float_range(g_arena_fighter_param_min, g_arena_fighter_param_max);
    fighter->rot[1] = -DEG(90);
    *(s32 *)((char *)fighter + 0xF0) = 0;
    fighter->rot[2] = state->turn_phase;
    euler_rotation_basis(fighter->rot_rows, fighter->rot);
    switch (fighter->oclass) {
    case 0xD98 /* Joba security robot */:
        security_robot_init(fighter, 0, 1);
        state->placed[0] += 1;
        break;
    case 0xDCF /* Joba smasher robot */:
        smasher_robot_init(fighter, 0, 1);
        state->placed[1] += 1;
        break;
    case MOBY_CLASS_FLAMETHROWER_ROBOT:
        flamethrower_robot_init(fighter, 0, 1);
        state->placed[2] += 1;
        break;
    case MOBY_CLASS_DRONE:
        drone_init_state(fighter, 0, 1);
        state->placed[3] += 1;
        break;
    case MOBY_CLASS_FLYING_ENEMY_2:
        enemy_init_state(fighter, 0, 1);
        state->placed[5] += 1;
        break;
    }
    return 1;
}

/* The group count once more, read bare (`lui`/`lw`) in these walks, under a second name: the
   scalar above is read through $gp. */
extern s32 D_L11_001B35B8_1[] __attribute__((sda));
extern f32 g_arena_spawn_time_scale __attribute__((sda));
extern f32 g_arena_spawn_angle_scale __attribute__((sda));

/* Leaves the function when the group is 0xFF or empty; the braces it opens close in END_IDS. */
#define FOR_EACH_ID(p, off) \
    if (*(s32 *)((u8 *)state + off) == 0xFF) \
        return; \
    { u16 *q = (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]; \
    if (q == 0) \
        return; \
    for (p = q; (*(s32 *)((u8 *)state + off) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + off) <= D_L11_001B35B8_1[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[*(s32 *)((u8 *)state + off)]); \
         p++)
#define END_IDS }
/* One half: collect the entities of group OFF for which moby_is_state_six holds (counting the
   others in m), then, up to 1000 passes over the group at state word 0x17C while m is below
   the record's limit, hand one collected entity at a time to teleporter_bind_captured_object with an entity
   of that group. */
#define HALF(limit, off) \
    { \
        s32 n, m, i, k; \
        if (*(s16 *)(rec + (limit)) != 0) { \
            m = 0; \
            n = 0; \
            for (k = 15; k >= 0; k--) \
                buf[k] = 0; \
            FOR_EACH_ID(p, off) { \
                e = D_L11_001B359C[0] + ((*p & 0x7FFF) << 8); \
                if (e == 0) \
                    break; \
                if (moby_is_state_six(e) == 0) { \
                    m++; \
                } else { \
                    buf[n] = e; \
                    n++; \
                } \
            } END_IDS \
            if (n != 0) { \
                for (i = 0; i < 1000 && m < *(s16 *)(rec + (limit)); i++) { \
                    FOR_EACH_ID(p, 0x17C) { \
                        e = D_L11_001B359C[0] + ((*p & 0x7FFF) << 8); \
                        if (e == 0) \
                            break; \
                        if (n <= 0) \
                            break; \
                        if (moby_is_state_one_cleared_vars(e) != 0 && math_random_int_below(6) == 0) { \
                            n--; \
                            teleporter_bind_captured_object(e, buf[n], g_arena_spawn_time_scale * PER_SEC(1), \
                                              g_arena_spawn_angle_scale * DEG_PER_SEC(1)); \
                            m++; \
                            break; \
                        } \
                    } END_IDS \
                } \
            } \
        } \
    }

/* For each of the object's two groups (state words 0x178 and 0x174), gathers the entities
   moby_is_state_six accepts and counts the ones it refuses; then, while that count is below the
   limit of the class record the state names (the halfword at 0x10, at 0x12 for the second
   group), hands the gathered entities, last first, to teleporter_bind_captured_object together with entities
   of the group at state word 0x17C. */
/* Hands waiting fighters to their spawn points until enough of each group are in the arena. */
void arena_assign_fighters_to_spawns(Moby *object) {
    JobaArenaVars *state = object->pvars;
    JobaClassTableView *entry =
        ((JobaClassTableView **)&g_arena_challenge_table_2_l11)[state->challenge];
    u8 *rec = (u8 *)&entry->records[state->wave];
    u8 *buf[16];
    u16 *p;
    u8 *e;

    HALF(0x10, 0x178)
    HALF(0x12, 0x174)
}

extern const f32 g_joba_arena_cam_a_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_a_height __attribute__((sda));
extern const f32 g_joba_arena_cam_a_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_b_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_b_height __attribute__((sda));
extern const f32 g_joba_arena_cam_b_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_c_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_c_height __attribute__((sda));
extern const f32 g_joba_arena_cam_c_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_d_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_d_height __attribute__((sda));
extern const f32 g_joba_arena_cam_d_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_e_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_e_height __attribute__((sda));
extern const f32 g_joba_arena_cam_e_z_ofs __attribute__((sda));

/* The object state's guide vector (state +0x170), allocated while the mode byte is 8 or 9:
   it is set from one of five read-only small-data vectors chosen by the target's class. */

/* Sets the point the camera guide follows, depending on which kind of boss is fighting. */
void arena_update_camera_guide(Moby *obj) {
    JobaArenaVars *s = obj->pvars;

    if (obj->state == 8 || obj->state == 9) {
        if (s->camera_guide == 0) {
            s->camera_guide = cam_alloc_override_slot(5);
        } else if ((void *)s->boss != 0) {
            if (s->watched_enemy == 0) {
                (s->camera_guide->dist = g_joba_arena_cam_a_dist, s->camera_guide->height = g_joba_arena_cam_a_height, s->camera_guide->z_ofs = g_joba_arena_cam_a_z_ofs);
                return;
            }
            if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_ROTOR_GROUP_STATE)
                (s->camera_guide->dist = g_joba_arena_cam_c_dist, s->camera_guide->height = g_joba_arena_cam_c_height, s->camera_guide->z_ofs = g_joba_arena_cam_c_z_ofs);
            if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_TUMBLE_AND_FIRE_STATES)
                (s->camera_guide->dist = g_joba_arena_cam_e_dist, s->camera_guide->height = g_joba_arena_cam_e_height, s->camera_guide->z_ofs = g_joba_arena_cam_e_z_ofs);
            else if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_ARACHNOID)
                (s->camera_guide->dist = g_joba_arena_cam_d_dist, s->camera_guide->height = g_joba_arena_cam_d_height, s->camera_guide->z_ofs = g_joba_arena_cam_d_z_ofs);
        } else if (obj->state == 9) {
            (s->camera_guide->dist = g_joba_arena_cam_b_dist, s->camera_guide->height = g_joba_arena_cam_b_height, s->camera_guide->z_ofs = g_joba_arena_cam_b_z_ofs);
            if (g_hero.motion.pos[2] > ((f32 *)arena_get_center_point(obj))[2] + 16.0f) {
                if (obj->state_time < 500)
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG(10), 0.0f);
                else
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG_PER_SEC(30), 0.0f);
            }
        } else {
            (s->camera_guide->dist = g_joba_arena_cam_a_dist, s->camera_guide->height = g_joba_arena_cam_a_height, s->camera_guide->z_ofs = g_joba_arena_cam_a_z_ofs);
        }
    } else {
        cam_end_override(((f32 *)s->camera_guide));
        s->camera_guide = 0;
    }
}
