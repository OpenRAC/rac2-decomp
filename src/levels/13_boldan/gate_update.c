#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ void *unk_0C;
} GateVars;

extern void DeleteMoby(void *);
extern int hero_is_current_selected_id(void *);
extern int IsPointInCuboid(void *,int);
extern int hero_l13_set_move_state(int,int);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern float vec_distance_xy(void *,void *);
/* Gate that swings open when the player triggers it, stays open while the player is near, and closes again when the player leaves. */
void gate_l13_update(Moby *moby) {
    GateVars *vars=moby->pvars;
    if (!vars) { DeleteMoby(moby); return; }
    switch (moby->state) {
    case 0:
        *(int *)&vars->unk_0C=0;
        vars->unk_04=0;
        moby->flags|=MOBY_OWN_MATRIX;
        if (*(int *)vars) moby->state=1;
        else moby->state=4;
        break;
    case 1:
        if (hero_is_current_selected_id(moby)) {
            if (g_hero.magnet_mode==1 && IsPointInCuboid(&g_hero.motion,vars->cuboid_index)) {
                moby->state_time=0;
                hero_l13_set_move_state(HERO_STATE_STAND_STILL,1);
                moby->state=2;
            }
            if (vars->cuboid_index!=-1 || !vars->unk_0C) break;
            if (*(u8 *)(((char *)vars->unk_0C)+0x20)==0xFE) goto opened;
            if (*(u8 *)(((char *)vars->unk_0C)+0x20)!=0xFD) break;
opened:
            if (g_hero.magnet_mode==1) {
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
            hero_l13_set_move_state(HERO_STATE_IDLE,1);
            moby->state=7;
        }
        break;
    case 3:
        if (moby->state_time<91 && vars->unk_04==0) {
            math_apply_axis_rotation_to_quat(moby->rot_rows,moby->rot_rows,moby->rot_rows[1],-0.034906588f);
            math_apply_axis_rotation_to_quat(moby->rot_rows[2],moby->rot_rows[2],moby->rot_rows[1],-0.034906588f);
            moby->state_time+=2;
        }
        if (moby->state_time>=91 || vars->unk_04) {
            vars->unk_04=1;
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
        if (vec_distance_xy(moby->position,g_hero.motion.pos)<4.0f) g_hero.carried_timer=2;
        else g_hero.carried_timer=0;
    case 6:
        if (g_hero.magnet_mode!=1) moby->state=5;
        break;
    }
}
