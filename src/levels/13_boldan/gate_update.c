#include "common.h"
#include "structs/moby.h"
extern void DeleteMoby(void *);
extern int hero_is_current_selected_id(void *);
extern int IsPointInCuboid(void *,int);
extern int hero_l13_set_move_state(int,int);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern float vec_distance_xy(void *,void *);
extern struct { char pad[0x348]; short state; } g_hero_state;
extern char g_hero_position[];
/* Gate that swings open when the player triggers it, stays open while the player is near, and closes again when the player leaves. */
void gate_l13_update(Moby *moby) {
    char *vars=moby->pvars;
    if (!vars) { DeleteMoby(moby); return; }
    switch (moby->state) {
    case 0:
        *(int *)(vars+0xC)=0;
        *(int *)(vars+4)=0;
        moby->flags|=0x100;
        if (*(int *)vars) moby->state=1;
        else moby->state=4;
        break;
    case 1:
        if (hero_is_current_selected_id(moby)) {
            if (g_hero_state.state==1 && IsPointInCuboid((char *)&g_hero_state+0x80,*(int *)(vars+8))) {
                moby->state_time=0;
                hero_l13_set_move_state(0x6F,1);
                moby->state=2;
            }
            if (*(int *)(vars+8)!=-1 || !*(char **)(vars+0xC)) break;
            if (*(u8 *)(*(char **)(vars+0xC)+0x20)==0xFE) goto opened;
            if (*(u8 *)(*(char **)(vars+0xC)+0x20)!=0xFD) break;
opened:
            if (g_hero_state.state==1) {
                moby->state_time=0;
                moby->state=2;
            }
        } else moby->state_time=0;
        break;
    case 2:
        if (moby->state_time<91) {
            math_apply_axis_rotation_to_quat(moby->rot_rows,moby->rot_rows,moby->rot_rows[1],0.017453294f);
            math_apply_axis_rotation_to_quat(moby->rot_rows[2],moby->rot_rows[2],moby->rot_rows[1],0.017453294f);
            (moby->state_time)++;
        } else {
            hero_l13_set_move_state(0,1);
            moby->state=7;
        }
        break;
    case 3:
        if (moby->state_time<91 && *(int *)(vars+4)==0) {
            math_apply_axis_rotation_to_quat(moby->rot_rows,moby->rot_rows,moby->rot_rows[1],-0.034906588f);
            math_apply_axis_rotation_to_quat(moby->rot_rows[2],moby->rot_rows[2],moby->rot_rows[1],-0.034906588f);
            moby->state_time+=2;
        }
        if (moby->state_time>=91 || *(int *)(vars+4)) {
            *(int *)(vars+4)=1;
            moby->state=1;
            moby->state_time=0;
        }
        break;
    case 5:
        math_apply_axis_rotation_to_quat(moby->rot_rows,moby->rot_rows,moby->rot_rows[1],-0.017453294f);
        math_apply_axis_rotation_to_quat(moby->rot_rows[2],moby->rot_rows[2],moby->rot_rows[1],-0.017453294f);
        if (--moby->state_time==0) {
            moby->state_time=0;
            moby->state=1;
        }
        break;
    case 7:
        if (vec_distance_xy(moby->position,g_hero_position)<4.0f) *(short *)(g_hero_position+0x194)=2;
        else *(short *)(g_hero_position+0x194)=0;
    case 6:
        if (g_hero_state.state!=1) moby->state=5;
        break;
    }
}
