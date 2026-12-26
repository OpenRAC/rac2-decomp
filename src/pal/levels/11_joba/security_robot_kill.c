#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSecurityRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x28D];
    /* 0x2B1 */ u8 unk_2B1;
    /* 0x2B2 */ u8 unk_2B2;
    /* 0x2B3 */ u8 pad_2B3[0x1D];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x74];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 pad_358[0xE];
    /* 0x366 */ s16 unk_366;
} JobaSecurityRobotVars;

typedef int TI128 __attribute__((mode(TI)));

extern void arena_add_waiting_fighter(s32 a0, int a1);
extern void FastMemSet(char *a0, int a1, int a2);
extern void security_robot_destroy_held_item_pal(char *self, TI128 *pos);
extern void AttachManipulator(char *a0, int a1, char *a2);
extern void vec_random_direction(void *a0, float f12, float f13);
extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                              float f15, int a3);
extern void moby_set_anim_type_three_pal(char *a0, int a1, int a2);
extern void part_queue_moby_for_glow(char *a0, int a1, char *a2);
void security_robot_deactivate(char *a0);

/* func_PAL_L11_0044F420, the PAL copy of func_L11_00449970: the same C, where 1/60 and 0.05 become
   0.02 and 0.06 and the object's flag bit 0x1000 (halfword +0x34) is also cleared.
   The moby's death path: clears the spawn flags, hands the last position to the scene
   manager, resets the 0x2B0 rig and leaves the object in its dead state. */
void security_robot_kill_pal(Moby *object, int skip_anim, int deactivate_now)
{
    JobaSecurityRobotVars *state = object->pvars;
    char *rig;
    TI128 vector;
    float rig_scale;

    state->unk_20 = 0;
    if (state->unk_366 == 1)
        arena_add_waiting_fighter((s32)object->parent, 0xD98);
    state->unk_366 = 0;
    state->unk_350 = 0;
    if (state->unk_354 != 0) {
        vector = *(TI128 *)((char *)(long)state->unk_354 + 0x10);
        security_robot_destroy_held_item_pal(object, &vector);
    }
    if (state->unk_2B1 == 0) {
        rig = (char *)state + 0x2B0;
        FastMemSet(rig, 0, 0x40);
        AttachManipulator(object, 3, rig);
        rig_scale = 1.0e-4f;
        state->unk_2B2 = 1;
        state->unk_2D8 = rig_scale;
        state->unk_2D4 = rig_scale;
        state->unk_2D0 = rig_scale;
        vec_random_direction((char *)&vector, 0.020000001f, 0.060000002f);
        part_spawn_masked_debris_pal(object, 0x20, (char *)&vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    object->flags &= ~MOBY_IS_TARGET;
    object->collision = 0;
    if (skip_anim == 0)
        moby_set_anim_type_three_pal(object, 0, -1);
    if (deactivate_now == 0)
        part_queue_moby_for_glow(object, 0, (char *)security_robot_deactivate);
    else
        security_robot_deactivate(object);
}
