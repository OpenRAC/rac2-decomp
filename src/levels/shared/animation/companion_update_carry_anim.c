#include "common.h"
#include "structs/moby.h"
extern char g_hero_state[];
extern void moby_transform_joint_point(void *, int, void *);
extern void copy_matrix3x4(void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern int anim_copy_entry_data(void *, int, int, void *);
extern void mem_copy_aligned(void *, void *, int);
extern void func_002A0F48(void *);
extern char g_carry_anim_buffer[];

typedef struct { char pad[0x48]; char *animations[1]; } AnimationTable_b0847;

/* Plays the companion's carried-pose animation and keeps it attached to the hero's hand while the hero holds it, blending between animation frames. */
void companion_update_carry_anim(void) {
    char matrix[64] __attribute__((aligned(16)));
    char *hero = g_hero_state;
    Moby *companion = *(char **)(hero + 0xC18);
    companion->shadow_range = 0;
    if ((*(u16 *)(*(char **)(hero + 0x2290) + 0x34) ^ 1) & 1) {
        moby_transform_joint_point(*(void **)(hero + 0x2290), 5, matrix);
        qcopy(companion->position, matrix + 0x30);
        copy_matrix3x4(companion->rot_rows, matrix);
        mat_get_euler_angles(matrix, companion->rot);
        companion->flags &= 0xFFBE;
        if (companion->next_seq != 0x7A) {
            char *buf = g_carry_anim_buffer;
            companion->frame = 1;
            companion->seq = 0x7A;
            companion->next_seq = 0x7A;
            companion->cur_frame_data = anim_copy_entry_data(companion, 0x7A, 1, buf);
            companion->next_frame_data = anim_copy_entry_data(companion, companion->next_seq, companion->next_frame, buf + 0x600);
        } else if (companion->seq == companion->next_seq) {
            companion->anim_time += companion->anim_speed * companion->blend_rate;
        } else {
            companion->anim_time += companion->blend_rate;
        }
        if (companion->anim_time >= 1.0f) {
            char *buf = g_carry_anim_buffer;
            companion->frame = (s8)companion->next_frame;
            companion->cur_frame_data = buf;
            mem_copy_aligned(buf, buf + 0x600, 0x600);
            ++companion->next_frame;
            if (companion->next_frame >= *(u8 *)((((AnimationTable_b0847 *)companion->pclass))->animations[companion->next_seq] + 0x10))
                companion->next_frame = 0;
            companion->next_frame_data = anim_copy_entry_data(companion, companion->next_seq, companion->next_frame, buf + 0x600);
            companion->anim_time = (companion->anim_time - 1.0f) / companion->blend_rate;
            companion->blend_rate = *((float *)companion->cur_frame_data);
            companion->anim_time *= companion->blend_rate;
        }
        func_002A0F48(companion);
    } else {
        companion->flags |= 0x41;
    }
}
