#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilBossFrameVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x17DA];
    /* 0x1800 */ f32 tilt;
    /* 0x1804 */ f32 unk_1804;
    /* 0x1808 */ u8 pad_1808[0x8];
    /* 0x1810 */ s32 timer;
    /* 0x1814 */ u8 pad_1814[0x3C];
    /* 0x1850 */ s32 linked_moby;
} YeedilBossFrameVars;

typedef int TI128 __attribute__((mode(TI)));
extern float IntToFloat(int);
extern void hud_start_overlay(int, int, float);
extern void yeedil_boss_update_camera_pal(char *);
extern void yeedil_boss_spawn_minions_edge_pal(char *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern int fast_dec_word_timer(void *);
extern void *yeedil_boss_spawn_minion_at_point_pal(char *);
extern void matrix_mul_vec3(void *, const void *, const void *);
extern void euler_rotation_basis(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern void moby_update_ground_check(void *);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);
extern float g_local_to_world_vec[] SDATA(D_L20_001B20B0);
extern float g_yeedil_smoothed_value __attribute__((sda));

/* Does the upkeep shared by every state of the big enemy. It updates the health display, camera and spawning, applies its tilt, ages it and moves it. (PAL) */
void yeedil_boss_frame_upkeep_pal(Moby *moby) {
    char *self = moby;
    YeedilBossFrameVars *vars = moby->pvars;
    char *linked_moby;
    char *saved_pos;
    char *moby_pos;
    TI128 basis_before, basis_after, basis_delta;
    float tilt;
    unsigned short frame_count;

    if (moby->behavior != 6) {
        hud_start_overlay(0xA, 0,
                         vars->unk_20
                         / IntToFloat(vars->unk_24));
        yeedil_boss_update_camera_pal(moby);
        yeedil_boss_spawn_minions_edge_pal(moby);
    }
    moby_update_eased_node(moby, (char *)vars + 0x250, 0, 0.0216f, 0.43200004f);
    if (vars->timer > 0) {
        if (fast_dec_word_timer((char *)vars + 0x1810) != 0) {
            yeedil_boss_spawn_minion_at_point_pal(moby);
            vars->timer = -1;
        }
    }
    linked_moby = (char *)vars->linked_moby;
    if (linked_moby != 0) {
        if (*(short *)(linked_moby + 0xAA) != 0x1316) {
            vars->linked_moby = 0;
        } else {
            if (*(unsigned char *)(linked_moby + 0x20) != 0xFE) {
                if (*(unsigned char *)(linked_moby + 0x20) != 0xFD) {
                    goto copy;
                }
            }
            vars->linked_moby = 0;
        }
    }
copy:
    saved_pos = (char *)vars + 0x17E0;
    moby_pos = moby->position;
    qcopy(saved_pos, moby_pos);
    tilt = vars->tilt;
    if (tilt == 0.0f && vars->unk_1804 == 0.0f) {
        goto done;
    }
    moby->rot[0] = tilt;
    moby->rot[1] = vars->unk_1804;
    matrix_mul_vec3(&basis_before, g_local_to_world_vec, moby->rot_rows);
    euler_rotation_basis(moby->rot_rows, moby->rot);
    matrix_mul_vec3(&basis_after, g_local_to_world_vec, moby->rot_rows);
    FastVecSub(&basis_delta, &basis_after, &basis_before);
    FastVecSub(moby_pos, moby_pos, &basis_delta);
done:
    moby_update_ground_check(moby);
    frame_count = moby->state_time;
    moby->shadow_light = 2;
    if (frame_count <= 0xFFFE) {
        moby->state_time = frame_count + 1;
    }
    value_set_and_smooth_pal(moby, (float *)((char *)vars + 0x250), g_yeedil_smoothed_value, 0, 1);
}
