#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
/* swamp_beast_update_awareness_pal, the PAL copy of swamp_beast_update_awareness: the same C, where rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename anim_start_blended becomes anim_start_blended_pal; rename joint_turn_update becomes level_get_water_height_pal; rename swamp_beast_spawn_bubbles becomes swamp_beast_spawn_bubbles_pal; lit 0.3f becomes 0.43200004f; rename level_get_water_height_pal becomes joint_turn_update; rename level_get_water_height becomes level_get_water_height_pal. */
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"

float level_get_water_height_pal(void);

void swamp_beast_alert_group(u8 *arg0);

extern void anim_start_blended_pal(void *,int,int,int);
extern CameraSystem g_camera_l01;
extern int g_level_frame_count_l01 MACRO_ADDR;
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void swamp_beast_release_group_slot(void *);
extern void swamp_beast_spawn_bubbles_pal(void *);
/* Main behaviour for a swimming creature. It checks for the player, steers toward its goal, makes bubbles near the surface and picks its group mates (PAL version). */
void swamp_beast_update_awareness_pal(Moby *object)
{
    VecQuad saved[2];
    Moby *iterator;
    OozlaSwampBeastVars *common;
    OozlaSwampBeastVars *state = object->pvars;
    TargetInfo *detail;
    Moby *target;
    float angle, distance, best;
    if (object->in_view && fast_vec_dist(object->position,g_camera_l01.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    saved[0] = *(VecQuad *)state->aim.position;
    saved[1] = *(VecQuad *)&state->aim.moby;
    if (weapon_select_aim_target(object,state->aim_target,0,0,state->range,0.5f) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && target->state != MOBY_FREE && target->state != MOBY_DELETED && vec_distance_xy(object->position,target->position) < state->attack_distance) {
            *(VecQuad *)state->aim.position = saved[0];
            *(VecQuad *)&state->aim.moby = saved[1];
            target = state->aim.moby;
            if (target == g_hero.moby) {
                qcopy(state->aim.position, g_hero.motion.near_ground_point);
            } else {
                qcopy(state->aim.position, target->position);
                detail = moby_get_target_info(target);
                if (detail) state->aim.position[2] += detail->aim_height;
            }
        }
    }
    common = object->pvars;
    if (moby_apply_damage_to_object_pal(object,&common->reaction.fade.timer,0)) {
        if (common->info.health <= 0.0f) common->reaction.area_path = -1;
        else common->reaction.area_path = common->move.area_path;
        swamp_beast_release_group_slot(object);
        swamp_beast_alert_group(object);
        if (object->behavior < SWAMP_BEAST_IS_ON_LAND) {
            common->reaction.phase = 2;
            if (object->next_seq != 4) anim_start_blended_pal(object,4,0,15);
            common->unk_320 = 0;
            moby_set_state(object,1,1);
        }
    }
    if (object->in_view) {
        Moby *goal = state->aim.moby;
        angle = fast_arc_tan(goal->position[0]-object->position[0],goal->position[1]-object->position[1]);
        state->joint6_turn.goal[2] = fast_subtract_rotations(angle,object->rot[2]);
        joint_turn_update(object,&state->joint6_turn,4,PAL_ACCEL(0.03f),PAL_ACCEL(0.3f));
        if (object->position[2] <= level_get_water_height_pal()+0.3f && (object->behavior >= SWAMP_BEAST_JUMPS_OUT || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles_pal(object);
    }
    if (object->group != 255 && *((int *)state->group_stage) != g_level_frame_count_l01) {
        if (*((int *)state->next_stage) == -1 || *((int *)state->group_stage) < g_level_frame_count_l01-10) {
            *(s32 *)state->next_stage = -1;
            *(s32 *)state->group_leader = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,object->group,0,0);
            while (iterator) {
                if (iterator->oclass == object->oclass) {
                    distance = vec_distance_xy(iterator->position,g_hero.motion.pos);
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        *(s32 *)state->group_leader = *((int *)state->next_stage);
                        *(s32 *)state->next_stage = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            *(s32 *)state->group_stage = g_level_frame_count_l01;
        }
    }
}
