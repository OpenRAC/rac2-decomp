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
extern void anim_start_blended(char *, int, int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void func_002A0F48(char *);
extern void mat_normalize_columns(void *);
extern void func_002A10E8(char *);
extern int flag_set_first_pending(char *);
extern int FastDecTimer(void *);
extern float IntToFloat(int);
extern void chainblade_release_held_actors(char *);

/* Per-frame update for moby class 2581. Updates a lift-like moby that slides along its direction while its animation plays, and keeps a child moby stuck to its joint. */
void sliding_l02_platform_update(Moby *moby) {
    float start_pos[4] __attribute__((aligned(16)));
    /* Separate initial and final query events use four measured local vectors. */
    float move_delta[4] __attribute__((aligned(16)));
    float joint_pos[4] __attribute__((aligned(16)));
    float rotated_offset[4] __attribute__((aligned(16)));
    SlidingPlatformVars *vars = moby->pvars;
    Vector *source_row;
    Vector *dest_row;
    int i;
    qcopy(start_pos, moby->position);
    switch (moby->state) {
    case 0:
        vars->unk_10 = 0;
        vars->unk_14 = 0;
        vars->unk_18 = 0;
        moby_set_state(moby, 2, -1);
        if (moby->next_seq != 0) anim_start_blended(moby, 0, 0, 0);
        moby->anim_speed = 0.0f;
        vec_scale_to_length(move_delta, moby->rot_rows[1], 2.0f);
        FastVecAdd(moby->position, moby->position, move_delta);
        qcopy(vars, moby->position);
        vars->child = CreateMoby(0x1172 /* moby class 4466 */);
        if (vars->child == 0) return;
        *(unsigned short *)(((char *)vars->child) + 0x34) |= 0x41;
        *(unsigned char *)(((char *)vars->child) + 0x30) = moby->update_dist;
        *(short *)(((char *)vars->child) + 0x32) = 0;
        moby_transform_joint_to_world(moby, 0, (char *)joint_pos);
        matrix_mul_vec3(rotated_offset, g_sliding_platform_local_offset, moby->rot_rows);
        FastVecAdd(joint_pos, rotated_offset, joint_pos);
        {
            char *child = vars->child;
            qcopy(child + 0x10, joint_pos);
            func_002A0F48(child);
        }
        {
            Vector *row = (Vector *)moby->rot_rows;
            Vector *out = (Vector *)(((char *)vars->child) + 0xC0);
            int count = 0;
            do {
                qcopy(out, row);
                count++;
                row++;
                out++;
            } while (count < 3);
        }
        mat_normalize_columns(((char *)vars->child) + 0xC0);
        func_002A10E8(vars->child);
        *(unsigned short *)(((char *)vars->child) + 0x34) |= 6;
        break;
    case 1:
        if (flag_set_first_pending(moby)) vars->timer_22 = 19;
        if (!FastDecTimer(&vars->timer_22)) {
            vec_scale_to_length(move_delta, moby->rot_rows[1], 2.0f / IntToFloat(19));
            FastVecAdd(moby->position, moby->position, move_delta);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            qcopy(moby->position, vars);
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) vars->timer_22 = 19;
        if (!FastDecTimer(&vars->timer_22)) {
            vec_scale_to_length(move_delta, moby->rot_rows[1], -2.0f / IntToFloat(19));
            FastVecAdd(moby->position, moby->position, move_delta);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        moby_set_state(moby, 5, -1);
        moby->anim_speed = 1.0f;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 0);
        chainblade_release_held_actors(moby);
        break;
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->timer_20 = 90;
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (!vars->timer_20) {
        moby->anim_speed = 1.0f;
        if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 0);
        moby_set_state(moby, 7, -1);
        } else {
            FastDecTimer(&vars->timer_20);
        }
        break;
    case 7:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 3) anim_start_blended(moby, 3, 0, 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (vars->child && moby->anim_speed != 0.0f) {
        moby_transform_joint_to_world(moby, 0, (char *)move_delta);
        matrix_mul_vec3(joint_pos, g_sliding_platform_local_offset, moby->rot_rows);
        FastVecAdd(move_delta, joint_pos, move_delta);
        {
            char *child = vars->child;
            qcopy(child + 0x10, move_delta);
            func_002A0F48(child);
        }
        {
        char *childMatrix = vars->child;
        source_row = (Vector *)moby->rot_rows;
        dest_row = (Vector *)(childMatrix + 0xC0);
        for (i = 0; i < 3; i++) {
            *dest_row = *source_row;
            source_row++;
            dest_row++;
        }
        mat_normalize_columns(childMatrix + 0xC0);
        }
        func_002A10E8(vars->child);
        *(unsigned short *)(((char *)vars->child) + 0x34) |= 6;
    }
}
