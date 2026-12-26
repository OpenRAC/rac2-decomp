#include "common.h"
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L02_003EAE10 is a unit of its own: it reads $gp data (hence -G8) and needs the opt-in
   clear profile (-frac2-zero-ti-barrier, docs/build/compiler-notes.md): with it, the load of the
   state's +0x3C float follows the 16-byte clear at once, as retail has it. */


extern u16 *g_entity_group_lists[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_group_max_index __attribute__((sda));

extern void euler_rotation_basis(float *, float *);
extern void matrix_from_basis_rows(float *, float *);
extern void FastVecSub(float *, float *, float *);
extern void matrix_mul_vec3(float *, float *, float *);
extern float math_fabs(float);

/* Checks that no other waiting platform of the group sits farther along its
   swing than this one. */
int swing_platform_is_leading(Moby *actor) {
    MaktarNebulaSwingPlatformVars *state = actor->pvars;
    float angles[4];
    float rotation[12];
    float inverse[16];
    float offset[4];
    float otherOffset[4];
    float limit;
    u16 *listEntry;
    Moby *entity;

    if (actor->group == MOBY_NO_GROUP)
        return 1;
    *(VecQuad *)angles = 0;
    angles[2] = state->unk_30[3];
    euler_rotation_basis(rotation, angles);
    matrix_from_basis_rows(inverse, rotation);
    FastVecSub(offset, state->unk_30, actor->position);
    matrix_mul_vec3(offset, offset, inverse);
    limit = math_fabs(offset[1]);
    for (listEntry = g_entity_group_lists[actor->group];
         actor->group != MOBY_NO_GROUP && actor->group <= g_group_max_index && listEntry != 0 &&
         ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == g_entity_group_lists[actor->group]);
         listEntry++) {
        entity = D_L02_001B359C_1[0] + ((*listEntry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity != (u8 *)actor && entity->oclass == 0xAB0 /* moby class 2736 */ && entity->state == 3) {
            FastVecSub(otherOffset, (float *)(entity->pvars + 0x30), entity->position);
            matrix_mul_vec3(otherOffset, otherOffset, inverse);
            if (limit < math_fabs(otherOffset[1]))
                return 0;
        }
    }
    return 1;
}
