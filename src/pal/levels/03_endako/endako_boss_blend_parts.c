#include "common.h"
#include "pvars/endako_boss.h"
#include "structs/moby.h"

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
    EndakoBossVars *state = entity->pvars;

    if (state->unk_0D1 == 0) AttachManipulator(entity, 7, (u8 *)state + 0xD0);
    build_axis_rotation_quaternion((u8 *)state + 0xE0, 2, state->rotor_angle);
    state->rotor_angle = fast_subtract_rotations(state->rotor_angle, 0.49916422f);
    moby_update_eased_node(entity, &state->joint0_turn, 0, 0.0432f, 0.43200004f);
    moby_update_eased_node(entity, &state->joint1_turn, 1, 0.0432f, 0.43200004f);
}

