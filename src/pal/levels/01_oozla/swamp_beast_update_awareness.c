#include "names.h"
/* func_PAL_L01_003B8F28, the PAL copy of func_L01_003B53C8: the same C, where rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_002A7470 becomes func_PAL_002A7E68; rename func_002AEC48 becomes func_PAL_L01_003BEB40; rename func_L01_003B4480 becomes func_PAL_L01_003B7FC0; lit 0.3f becomes 0.43200004f; rename func_PAL_L01_003BEB40 becomes func_002AEC48; rename func_L01_003BAFB0 becomes func_PAL_L01_003BEB40. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

float level_get_water_height_pal(void);

void swamp_beast_alert_group(u8 *arg0);

/* func_L01_003B57A8 is defined in L01_003835D8.c. */

extern int g_current_map_index MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern float fast_vec_dist(void *,void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void moby_set_state(void *,int,int);
typedef int OozlaQuad __attribute__((mode(TI)));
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
    OozlaQuad saved[2];
    Moby *iterator;
    u8 *common;
    u8 *state = moby->pvars;
    u8 *target, *detail;
    float angle, distance, best;
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    saved[0] = *(OozlaQuad *)(state+0x230);
    saved[1] = *(OozlaQuad *)(state+0x240);
    if (weapon_select_aim_target(moby,*(int *)((u8 *)state + 0x398),0,0,*(float *)((u8 *)state + 0x388),0.5f) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && target[0x20] != 254 && target[0x20] != 253 && vec_distance_xy(moby->position,target+0x10) < *(float *)((u8 *)state + 0x39C)) {
            *(OozlaQuad *)(state+0x230) = saved[0];
            *(OozlaQuad *)(state+0x240) = saved[1];
            target = *(u8 **)((u8 *)state + 0x240);
            if (target == g_hero.moby) {
                qcopy(state+0x230, g_hero.motion.near_ground_point);
            } else {
                qcopy(state+0x230, target+0x10);
                detail = (u8 *)moby_get_private_value_0(target);
                if (detail) *(float *)((u8 *)state + 0x238) += *(float *)((u8 *)detail + 0x10);
            }
        }
    }
    common = moby->pvars;
    if (moby_apply_damage_to_object_pal(moby,common+0x60,0)) {
        if (*(float *)((u8 *)common + 0x20) <= 0.0f) *(int *)((u8 *)common + 0xDC) = -1;
        else *(int *)((u8 *)common + 0xDC) = *(int *)((u8 *)common + 0x14C);
        swamp_beast_release_group_slot(moby);
        swamp_beast_alert_group(moby);
        if (moby->behavior < 3) {
            common[0x7A] = 2;
            if (moby->next_seq != 4) anim_start_blended_pal(moby,4,0,15);
            *(int *)((u8 *)common + 0x320) = 0;
            moby_set_state(moby,1,1);
        }
    }
    if (moby->in_view) {
        u8 *goal = *(u8 **)((u8 *)state + 0x240);
        angle = fast_arc_tan(*(float *)((u8 *)goal + 0x10)-moby->position[0],*(float *)((u8 *)goal + 0x14)-moby->position[1]);
        *(float *)((u8 *)state + 0x2B8) = fast_subtract_rotations(angle,moby->rot[2]);
        moby_update_eased_node(moby,state+0x250,4,0.0432f,0.43200004f);
        if (moby->position[2] <= level_get_water_height_pal()+0.3f && (moby->behavior >= 2 || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles_pal(moby);
    }
    if (moby->group != MOBY_NO_GROUP && **(int **)((u8 *)state + 0x368) != g_oozla_intro_stage) {
        if (**(int **)((u8 *)state + 0x36C) == -1 || **(int **)((u8 *)state + 0x368) < g_oozla_intro_stage-10) {
            **(int **)((u8 *)state + 0x36C) = -1;
            **(int **)((u8 *)state + 0x370) = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,moby->group,0,0);
            while (iterator) {
                if (iterator->oclass == moby->oclass) {
                    distance = vec_distance_xy(iterator->position,(&g_hero.motion));
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        **(int **)((u8 *)state + 0x370) = **(int **)((u8 *)state + 0x36C);
                        **(int **)((u8 *)state + 0x36C) = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            **(int **)((u8 *)state + 0x368) = g_oozla_intro_stage;
        }
    }
}
