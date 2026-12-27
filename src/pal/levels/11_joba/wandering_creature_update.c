#include "common.h"
#include "structs/path.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "pvars/joba_wandering_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"

extern LevelChunks g_level_chunks_l11;
extern LevelPath *g_paths_l11[];
extern float g_wander_angle_param __attribute__((sda));
extern float g_wander_angle_speed __attribute__((sda));
extern int g_creature_burst_count;
extern void anim_start_blended_pal(u8 *, int, int, int);
extern float MobySpringTurn(void *, float *, float, float, float, float);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern u8 *debris_l11_spawn_piece_pal(u8 *, float *, float *);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);

/* wandering_l11_creature_update_pal, the PAL copy of wandering_l11_creature_update: the same C, with speeds and rates
 * rescaled for 50 Hz and frame counts written ((s32)(x) * 5 + 2) / 6.
 * Level-11 creature update, a state machine on object[0x20]: wanders between random points
 * near its spawn, follows a path from g_paths_l11, or turns away from the hero; when hit it
 * bursts into 14 pieces (debris_l11_spawn_piece_pal), counts towards g_creature_burst_count and deletes itself. */
void wandering_l11_creature_update_pal(Moby *moby) {
    float motion[4], previous[4];
    JobaWanderingCreatureVars *vars;
    LevelPath *path;
    float *point;
    float angle, distance;
    int start_frame, blend_time;
    u16 timer;
    if (g_level_chunks_l11.current) return;
    vars = moby->pvars;
    switch (moby->state) {
    case 0:
        vars->blocks.move = &vars->move.radius;
        moby->scale *= 1.5f;
        qcopy(vars->home, moby->position);
        vars->move.clearance = vars->move.radius = 0.4f;
        vars->move.arrive_distance = 0.25f;
        vars->move.max_step_down = vars->move.max_step_up = 0.6f;
        vars->move.walk_angle = vars->move.max_slope = DEG(85);
        vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(5));
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        math_random_planar_offset(vars->target, 4.0f);
        FastVecAdd(vars->target, vars->target, vars->home);
        moby_set_state(moby, vars->start_state, -1);
        moby->update_dist = 255;
        start_frame = math_random_int_below(8);
        blend_time = math_random_int_below(18);
        anim_start_blended_pal(moby, 0, start_frame, PAL_FRAMES(blend_time));
        vars->path_point = 0;
        if (vars->path != -1 && vars->start_state != 8) {
            moby->scale *= 1.5f;
            if (moby->next_seq != 4) {
                start_frame = math_random_int_below(3);
                blend_time = math_random_int_below(8);
                anim_start_blended_pal(moby, 4, start_frame, PAL_FRAMES(blend_time + 10));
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
        if (g_hero.items[0].item_id != ITEM_WRENCH && g_hero.items[0].item_id != ITEM_SWINGSHOT && (g_pad_state.pressed & PAD_CIRCLE)) {
            if (!(vec_distance_xy(moby->position, g_hero.motion.pos) < 64.0f) || vars->is_calm) break;
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
            vars->radius = PAL_SPEED(PER_SEC(5));
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
            vars->radius = PAL_SPEED(PER_SEC(2));
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        vars->radius += 0.012f;
        if (vars->radius > PAL_SPEED(PER_SEC(7))) vars->radius = PAL_SPEED(PER_SEC(7));
        qcopy(previous, moby->position);
        angle = FastAddRotations(moby->rot[2], vars->turn_angle * DEG(1));
        vec_build_spherical_offset(motion, vars->radius, angle, DEG(170));
        hero_set_control_motion_and_step(moby, motion);
        if (vec_distance_xy(moby->position, previous) < vars->radius) {
            angle = FastAddRotations(moby->rot[2], DEG(180));
            MobySpringTurn(moby, (float *)(&vars->turn_velocity), angle, 0.0002f, 0.002f, 0.04f);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(moby);
            return;
        }
        moby_bob((float *)moby, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * PAL_SPEED(DEG_PER_SEC(1)), -1.0f);
        break;
    case 6:
        vars->radius += 0.012f;
        if (vars->radius > PAL_SPEED(PER_SEC(25))) vars->radius = PAL_SPEED(PER_SEC(25));
        angle = FastAddRotations(moby->rot[2], vars->turn_angle * DEG(1));
        vec_build_spherical_offset(motion, vars->radius, angle, DEG(170));
        FastVecAdd(moby->position, moby->position, motion);
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(moby);
            return;
        }
        break;
    case 7:
        path = g_paths_l11[vars->path];
        distance = vec_distance_xy(moby->position, &path->points[vars->path_point]);
        point = (float *)((u8 *)path + (vars->path_point) * 16);
        angle = fast_arc_tan(distance, point[6] - moby->position[2]);
        vec_build_spherical_offset(motion, PAL_SPEED(PER_SEC(7)), moby->rot[2], angle);
        point = (float *)((u8 *)path + (vars->path_point) * 16);
        angle = fast_arc_tan(point[4] - moby->position[0], point[5] - moby->position[1]);
        MobySpringTurn(moby, (float *)(&vars->turn_velocity), angle, 0.0001f, 0.001f, 0.02f);
        FastVecAdd(moby->position, moby->position, motion);
        if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
        if (vec_distance_xy(moby->position, &path->points[vars->path_point]) < 0.6f) {
            ++vars->path_point;
            if (vars->path_point >= path->count - 1) vars->path_point = path->count - 1;
        }
        moby_bob((float *)moby, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * PAL_SPEED(DEG_PER_SEC(1)), -1.0f);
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
            moby_l01_turn_toward_target_pal(moby, vars->target);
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
            vec_random_direction(motion, PAL_SPEED(PER_SEC(4)), 0.120000005f);
            particle = debris_l11_spawn_piece_pal(moby, moby->position, motion);
            particle->update_dist = particle->draw_dist = 255;
        }
        ++g_creature_burst_count;
        DeleteMoby(moby);
    } else {
        value_set_and_smooth_pal(moby, (float *)(&vars->joint0_turn), 2.5f, 0, 1);
    }
}
