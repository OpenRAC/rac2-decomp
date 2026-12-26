#include "names.h"
/* func_PAL_L11_0041BA00, the PAL copy of func_L11_00416D70: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_L11_00417340 becomes func_PAL_L11_0041C088; scale D_L11_001B0D98; scale D_L11_001B0D98; scale D_L11_001B0D98; scale D_L11_001B0D90; wrap D_L11_001B0D98 (((int)({e}) * 5 + 2) / 6). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlidingGateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *child;
    /* 0x20 */ s16 timer_20;
    /* 0x22 */ s16 timer_22;
} SlidingGateVars;

typedef int Vector __attribute__((mode(TI)));
extern float g_l11_gate_local_offset[4] __attribute__((sda));
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void func_002A0F48(char *);
extern void mat_normalize_columns(void *);
extern void func_002A10E8(char *);
extern int flag_set_first_pending(char *);
extern int FastDecTimer(void *);
extern void joba_place_child_mobys_pal(char *);

typedef struct { char pad[0x48]; float f48; } Obj48;
extern int g_l11_gate_open_timer_init __attribute__((sda));
extern float g_l11_gate_slide_distance __attribute__((sda));
extern int g_l11_gate_slide_frame_count __attribute__((sda));

/* Runs a sliding gate with a child part attached to it: it plays open and close animations,
   moves a little, and keeps the child part in place on it (PAL: 50 Hz timings). */
void sliding_l11_gate_update_pal(Moby *self) {
    float offset[4] __attribute__((aligned(16)));
    /* Separate initial and final query events use four measured local vectors. */
    float updated[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float transformed[4] __attribute__((aligned(16)));
    SlidingGateVars *state = self->pvars;
    Vector *source;
    Vector *destination;
    int i;
    qcopy(offset, self->position);
    switch (self->state) {
    case 0:
        state->unk_10 = 0;
        state->unk_14 = 0;
        state->unk_18 = 0;
        moby_set_state(self, 2, -1);
        if (self->next_seq != 0) anim_start_blended_pal(self, 0, 0, 0);
        ((Obj48 *)self)->f48 = 0.0f;
        vec_scale_to_length(updated, self->rot_rows[1], g_l11_gate_slide_distance);
        FastVecAdd(self->position, self->position, updated);
        qcopy(state, self->position);
        state->child = CreateMoby(0x1172);
        if (state->child == 0) return;
        *(unsigned short *)(((char *)state->child) + 0x34) |= 0x41;
        *(unsigned char *)(((char *)state->child) + 0x30) = self->update_dist;
        *(short *)(((char *)state->child) + 0x32) = 0;
        moby_transform_joint_to_world(self, 0, (char *)position);
        matrix_mul_vec3(transformed, g_l11_gate_local_offset, self->rot_rows);
        FastVecAdd(position, transformed, position);
        {
            char *child = state->child;
            qcopy(child + 0x10, position);
            func_002A0F48(child);
        }
        {
            Vector *row = (Vector *)self->rot_rows;
            Vector *out = (Vector *)(((char *)state->child) + 0xC0);
            int count = 0;
            do {
                qcopy(out, row);
                count++;
                row++;
                out++;
            } while (count < 3);
        }
        mat_normalize_columns(((char *)state->child) + 0xC0);
        func_002A10E8(state->child);
        *(unsigned short *)(((char *)state->child) + 0x34) |= 6;
        break;
    case 1:
        if (flag_set_first_pending(self)) state->timer_22 = (((int)(g_l11_gate_slide_frame_count) * 5 + 2) / 6);
        if (!FastDecTimer(&state->timer_22)) {
            vec_scale_to_length(updated, self->rot_rows[1], g_l11_gate_slide_distance / (float)(((int)(g_l11_gate_slide_frame_count) * 5 + 2) / 6));
            FastVecAdd(self->position, self->position, updated);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            qcopy(self->position, state);
            ((Obj48 *)self)->f48 = 0.0f;
            moby_set_state(self, 2, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) state->timer_22 = (((int)(g_l11_gate_slide_frame_count) * 5 + 2) / 6);
        if (!FastDecTimer(&state->timer_22)) {
            vec_scale_to_length(updated, self->rot_rows[1], -g_l11_gate_slide_distance / (float)(((int)(g_l11_gate_slide_frame_count) * 5 + 2) / 6));
            FastVecAdd(self->position, self->position, updated);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            ((Obj48 *)self)->f48 = 0.0f;
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        moby_set_state(self, 5, -1);
        ((Obj48 *)self)->f48 = 1.0f;
        if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 0);
        joba_place_child_mobys_pal(self);
        break;
    case 5:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            state->timer_20 = (((int)(g_l11_gate_open_timer_init) * 5 + 2) / 6);
            ((Obj48 *)self)->f48 = 0.0f;
            moby_set_state(self, 6, -1);
        }
        break;
    case 6:
        if (!state->timer_20) {
        ((Obj48 *)self)->f48 = 1.0f;
        if (self->next_seq != 2) anim_start_blended_pal(self, 2, 0, 0);
        moby_set_state(self, 7, -1);
        } else {
            FastDecTimer(&state->timer_20);
        }
        break;
    case 7:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (self->next_seq != 3) anim_start_blended_pal(self, 3, 0, 0);
            moby_set_state(self, 1, -1);
        }
        break;
    }
    if (state->child && ((Obj48 *)self)->f48 != 0.0f) {
        moby_transform_joint_to_world(self, 0, (char *)updated);
        matrix_mul_vec3(position, g_l11_gate_local_offset, self->rot_rows);
        FastVecAdd(updated, position, updated);
        {
            char *child = state->child;
            qcopy(child + 0x10, updated);
            func_002A0F48(child);
        }
        {
        char *childMatrix = state->child;
        source = (Vector *)self->rot_rows;
        destination = (Vector *)(childMatrix + 0xC0);
        for (i = 0; i < 3; i++) {
            *destination = *source;
            source++;
            destination++;
        }
        mat_normalize_columns(childMatrix + 0xC0);
        }
        func_002A10E8(state->child);
        *(unsigned short *)(((char *)state->child) + 0x34) |= 6;
    }
}
