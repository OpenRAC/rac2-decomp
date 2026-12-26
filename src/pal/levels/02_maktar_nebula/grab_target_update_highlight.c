#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GrabTargetVars {
    /* 0x00 */ u8 pad_00[0xC4];
    /* 0xC4 */ s32 cuboid_index;
    /* 0xC8 */ u8 pad_C8[0x14];
    /* 0xDC */ s32 unk_DC;
} GrabTargetVars;

extern int IsPointInCuboid(void *point, int index);
extern void FastVecSub(float *out, const float *a, const float *b);
extern void matrix_mul_vec3(float *out, const float *a, const float *b);
extern void timer_start_countdown(int a0, float a1);
extern void hero_reset_position_and_direction(int a0, int a1, int a2, int a3);
extern char g_camera_l02_position[];
extern char *g_matrix_l02_record_table;
extern float g_grab_highlight_level __attribute__((sda));

/* Flags the actor's target when its record is on screen, and refreshes it afterwards. */
void grab_target_update_highlight_pal(Moby *self) {
    GrabTargetVars *state = self->pvars;
    float v[4];

    if (state->unk_DC == 0) {
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
            FastVecSub(v, (float *)g_camera_l02_position,
                          (float *)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x30));
            matrix_mul_vec3(v, v, (float *)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x40));
            if (v[0] > 0.0f) {
                state->unk_DC = 1;
                timer_start_countdown(1, 10.0f);
            }
        }
    } else {
        if (g_grab_highlight_level >= 1.0f) {
            hero_reset_position_and_direction((int)&g_hero.motion,
                              (int)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x70), 0, 1);
            g_hero.move_lock_timer = 8;
        }
    }
}
