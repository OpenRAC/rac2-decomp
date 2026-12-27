#include "common.h"
#include "structs/path.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "structs/pad.h"
#include "pvars/joba_wandering_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"

extern LevelChunks g_level_chunks_l11;
extern LevelPath *g_paths_l11[];
extern float g_wander_angle_param __attribute__((sda));
extern float g_wander_angle_speed __attribute__((sda));
extern int g_creature_burst_count;
extern float MobySpringTurn(void *, float, float *, float, float, float);
extern u8 *debris_spawn_piece_l11(u8 *, float *, float *);

/* Level-11 creature update, a state machine on object[0x20]: wanders between random points
 * near its spawn, follows a path from g_paths_l11, or turns away from the hero; when hit it
 * bursts into 14 pieces (debris_spawn_piece_l11), counts towards g_creature_burst_count and deletes itself. */
void wandering_creature_update_l11(Moby *object) {
    float motion[4], previous[4];
    JobaWanderingCreatureVars *vars;
    LevelPath *path;
    float *point;
    float angle, distance;
    int first, second;
    u16 timer;
    if (g_level_chunks_l11.current) return;
    vars = object->pvars;
    switch (object->state) {
    case JOBA_CREATURE_STARTS:
        vars->blocks.move = &vars->move.radius;
        object->scale *= 1.5f;
        qcopy(vars->home, object->position);
        vars->move.clearance = vars->move.radius = 0.4f;
        vars->move.arrive_distance = 0.25f;
        vars->move.max_step_down = vars->move.max_step_up = 0.6f;
        vars->move.walk_angle = vars->move.max_slope = DEG(85);
        vars->move.gravity = PER_SEC_SQ(5);
        moby_set_controller_speed_limits(object, PER_SEC_SQ(2), PER_SEC(1), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        math_random_planar_offset(vars->target, 4.0f);
        FastVecAdd(vars->target, vars->target, vars->home);
        moby_set_state(object, vars->start_state, -1);
        object->update_dist = 255;
        first = math_random_int_below(8);
        second = math_random_int_below(18);
        anim_start_blended(object, 0, first, second);
        vars->path_point = 0;
        if (vars->path != -1 && vars->start_state != 8) {
            object->scale *= 1.5f;
            if (object->next_seq != 4) {
                first = math_random_int_below(3);
                second = math_random_int_below(8);
                anim_start_blended(object, 4, first, second + 10);
            }
            moby_set_state(object, JOBA_CREATURE_FOLLOWS_PATH, -1);
        }
        break;
    case JOBA_CREATURE_STANDS:
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 9.0f) {
            if (object->next_seq != 3) anim_start_blended(object, 3, 0, 10);
            moby_set_state(object, JOBA_CREATURE_IS_STARTLED, -1);
            break;
        }
        if (g_hero.items[0].item_id != ITEM_WRENCH && g_hero.items[0].item_id != ITEM_SWINGSHOT && (g_pad_state.pressed & PAD_CIRCLE)) {
            if (!(vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f) || vars->is_calm) break;
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
            vars->radius = PER_SEC(5);
            moby_set_state(object, JOBA_CREATURE_FLIES_AWAY, -1);
        }
        break;
    case JOBA_CREATURE_IS_STARTLED:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            vars->turn_angle = (float)math_random_int_range(170, 190);
            if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
            vars->radius = PER_SEC(2);
            moby_set_state(object, JOBA_CREATURE_JUMPS_AWAY, -1);
        }
        break;
    case JOBA_CREATURE_JUMPS_AWAY:
        vars->radius += PER_SEC_SQ(30);
        if (vars->radius > PER_SEC(7)) vars->radius = PER_SEC(7);
        qcopy(previous, object->position);
        angle = FastAddRotations(object->rot[2], vars->turn_angle * DEG(1));
        vec_build_spherical_offset(motion, vars->radius, angle, DEG(170));
        hero_set_control_motion_and_step(object, motion);
        if (vec_distance_xy(object->position, previous) < vars->radius) {
            angle = FastAddRotations(object->rot[2], DEG(180));
            MobySpringTurn(object, angle, (float *)(&vars->turn_velocity), 0.0002f, 0.002f, 0.04f);
        }
        if (vec_distance_xy(object->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(object);
            return;
        }
        moby_bob((float *)object, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * DEG_PER_SEC(1), -1.0f);
        break;
    case JOBA_CREATURE_FLIES_AWAY:
        vars->radius += PER_SEC_SQ(30);
        if (vars->radius > PER_SEC(25)) vars->radius = PER_SEC(25);
        angle = FastAddRotations(object->rot[2], vars->turn_angle * DEG(1));
        vec_build_spherical_offset(motion, vars->radius, angle, DEG(170));
        FastVecAdd(object->position, object->position, motion);
        if (vec_distance_xy(object->position, g_hero.motion.pos) > 64.0f) {
            DeleteMoby(object);
            return;
        }
        break;
    case JOBA_CREATURE_FOLLOWS_PATH:
        path = g_paths_l11[vars->path];
        distance = vec_distance_xy(object->position, &path->points[vars->path_point]);
        point = (float *)((u8 *)path + (vars->path_point) * 16);
        angle = fast_arc_tan(distance, point[6] - object->position[2]);
        vec_build_spherical_offset(motion, PER_SEC(7), object->rot[2], angle);
        point = (float *)((u8 *)path + (vars->path_point) * 16);
        angle = fast_arc_tan(point[4] - object->position[0], point[5] - object->position[1]);
        MobySpringTurn(object, angle, (float *)(&vars->turn_velocity), 0.0001f, 0.001f, 0.02f);
        FastVecAdd(object->position, object->position, motion);
        if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
        if (vec_distance_xy(object->position, &path->points[vars->path_point]) < 0.5f) {
            ++vars->path_point;
            if (vars->path_point >= path->count - 1) vars->path_point = path->count - 1;
        }
        moby_bob((float *)object, (float *)(&vars->bob_phase), (float *)(&vars->bob_offset), g_wander_angle_param, g_wander_angle_speed * DEG_PER_SEC(1), -1.0f);
        break;
    case JOBA_CREATURE_WANDERS:
        if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
        if (vec_distance_xy(object->position, vars->target) < 0.5f ||
            vars->move.blocked_frames || object->state_time >= 240) {
            object->state_time = 0;
            vars->move.blocked_frames = 0;
            math_random_planar_offset(vars->target, 4.0f);
            FastVecAdd(vars->target, vars->target, vars->home);
            if (math_random_int_below(4) == 1) {
                if (object->next_seq != 1) anim_start_blended(object, 1, 0, 10);
                moby_set_state(object, JOBA_CREATURE_PAUSES, -1);
            }
        } else {
            moby_turn_toward_target_l01(object, vars->target);
        }
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 10.0f) {
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            moby_set_state(object, JOBA_CREATURE_IS_STARTLED, -1);
        }
        break;
    case JOBA_CREATURE_PAUSES:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(object, JOBA_CREATURE_WANDERS, -1);
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
        }
        if (fast_vec_dist(object->position, g_hero.motion.pos) < 10.0f) {
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10);
            moby_set_state(object, JOBA_CREATURE_IS_STARTLED, -1);
        }
        break;
    }
    timer = object->state_time;
    if (timer < 65535) object->state_time = timer + 1;
    if (object->seq == 4) object->anim_speed = 2.5f;
    else if (object->seq) object->anim_speed = 1.0f;
    if (moby_get_hit(object, 0x10000, 0)) {
        int i;
        for (i = 0; i < 14; i++) {
            Moby *particle;
            vec_random_direction(motion, PER_SEC(4), PER_SEC(6));
            particle = debris_spawn_piece_l11(object, object->position, motion);
            particle->update_dist = particle->draw_dist = 255;
        }
        ++g_creature_burst_count;
        DeleteMoby(object);
    } else {
        joint_turn_set_cheat_scale(object, (float *)(&vars->joint0_turn), 0, 1, 2.5f);
    }
}
