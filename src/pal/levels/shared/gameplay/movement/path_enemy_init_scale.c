#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathEnemyVars {
    /* 0x00 */ u8 pad_00[0x11C];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ f32 fraction;
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0x18];
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 turn;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ u8 pad_158[0x4];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 pad_160[0xB0];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x38];
    /* 0x258 */ s32 unk_258;
} PathEnemyVars;

extern float g_path_enemy_rate __attribute__((sda));
extern float g_path_enemy_scale_factor __attribute__((sda));
extern u8 g_hero_prev_position[];
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);

/* Sets up the path enemy on its first frame and every frame scales it and hides it if the hero is close (PAL: 50 Hz rates). */
void path_enemy_init_scale_pal(Moby *self) {
    PathEnemyVars *state = self->pvars;
    float rate;

    if (self->state == 0) {
        self->update_dist = 0xC8;
        self->draw_dist = 0xC8;
        qcopy(state->unk_210, self->position);
        state->unk_210[3] = self->rot[2];
        self->collision = 0;
        self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(self, 1, 0);
        if (self->next_seq != 0) {
            anim_start_blended_pal(self, 0, 0, 0);
        }
        {
            float half = 0.5f;
            float quarter = 0.25f;
            float fraction = 0.4f;
            float turn = 0.261799425f;
            float step = 0.008f;
            float pi = 3.14159012f;
            rate = g_path_enemy_rate * 0.020000001f;
            state->unk_154 = quarter;
            state->fraction = fraction;
            state->unk_12C = state->unk_128 = state->unk_124 = half;
            state->turn = turn;
            state->unk_14C = step;
            state->unk_15C = -1;
            state->unk_130 = pi;
        }
        moby_set_controller_speed_limits(self, 0.012800001f, rate, 0.005026549f, 0.25132746f);
        state->unk_11C = 0;
        state->unk_258 = 0;
    }
    self->scale = self->pclass->scale * g_path_enemy_scale_factor;
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_hero_prev_position) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x16;
        }
    }
}
