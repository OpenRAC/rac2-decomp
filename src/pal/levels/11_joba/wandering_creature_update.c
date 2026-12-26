#include "common.h"
#include "pvars/joba_wandering_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern int g_enemy_freeze_flag[];
extern unsigned int g_pad_held_flags __attribute__((nosda));
extern int *g_path_l11_table[];
extern float g_wander_angle_param __attribute__((sda));
extern float g_wander_angle_speed __attribute__((sda));
extern int g_creature_burst_count;
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void math_random_planar_offset(float *, float);
extern void FastVecAdd(float *, float *, float *);
extern void moby_set_state(u8 *, int, int);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int math_random_int_range(int, int);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern int hero_set_control_motion_and_step(char *, void *);
extern float MobySpringTurn(void *, float *, float, float, float, float);
extern void DeleteMoby(void *);
extern float fast_arc_tan(float, float);
extern void math_update_wrapped_angle_offset(float *, float *, float *, float, float, float);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern void vec_random_direction(float *, float, float);
extern u8 *debris_l11_spawn_piece_pal(u8 *, float *, float *);
extern void *moby_get_hit(void *, unsigned int, int);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);

/* func_PAL_L11_00476610, the PAL copy of func_L11_004702F0: the same C, with speeds and rates
 * rescaled for 50 Hz and frame counts written ((s32)(x) * 5 + 2) / 6.
 * Level-11 creature update, a state machine on object[0x20]: wanders between random points
 * near its spawn, follows a path from D_L11_001FF580, or turns away from the hero; when hit it
 * bursts into 14 pieces (func_PAL_L11_00399B70), counts towards D_L11_001AED08 and deletes itself. */
void wandering_l11_creature_update_pal(Moby *moby) {
    float motion[4], previous[4];
    JobaWanderingCreatureVars *vars;
    int *path;
    float *point;
    float angle, distance;
    int start_frame, blend_time;
    u16 timer;
    if (g_enemy_freeze_flag[0]) return;
    vars = moby->pvars;
    switch (moby->state) {
    case 0:
        vars->blocks.move = &vars->move.radius;
        moby->scale *= 1.5f;
        qcopy(vars->home, moby->position);
        vars->move.clearance = vars->move.radius = 0.4f;
        vars->move.arrive_distance = 0.25f;
        vars->move.max_step_down = vars->move.max_step_up = 0.6f;
        vars->move.walk_angle = vars->move.max_slope = 1.48353004f;
        vars->move.gravity = 0.002f;
        moby_set_controller_speed_limits(moby, 0.00080000004f, 0.020000001f, 0.0016755164f, 0.12566373f);
        math_random_planar_offset(vars->target, 4.0f);
        FastVecAdd(vars->target, vars->target, vars->home);
        moby_set_state(moby, vars->start_state, -1);
        moby->update_dist = 255;
        start_frame = math_random_int_below(8);
        blend_time = math_random_int_below(18);
        anim_start_blended_pal(moby, 0, start_frame, ((s32)blend_time * 5 + 2) / 6);
        vars->path_point = 0;
        if (vars->path != -1 && vars->start_state != 8) {
            moby->scale *= 1.5f;
            if (moby->next_seq != 4) {
                start_frame = math_random_int_below(3);
                blend_time = math_random_int_below(8);
                anim_start_blended_pal(moby, 4, start_frame, ((s32)(blend_time + 10) * 5 + 2) / 6);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 2:
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < 9.0f) {
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            moby_set_state(moby, 4, -1);
            break;
        }
        if (g_hero.items[0].item_id != ITEM_WRENCH && g_hero.items[0].item_id != ITEM_SWINGSHOT && (g_pad_held_flags & 0x20)) {
            if (!(vec_distance_xy(moby->position, g_hero.motion.pos) < 64.0f) || vars->is_calm) break;
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
            vars->radius = 0.10000001f;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
            vars->radius = 0.040000003f;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        vars->radius += 0.012f;
        if (vars->radius > 0.14000001f) vars->radius = 0.14000001f;
        qcopy(previous, moby->position);
        angle = FastAddRotations(moby->rot[2], vars->turn_angle * 0.017453294f);
        vec_build_spherical_offset(motion, vars->radius, angle, 2.96706009f);
        hero_set_control_motion_and_step((char *)moby, motion);
        if (vec_distance_xy(moby->position, previous) < vars->radius) {
            angle = FastAddRotations(moby->rot[2], 3.141593f);
            MobySpringTurn(moby, (float *)(&vars->turn_velocity), angle, 0.000199999995f, 0.00200000009f, 0.04f);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(moby);
            return;
        }
        math_update_wrapped_angle_offset((float *)moby, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * 0.0003490659f, -1.0f);
        break;
    case 6:
        vars->radius += 0.012f;
        if (vars->radius > 0.50000006f) vars->radius = 0.50000006f;
        angle = FastAddRotations(moby->rot[2], vars->turn_angle * 0.017453294f);
        vec_build_spherical_offset(motion, vars->radius, angle, 2.96706009f);
        FastVecAdd(moby->position, moby->position, motion);
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(moby);
            return;
        }
        break;
    case 7:
        path = g_path_l11_table[vars->path];
        distance = vec_distance_xy(moby->position, path + 4 + vars->path_point * 4);
        point = (float *)((u8 *)path + vars->path_point * 16);
        angle = fast_arc_tan(distance, point[6] - moby->position[2]);
        vec_build_spherical_offset(motion, 0.14000001f, moby->rot[2], angle);
        point = (float *)((u8 *)path + vars->path_point * 16);
        angle = fast_arc_tan(point[4] - moby->position[0], point[5] - moby->position[1]);
        MobySpringTurn(moby, (float *)(&vars->turn_velocity), angle, 9.99999975e-05f, 0.00100000005f, 0.02f);
        FastVecAdd(moby->position, moby->position, motion);
        if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
        if (vec_distance_xy(moby->position, path + 4 + vars->path_point * 4) < 0.6f) {
            ++vars->path_point;
            if (vars->path_point >= *path - 1) vars->path_point = *path - 1;
        }
        math_update_wrapped_angle_offset((float *)moby, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * 0.0003490659f, -1.0f);
        break;
    case 8:
        if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 8);
        if (vec_distance_xy(moby->position, vars->target) < 0.5f ||
            vars->move.blocked_frames || moby->state_time >= 240) {
            moby->state_time = 0;
            vars->move.blocked_frames = 0;
            math_random_planar_offset(vars->target, 4.0f);
            FastVecAdd(vars->target, vars->target, vars->home);
            if (math_random_int_below(4) == 1) {
                if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 8);
                moby_set_state(moby, 9, -1);
            }
        } else {
            moby_l01_turn_toward_target_pal((char *)moby, vars->target);
        }
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < 10.0f) {
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 8);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 9:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 8);
        }
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < 10.0f) {
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 8);
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    timer = moby->state_time;
    if (timer < 65535) moby->state_time = timer + 1;
    if (moby->seq == 4) moby->anim_speed = 2.5f;
    else if (moby->seq) moby->anim_speed = 1.0f;
    if (moby_get_hit(moby, 0x10000, 0)) {
        int i;
        for (i = 0; i < 14; i++) {
            Moby *particle;
            vec_random_direction(motion, 0.080000006f, 0.120000005f);
            particle = debris_l11_spawn_piece_pal(moby, moby->position, motion);
            particle->update_dist = particle->draw_dist = 255;
        }
        ++g_creature_burst_count;
        DeleteMoby(moby);
    } else {
        value_set_and_smooth_pal(moby, (float *)(&vars->joint0_turn), 2.5f, 0, 1);
    }
}
