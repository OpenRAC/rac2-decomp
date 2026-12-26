#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern float IntToFloat(int);

extern void hud_start_overlay(int, int, float);

extern void yeedil_boss_update_camera(char *);

extern void yeedil_boss_spawn_minions_edge(char *);

extern void moby_update_eased_node(void *, void *, int, float, float);

extern int fast_dec_word_timer(void *);

extern void *yeedil_boss_spawn_minion_at_point(char *);

extern void matrix_mul_vec3(void *, const void *, const void *);

extern void euler_rotation_basis(char *, char *);

extern void FastVecSub(void *, void *, void *);

extern void moby_update_ground_check(void *);

extern void value_set_and_smooth(void *, float *, float, int, int);


extern float g_local_to_world_vec[] SDATA(D_L20_001B20B0);


extern float g_yeedil_smoothed_value __attribute__((sda));

/* Does the upkeep shared by every state of the big enemy. It updates the health display, camera and spawning, applies its tilt, ages it and moves it. */
void yeedil_boss_frame_upkeep(Moby *moby) {
    char *self = moby;
    char *vars = moby->pvars;
    char *linked_moby;
    char *dst;
    char *src;
    TI128 before, after, delta;
    float tilt;
    unsigned short frames;

    if (moby->behavior != 6) {
        hud_start_overlay(0xA, 0,
                         *(float *)(vars + 0x20)
                         / IntToFloat(*(short *)(vars + 0x24)));
        yeedil_boss_update_camera(moby);
        yeedil_boss_spawn_minions_edge(moby);
    }
    moby_update_eased_node(moby, vars + 0x250, 0, 0.015f, 0.3f);
    if (*(int *)(vars + 0x1810) > 0) {
        if (fast_dec_word_timer(vars + 0x1810) != 0) {
            yeedil_boss_spawn_minion_at_point(moby);
            *(int *)(vars + 0x1810) = -1;
        }
    }
    linked_moby = *(char **)(vars + 0x1850);
    if (linked_moby != 0) {
        if (*(short *)(linked_moby + 0xAA) != 0x1316) {
            *(int *)(vars + 0x1850) = 0;
        } else {
            if (*(unsigned char *)(linked_moby + 0x20) != 0xFE) {
                if (*(unsigned char *)(linked_moby + 0x20) != 0xFD) {
                    goto copy;
                }
            }
            *(int *)(vars + 0x1850) = 0;
        }
    }
copy:
    dst = vars + 0x17E0;
    src = moby->position;
    qcopy(dst, src);
    tilt = *(float *)(vars + 0x1800);
    if (tilt == 0.0f && *(float *)(vars + 0x1804) == 0.0f) {
        goto done;
    }
    moby->rot[0] = tilt;
    moby->rot[1] = *(float *)(vars + 0x1804);
    matrix_mul_vec3(&before, g_local_to_world_vec, moby->rot_rows);
    euler_rotation_basis(moby->rot_rows, moby->rot);
    matrix_mul_vec3(&after, g_local_to_world_vec, moby->rot_rows);
    FastVecSub(&delta, &after, &before);
    FastVecSub(src, src, &delta);
done:
    moby_update_ground_check(moby);
    frames = moby->state_time;
    moby->shadow_light = 2;
    if (frames <= 0xFFFE) {
        moby->state_time = frames + 1;
    }
    value_set_and_smooth(moby, (float *)(vars + 0x250), g_yeedil_smoothed_value, 0, 1);
}
