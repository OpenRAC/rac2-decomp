#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlidingPlatformVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *child;
    /* 0x20 */ s16 timer_20;
    /* 0x22 */ s16 timer_22;
} SlidingPlatformVars;

typedef int Vector __attribute__((mode(TI)));
extern float g_sliding_platform_local_offset[4] __attribute__((sda));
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
extern float IntToFloat(int);
extern void chainblade_release_held_actors_pal(char *);

/* Per-frame update for moby class 2581. Updates a lift-like moby that slides along its direction while its animation plays, and keeps a child moby stuck to its joint. */
void sliding_l02_platform_update_pal(Moby *self) {
    float offset[4] __attribute__((aligned(16)));
    /* Separate initial and final query events use four measured local vectors. */
    float updated[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float transformed[4] __attribute__((aligned(16)));
    SlidingPlatformVars *state = self->pvars;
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
        self->anim_speed = 0.0f;
        vec_scale_to_length(updated, self->rot_rows[1], 2.0f);
        FastVecAdd(self->position, self->position, updated);
        qcopy(state, self->position);
        state->child = CreateMoby(0x1172);
        if (state->child == 0) return;
        *(unsigned short *)(((char *)state->child) + 0x34) |= 0x41;
        *(unsigned char *)(((char *)state->child) + 0x30) = self->update_dist;
        *(short *)(((char *)state->child) + 0x32) = 0;
        moby_transform_joint_to_world(self, 0, (char *)position);
        matrix_mul_vec3(transformed, g_sliding_platform_local_offset, self->rot_rows);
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
        if (flag_set_first_pending(self)) state->timer_22 = 16;
        if (!FastDecTimer(&state->timer_22)) {
            vec_scale_to_length(updated, self->rot_rows[1], 2.0f / IntToFloat(16));
            FastVecAdd(self->position, self->position, updated);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            qcopy(self->position, state);
            self->anim_speed = 0.0f;
            moby_set_state(self, 2, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) state->timer_22 = 16;
        if (!FastDecTimer(&state->timer_22)) {
            vec_scale_to_length(updated, self->rot_rows[1], -2.0f / IntToFloat(16));
            FastVecAdd(self->position, self->position, updated);
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            self->anim_speed = 0.0f;
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        moby_set_state(self, 5, -1);
        self->anim_speed = 1.0f;
        if (self->next_seq != 1) anim_start_blended_pal(self, 1, 0, 0);
        chainblade_release_held_actors_pal(self);
        break;
    case 5:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            state->timer_20 = 75;
            self->anim_speed = 0.0f;
            moby_set_state(self, 6, -1);
        }
        break;
    case 6:
        if (!state->timer_20) {
        self->anim_speed = 1.0f;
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
    if (state->child && self->anim_speed != 0.0f) {
        moby_transform_joint_to_world(self, 0, (char *)updated);
        matrix_mul_vec3(position, g_sliding_platform_local_offset, self->rot_rows);
        FastVecAdd(updated, position, updated);
        {
            char *child = state->child;
            qcopy(child + 0x10, updated);
            func_002A0F48(child);
        }
        {
        char *child_matrix = state->child;
        source = (Vector *)self->rot_rows;
        destination = (Vector *)(child_matrix + 0xC0);
        for (i = 0; i < 3; i++) {
            *destination = *source;
            source++;
            destination++;
        }
        mat_normalize_columns(child_matrix + 0xC0);
        }
        func_002A10E8(state->child);
        *(unsigned short *)(((char *)state->child) + 0x34) |= 6;
    }
}
