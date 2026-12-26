#include "names.h"
/* func_PAL_L01_003B8F28, the PAL copy of func_L01_003B53C8: the same C, where rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_002A7470 becomes func_PAL_002A7E68; rename func_002AEC48 becomes func_PAL_L01_003BEB40; rename func_L01_003B4480 becomes func_PAL_L01_003B7FC0; lit 0.3f becomes 0.43200004f; rename func_PAL_L01_003BEB40 becomes func_002AEC48; rename func_L01_003BAFB0 becomes func_PAL_L01_003BEB40. */
#include "common.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

float level_get_water_height_pal(void);

void swamp_beast_alert_group(u8 *arg0);

/* func_L01_003B57A8 is defined in L01_003835D8.c. */

extern int g_current_map_index MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern float fast_vec_dist(void *,void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_set_state(void *,int,int);
extern float g_camera_l01_position[];
extern int g_oozla_intro_stage MACRO_ADDR;
extern void moby_update_ground_check(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern float vec_distance_xy(void *,void *);
extern char *moby_get_private_value_0(u8 *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void swamp_beast_release_group_slot(void *);
extern float fast_arc_tan(float,float);
extern float fast_subtract_rotations(float,float);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern int math_random_int_below(int);
extern void swamp_beast_spawn_bubbles_pal(void *);
extern int GetFirstMobyInGroup(void *,int,int,int);
extern int GetNextMobyInGroup(void *,void *,int,int);
/* Main behaviour for a swimming creature. It checks for the player, steers toward its goal, makes bubbles near the surface and picks its group mates (PAL version). */
void swamp_beast_update_awareness_pal(Moby *moby)
{
    VecQuad saved[2];
    Moby *iterator;
    OozlaSwampBeastVars *common;
    OozlaSwampBeastVars *state = moby->pvars;
    u8 *target, *detail;
    float angle, distance, best;
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    saved[0] = *(VecQuad *)state->aim.position;
    saved[1] = *(VecQuad *)&state->aim.moby;
    if (weapon_select_aim_target(moby,state->aim_target,0,0,state->range,0.5f) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && target[0x20] != 254 && target[0x20] != 253 && vec_distance_xy(moby->position,target+0x10) < state->attack_distance) {
            *(VecQuad *)state->aim.position = saved[0];
            *(VecQuad *)&state->aim.moby = saved[1];
            target = (u8 *)state->aim.moby;
            if (target == g_hero.moby) {
                qcopy(state->aim.position, g_hero.motion.near_ground_point);
            } else {
                qcopy(state->aim.position, target+0x10);
                detail = (u8 *)moby_get_private_value_0(target);
                if (detail) state->aim.position[2] += *(float *)((u8 *)detail + 0x10);
            }
        }
    }
    common = moby->pvars;
    if (moby_apply_damage_to_object_pal(moby,&common->reaction.fade.timer,0)) {
        if (common->info.health <= 0.0f) common->reaction.area_path = -1;
        else common->reaction.area_path = common->move.area_path;
        swamp_beast_release_group_slot(moby);
        swamp_beast_alert_group(moby);
        if (moby->behavior < 3) {
            common->reaction.phase = 2;
            if (moby->next_seq != 4) anim_start_blended_pal(moby,4,0,15);
            common->unk_320 = 0;
            moby_set_state(moby,1,1);
        }
    }
    if (moby->in_view) {
        Moby *goal = (u8 *)state->aim.moby;
        angle = fast_arc_tan(goal->position[0]-moby->position[0],goal->position[1]-moby->position[1]);
        state->joint6_turn.goal[2] = fast_subtract_rotations(angle,moby->rot[2]);
        moby_update_eased_node(moby,&state->joint6_turn,4,0.0432f,0.43200004f);
        if (moby->position[2] <= level_get_water_height_pal()+0.3f && (moby->behavior >= 2 || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles_pal(moby);
    }
    if (moby->group != MOBY_NO_GROUP && *(int *)state->group_stage != g_oozla_intro_stage) {
        if (*(int *)state->next_stage == -1 || *(int *)state->group_stage < g_oozla_intro_stage-10) {
            *(int *)state->next_stage = -1;
            *(int *)state->group_leader = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,moby->group,0,0);
            while (iterator) {
                if (iterator->oclass == moby->oclass) {
                    distance = vec_distance_xy(iterator->position,(&g_hero.motion));
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        *(int *)state->group_leader = *(int *)state->next_stage;
                        *(int *)state->next_stage = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            *(int *)state->group_stage = g_oozla_intro_stage;
        }
    }
}
