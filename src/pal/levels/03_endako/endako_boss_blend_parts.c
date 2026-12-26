#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoBossBlendPartsVars {
    /* 0x00 */ u8 pad_00[0xD1];
    /* 0xD1 */ u8 unk_D1;
    /* 0xD2 */ u8 pad_D2[0x266];
    /* 0x338 */ f32 unk_338;
} EndakoBossBlendPartsVars;

extern u8 g_sound_l03_slot_table[];
extern void AttachManipulator(void *entity, int id, void *target);
extern void build_axis_rotation_quaternion(void *target, int a, float f);
extern float fast_subtract_rotations(float f0, float f1);
extern void moby_update_eased_node(void *entity, void *target, int a, float f0, float f1);
extern void endako_boss_blend_parts(u8 *entity);
extern u8 *g_moby_record_base __attribute__((sda));
extern u8 *g_entity_id_lists[];
extern u8 g_status_flag_b[0x40] __attribute__((sda));

/* func_L03_003F64E8 lives in L03_003F64E8-g8.c */

/* steps the entity's two blend channels and its rate */
void endako_boss_blend_parts_pal(Moby *entity) {
    EndakoBossBlendPartsVars *state = entity->pvars;

    if (state->unk_D1 == 0) AttachManipulator(entity, 7, (u8 *)state + 0xD0);
    build_axis_rotation_quaternion((u8 *)state + 0xE0, 2, state->unk_338);
    state->unk_338 = fast_subtract_rotations(state->unk_338, 0.49916422f);
    moby_update_eased_node(entity, (u8 *)state + 0x110, 0, 0.0432f, 0.43200004f);
    moby_update_eased_node(entity, (u8 *)state + 0x190, 1, 0.0432f, 0.43200004f);
}

