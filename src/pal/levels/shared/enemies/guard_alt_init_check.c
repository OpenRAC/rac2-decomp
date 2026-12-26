#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef struct L13C3Flags { char pad[0x88]; volatile int flags; } L13C3Flags;
extern int math_random_int_below(int);
extern void moby_init_child_from_parent(char *,char *);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern int FloatToInt(float);
extern void moby_update_ground_check(char *);
extern void moby_transform_joint_point(char *,int,void *);
extern void copy_matrix3x4(char *,void *);
extern void DeleteMoby(char *);
extern int moby_apply_damage_to_object_pal(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern void guard_alt_alert_nearby(u8 *);
extern char g_camera_l13_position[];
extern float fast_vec_dist(void *, void *);
extern u8 *g_object_table_base __attribute__((section(".sdata")));

/* Sets up the second guard kind on its first frame from its path and settings, then keeps its
 * ground check, glow part and aim targets up to date; returns 1 when the guard is gone. (PAL) */
int guard_alt_init_check_pal(Moby *moby) {
    char mat[0x40] __attribute__((aligned(16)));
    char *vars = moby->pvars;
    int kind;
    if (!moby->state) {
        qcopy(vars+0x360,moby->position);
        *(unsigned char *)(vars + 0x2e)=1; *(float *)(vars + 0x30)=1.25f;
        *(int *)(vars + 0x274)=*(int *)(vars + 0x270)+math_random_int_below(4);
        *(int *)(vars + 0x284)=0; *(int *)(vars + 0x288)=0;
        if (math_random_int_below(2)) moby->flags|=0x8000;
        *(unsigned char *)(vars + 0x150)=0x1a; *(int *)(vars + 0x188)=3;
        *(float *)(vars + 0x174)=*(float *)(vars + 0x170)=0.5f; *(float *)(vars + 0x17c)=0.15f; *(unsigned char *)(vars + 0x155)=0xb;
        if (*(int *)(vars + 0x35c)!=-1) *(int *)(vars + 0x1bc)=*(int *)(vars + 0x35c);
        if (!*(short *)(vars + 0x24)) { *(short *)(vars + 0x24)=1; *(float *)(vars + 0x20)=1.0f; }
        *(char **)(vars + 0x25c)=CreateMoby(0xea9);
        if (*(char **)(vars + 0x25c) && *(short *)(*(char **)(vars + 0x25c) + 0xaa)==0xea9) {
            moby_init_child_from_parent(*(char **)(vars + 0x25c),moby);
            *(unsigned short *)(*(char **)(vars + 0x25c) + 0x32)=(unsigned short)moby->draw_dist;
            *(unsigned short *)(*(char **)(vars + 0x25c) + 0x34)|=0x100;
        }
        *(float *)(vars + 0x84)=0.5f;
        *(float *)(vars + 0x54)=0.2f; *(float *)(vars + 0x50)=0.825f; *(float *)(vars + 0x5c)=*(float *)(vars + 0x58)=0.4f;
        *(float *)(vars + 0x60)=1.5707964897155762f; *(float *)(vars + 0x80)=0.523598849773407f;
        if (*(int *)(vars + 0x2a4)) {
            ((L13C3Flags *)vars)->flags|=4; *(float *)(vars + 0x5c)=*(float *)(vars + 0x58)=0.7f;
            moby->flags|=0x100; *(float *)(vars + 0x60)=12.56637191772461f;
            *(float *)(vars + 0x84)=0.5f; ((L13C3Flags *)vars)->flags|=1;
        }
        if (*(int *)(vars + 0x2a8)) { ((L13C3Flags *)vars)->flags|=5; *(float *)(vars + 0x50)=0; *(float *)(vars + 0x180)=97.5f; }
        moby_set_controller_speed_limits(moby,0.0048f,0.120000005f,0.010053098f,1.0053098f);
        moby_set_state(moby,1,0);
        if (moby->next_seq!=13) anim_start_blended_pal(moby,13,0,0);
        kind=*(int *)(vars + 0x260);
        if (kind==1) { moby_set_state(moby,2,0); if (moby->next_seq!=18) anim_start_blended_pal(moby,18,0,0); }
        else if (kind==2) { moby_set_state(moby,3,0); if (moby->next_seq!=kind) anim_start_blended_pal(moby,2,0,0); }
        if (*(int *)(vars + 0x28c)) moby_set_state(moby,1,4);
        if (*(int *)(vars + 0x2b0)!=-1) {
            moby_set_state(moby,7,0); if (moby->next_seq!=2) anim_start_blended_pal(moby,2,0,0);
            moby_set_controller_speed_limits(moby,0.0024f,0.050000004f,0.010053098f,1.0053098f);
        }
        if (*(int *)(vars + 0x298) && *(int *)(vars + 0x29c)!=-1) moby_set_state(moby,28,6);
        if (*(int *)(vars + 0x2bc)) { moby_set_state(moby,9,0); if (moby->next_seq!=18) anim_start_blended_pal(moby,18,0,0); }
        if (*(int *)(vars + 0x2c8)) {
            moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            *(unsigned short *)(*(char **)(vars + 0x25c) + 0x34)|=0x41; *(unsigned short *)(*(char **)(vars + 0x25c) + 0x34)&=0xefff;
            *(int *)(*(char **)(vars + 0x25c) + 0x98)=0; moby_set_state(moby,1,8);
        }
        *(unsigned char *)(vars + 0x29)=1; *(unsigned char *)(vars + 0x48)=FloatToInt(17.0f); *(unsigned char *)(vars + 0x4a)=FloatToInt(12.0f);
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_l13_position)<24.0f) { moby_update_ground_check(moby); moby->shadow_range=22; }
    if (*(char **)(vars + 0x25c) && *(short *)(*(char **)(vars + 0x25c) + 0xaa)==0xea9) {
        moby_transform_joint_point(moby,0,mat); copy_matrix3x4(*(char **)(vars + 0x25c)+0xc0,mat); qcopy(*(char **)(vars + 0x25c)+0x10,mat+0x30);
    }
    if (*(unsigned char *)(vars + 0x2e)==2) {
        if (*(char **)(vars + 0x25c) && *(short *)(*(char **)(vars + 0x25c) + 0xaa)==0xea9) DeleteMoby(*(char **)(vars + 0x25c));
        DeleteMoby(moby); return 1;
    }
    if (moby_apply_damage_to_object_pal(moby,vars+0x140,0)) guard_alt_alert_nearby((u8 *)moby);
    *(int *)(vars + 0x280)=weapon_select_aim_target(moby,*(int *)(vars + 0x27c),0.0f,0.0f,0,0);
    *(int *)(vars + 0x2b8)=weapon_select_aim_target(moby,*(int *)(vars + 0x2b4),0.0f,0.0f,0,0);
    *(int *)(vars + 0x250)=weapon_select_aim_target(moby,*(int *)(vars + 0x230),*(float *)(vars + 0x238),0.0f,0,0);
    *(int *)(vars + 0x254)=weapon_select_aim_target(moby,*(int *)(vars + 0x234),*(float *)(vars + 0x23c),0.0f,0,0);
    if (moby->position[2]<89.0f || (*(int *)(vars + 0x2a8) && moby->position[2]<98.0f)) {
        if (*(char **)(vars + 0x25c) && *(short *)(*(char **)(vars + 0x25c) + 0xaa)==0xea9) DeleteMoby(*(char **)(vars + 0x25c));
        *(int *)(vars + 0x20)=0; SetDeathBits_pal(moby,0,3); return 1;
    }
    return 0;
}

