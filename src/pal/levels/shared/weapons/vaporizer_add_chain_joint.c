#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* vaporizer_add_chain_joint_pal, the PAL copy of vaporizer_add_chain_joint: the same C, where 0.016666668f becomes
   0.020000001f. */
#include "pvars/vaporizer_bolt.h"
#include "structs/moby.h"
#include "structs/chain_joint.h"

extern void vaporizer_set_chain_joint_offset(char *rec, int index);

extern float g_vaporizer_joint_angle_min __attribute__((sda));
extern float g_vaporizer_joint_angle_max __attribute__((sda));
extern float g_vaporizer_joint_angle_step __attribute__((sda));
extern float g_vaporizer_joint_length __attribute__((sda));
extern float g_vaporizer_joint_spin_min __attribute__((sda));
extern float g_vaporizer_joint_spin_max __attribute__((sda));


/* Places one joint of a table entry's chain at `position`: its angle, length and two
   rates come from level tuning values, then vaporizer_set_chain_joint_offset lays out its offset and
   the entry's joint count advances. The record offset is computed once and added to the
   reloaded chain pointer at every store, as retail's addu order shows. */
void vaporizer_add_chain_joint_pal(Moby *object, char *position)
{
    VaporizerBoltVars *state = object->pvars;
    char **table = (char **)level_get_slot_body(0xc04, state->weapon_slot);
    short index = state->length;
    char **entry;
    int offset = index * 0x30;
    entry = (char **)((state->point_index << 2) + (int)table);
    qcopy(((ChainJoint *)(offset + (int)*entry))->position, position);
    ((ChainJoint *)(offset + (int)*entry))->angle = math_wrap_angle_to_pi(IntToFloat(index) * DEG(1) * g_vaporizer_joint_angle_step);
    ((ChainJoint *)(offset + (int)*entry))->f28 = math_random_float_range(g_vaporizer_joint_angle_min, g_vaporizer_joint_angle_max) * DEG(1);
    ((ChainJoint *)(offset + (int)*entry))->length = g_vaporizer_joint_length;
    ((ChainJoint *)(offset + (int)*entry))->f2c = math_random_signed_float_range(g_vaporizer_joint_spin_min, g_vaporizer_joint_spin_max) * PAL_SPEED(PER_SEC(1));
    vaporizer_set_chain_joint_offset(*entry, index);
    ((unsigned short)state->length)++;
}
