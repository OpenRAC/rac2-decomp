/* func_PAL_L14_003E6114, the PAL copy of func_L14_003E1E78: the same C, where each timer scales 5/6, written before
   the emit timer, and the closing state clears flags ahead of requested. */
#include "common.h"

typedef struct {
    char pad00[0x5C];
    int flags;
    int proximity;
    int contact;
    int mobIndex;
    unsigned char *linked;
    int openTime;
    int activeTime;
    int closeTime;
    int timer;
    int requested;
    int color;
    int emitTimer;
} FieldState;

typedef struct {
    char pad00[0x10];
    float position[4];
    unsigned char state;
    char pad21[3];
    char *model;
    char pad28[9];
    unsigned char active;
    char pad32[2];
    unsigned short flags;
    char pad36[0x32];
    FieldState *data;
    char pad6C[0xC];
    int color;
    char pad7C[0x1C];
    int animation;
} FieldMob;

extern void get_moby_color(void *, int *, int *, int *);
extern void set_moby_color(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern int fast_dec_word_timer(int *);
extern int FastTweenColor(int, int, float);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern int hero_is_current_selected_id(void *);
extern void moby_copy_pos_rot(void *, void *, void *);
extern void moby_pass_pos_rot_to_helper(void *, void *, void *);
extern void moby_rebuild_matrix_scaled(void *);
extern float moby_get_state_progress_pal(void *);
extern void DrawFadingField(char *self);
extern void part_l14_spawn_flash(void *);

/* The level's entity array, read as a bare symbol (lui/lw) as in the level's other units. */
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));
extern float g_hero_height_limit NOT_SDA;
extern FieldMob *g_field_mob_contact NOT_SDA;
extern int g_emitter_color_blue __attribute__((sda));
extern int g_emitter_color_green __attribute__((sda));
extern int g_emitter_color_red __attribute__((sda));
extern int g_emitter_emit_timer __attribute__((sda));

/* Widening after the three high-channel terms preserves the color grouping. */

/* A field that cycles off (1) -> rising (2) -> on (3) -> falling (4) -> off. Rising and
   falling run the same emitter, colour fade and draw (written out in both cases; the compiler
   cross-jumps the copies into one tail, as in retail); the on state can pass a request on to
   the linked entity when that is another field (class 0xAFE). */
void prison_energy_field_update_pal(FieldMob *self) {
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    int red, green, blue, blended_color;
    FieldState *state = self->data;
    unsigned char *linked_moby;

    switch (self->state) {
    case 0:
        get_moby_color(self, &red, &green, &blue);
        state->color = (long long)(int)(0x80000000 + (blue << 16) + (green << 8)) + red;
        if (state->mobIndex != -1) {
            state->linked = D_L14_001B259C_base[0] + (state->mobIndex << 8);
        } else {
            state->linked = 0;
        }
        state->requested = 0;
        self->color = 0x80008000;
        self->flags |= 0x10;
        if (state->proximity) {
            moby_set_state(self, 3, -1);
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(self)) {
            self->flags |= 0x100;
            state->flags = 0;
            state->requested = 0;
            self->color = 0x80000080;
            state->timer = ((s32)(state->closeTime) * 5 + 2) / 6;
            state->requested = 0;
            state->emitTimer = ((s32)(g_emitter_emit_timer) * 5 + 2) / 6;
        }
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(self, 1, -1);
        }
        if (fast_dec_word_timer(&state->emitTimer)) {
            part_l14_spawn_flash(self);
            state->emitTimer = ((s32)(g_emitter_emit_timer) * 5 + 2) / 6;
        }
        blended_color = (long long)(int)(0xFF000000 | (g_emitter_color_red << 16) | (g_emitter_color_green << 8)) | g_emitter_color_blue;
        blended_color = FastTweenColor(blended_color, state->color, moby_get_state_progress_pal(self));
        set_moby_color(self, blended_color & 0xFF, (blended_color >> 8) & 0xFF, (blended_color >> 16) & 0xFF);
        moby_copy_pos_rot(self, a, b);
        moby_rebuild_matrix_scaled(self);
        moby_pass_pos_rot_to_helper(self, a, b);
        gfx_add_draw_callback_third(DrawFadingField, (char *)self);
        break;
    case 1:
        if (flag_set_first_pending(self)) {
            self->active = 0;
            self->animation = 0;
            self->flags |= 1;
        }
        if (state->requested || (state->proximity && self->position[2] > g_hero_height_limit)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            self->active = 1;
            self->flags = (self->flags | 0x100) & 0xFFFE;
            self->animation = *(int *)(self->model + 0x10);
            state->timer = ((s32)(state->openTime) * 5 + 2) / 6;
            state->emitTimer = ((s32)(g_emitter_emit_timer) * 5 + 2) / 6;
        }
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(self, 3, -1);
        }
        if (fast_dec_word_timer(&state->emitTimer)) {
            part_l14_spawn_flash(self);
            state->emitTimer = ((s32)(g_emitter_emit_timer) * 5 + 2) / 6;
        }
        blended_color = (long long)(int)(0xFF000000 | (g_emitter_color_red << 16) | (g_emitter_color_green << 8)) | g_emitter_color_blue;
        blended_color = FastTweenColor(blended_color, state->color, moby_get_state_progress_pal(self));
        set_moby_color(self, blended_color & 0xFF, (blended_color >> 8) & 0xFF, (blended_color >> 16) & 0xFF);
        moby_copy_pos_rot(self, a, b);
        moby_rebuild_matrix_scaled(self);
        moby_pass_pos_rot_to_helper(self, a, b);
        gfx_add_draw_callback_third(DrawFadingField, (char *)self);
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            self->flags &= 0xFEFF;
            if (state->contact) {
                state->flags |= 0x20;
            } else {
                state->flags |= 1;
            }
            state->timer = ((s32)(state->activeTime) * 5 + 2) / 6;
            self->color = 0x80008000;
        }
        if ((hero_is_current_selected_id(self) && !state->contact) || (g_field_mob_contact == self && state->contact)) {
            linked_moby = state->linked;
            if (linked_moby != 0 && *(short *)(linked_moby + 0xAA) == 0xAFE) {
                *(int *)(*(char **)(linked_moby + 0x68) + 0x80) = 1;
            }
        }
        if (state->proximity && self->position[2] > g_hero_height_limit) {
            state->timer = ((s32)(state->activeTime) * 5 + 2) / 6;
        }
        if (fast_dec_word_timer(&state->timer)) {
            moby_set_state(self, 4, -1);
        }
        break;
    }
}

