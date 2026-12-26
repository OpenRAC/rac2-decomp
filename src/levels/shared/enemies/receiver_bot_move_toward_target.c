#include "common.h"
#include "structs/moby.h"
extern u8 *g_moby_l18_table MACRO_ADDR;
extern int g_moby_l18_table_base __attribute__((sda));
typedef union { u8 b[0x100]; s16 h[0x80]; int i[0x40]; float f[0x40]; } Obj;
extern u16 g_enemy_timer_reset_value __attribute__((sda));
extern u16 g_receiver_wander_timer __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void add_vectors(void *, void *, void *);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern void enemy_update_wander_heading(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern int ref_L18_00428AE8_01(void *, int);
extern int moby_set_path(void *, int, int);
extern int moby_toggle_anim_helper(void *);
extern void moby_start_or_forward_anim(void *, int, int, float);
extern void moby_set_state(void *, int, int);
extern int enemy_try_notice_player(void *);
extern int func_001163B0(void);
extern void SetDeathBits(void *, int, int);
/* Moves the enemy each frame: it heads for its target or wanders when it has none, and drops into its fall state if it sinks too low. It also holds a linked helper object still while it does this. */
void receiver_bot_move_toward_target(Moby *moby) {
    float scaled_vec[4] __attribute__((aligned(16)));
    float aim_vec[4] __attribute__((aligned(16)));
    u8 *vars = moby->pvars;
    float saved_limit, saved_rate;
    int helper_index = *(int *)(vars + 0x3B4);
    if (helper_index != -1) {
        u8 *helper = (u8 *)((helper_index << 8) + g_moby_l18_table_base);
        if (((Obj *)helper)->h[0xAA/2] == 0x114D /* moby class 4429 */ && ((Obj *)helper)->b[0x20] != 0xFE && ((Obj *)helper)->b[0x20] != 0xFD)
            ((Obj *)helper)->i[0x98/4] = 0;
    }
    if (moby->behavior == 13) {
        vec_scale_to_length(scaled_vec, g_moby_l18_table + (*(int *)(vars+0x3B4)<<8) + 0xC0, 5.0f);
        add_vectors(aim_vec, scaled_vec, g_moby_l18_table + (*(int *)(vars+0x3B4)<<8) + 0x10);
        scaled_vec[2] = moby->position[2];
        *(float *)(vars+0x128) *= 10.0f;
        *(float *)(vars+0x120) *= 10.0f;
        saved_limit = *(float *)(vars+0x110);
        saved_rate = *(float *)(vars+0x10C);
        *(float *)(vars+0x110) = 3.1415927f;
        *(float *)(vars+0x10C) = 0.5f;
        moby_l01_turn_toward_target(moby,scaled_vec);
        *(float *)(vars+0x128) *= 0.1f;
        *(float *)(vars+0x120) *= 0.1f;
        *(float *)(vars+0x110) = saved_limit;
        *(float *)(vars+0x10C) = saved_rate;
        goto restore;
    } else {
        if (*(int *)(vars+0x38C) != -1) {
            if (ref_L18_00428AE8_01(moby, *(int *)(vars+0x38C))) {
                switch (moby->behavior) {
                case 5:
                    if (vars[0x399] & 2) vars[0x399] = 0;
                    moby_set_path(moby, *(int *)(vars+0x374), -1);
                    *(u16 *)(vars+0x392) = g_enemy_timer_reset_value;
                    moby_start_or_forward_anim(moby,2,0,10.0f);
                    moby_set_state(moby,4,6);
                    break;
                case 6:
                    if (moby_toggle_anim_helper(moby)) {
                        *(u16 *)(vars+0x392) = g_enemy_timer_reset_value;
                        moby_start_or_forward_anim(moby,2,0,10.0f);
                        moby_set_state(moby,4,6);
                    }
                    if (moby->oclass != 0xEC0 /* moby class 3776 */) enemy_try_notice_player(moby);
                    break;
                case 2:
                    moby_toggle_anim_helper(moby);
                    if (moby->anim_flags & 2) {
                        moby_start_or_forward_anim(moby,func_001163B0() & 1,0,10.0f);
                        moby_set_state(moby,2,-1);
                    }
                    break;
                }
            }
                if (moby->oclass == 0xEC0 /* moby class 3776 */ && (unsigned)(moby->behavior-5) < 2) {
                    if (vec_distance_xy(moby->position, *(u8 **)(vars+0x230)+0x10) < *(float *)(vars+0x3A0)) {
                        *(int *)(vars+0x38C) = -1;
                        moby_set_state(moby,4,6);
                    }
                }
                goto restore;

        } else if (moby->behavior == 6) {
            if (moby->state == moby->behavior) moby_l01_turn_toward_target(moby,vars+0x220);
            else {
                moby_turn_toward_target_and_step(moby,vars+0x220,0.0f);
                enemy_try_notice_player(moby);
            }
        } else {
wander:
            enemy_update_wander_heading(moby,vars+0x1F0,vars+0x100);
            if (*(s16 *)(vars+0x392) == 0) {
                *(u16 *)(vars+0x392) = g_receiver_wander_timer;
                moby_start_or_forward_anim(moby,func_001163B0() & 1,0,10.0f);
                moby_set_state(moby,2,-1);
            }
        }
        if (moby->position[2] < *(float *)(vars+0x90)) {
            SetDeathBits(moby,0,3);
            moby_set_state(moby,12,10);
        }
restore:
        { int helper_index2 = *(int *)(vars+0x3B4);
        if (helper_index2 != -1) {
            u8 *helper = (u8 *)((helper_index2 << 8) + g_moby_l18_table_base);
            if (((Obj *)helper)->h[0xAA/2] == 0x114D /* moby class 4429 */ && ((Obj *)helper)->b[0x20] != 0xFE && ((Obj *)helper)->b[0x20] != 0xFD)
                ((Obj *)helper)->i[0x98/4] = *(int *)(((Obj *)helper)->i[0x24/4]+0x10);
        } }
    }
}
