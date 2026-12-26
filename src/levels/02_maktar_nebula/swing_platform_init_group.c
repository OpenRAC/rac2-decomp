#include "common.h"
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L02_003EAA68 is a unit of its own: it needs the opt-in quadword-copy profile with its
   scheduling barrier and the clear's barrier (-frac2-qcopy -frac2-qcopy-barrier
   -frac2-zero-ti-barrier, config/cflags.txt). The zero clear at the top is retail's
   `sq $zero,0($sp)` followed at once by a reload of the group byte, and the entity's +0x10
   quadword reaches the +0x30 of its private data through register addresses; with the copy a
   barrier, retail's own statement order (copy, +0x3C, +0x28) keeps `state + 0x24` after the copy.
   D_L02_001B359C and D_L02_001B35B8 are `sda` arrays of unknown size read as [0]: bare-symbol
   loads, and the `$gp` form in the delay slot of the first walk's `beq`. */


extern unsigned short *g_entity_group_lists[];
extern char *g_moby_l02_pool[] __attribute__((sda));
extern int g_group_max_index[] __attribute__((sda));

extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float FastAddRotations(float, float);

/* Sets up the group of swing platforms that share the actor's group number,
   giving each a start position and state. */
void swing_platform_init_group(Moby *actor) {
    MaktarNebulaSwingPlatformVars *state;
    float center[4];
    float off[4];
    int first;
    unsigned short *listEntry;
    Moby *entity;

    if (actor->group == MOBY_NO_GROUP)
        return;
    first = 0;
    state = actor->pvars;
    *(VecQuad *)center = 0;
    for (listEntry = g_entity_group_lists[actor->group];
         actor->group != MOBY_NO_GROUP && actor->group <= g_group_max_index[0] && listEntry != 0 &&
         ((listEntry != 0 && (short)listEntry[-1] >= 0) || listEntry == g_entity_group_lists[actor->group]);
         listEntry++) {
        entity = g_moby_l02_pool[0] + ((*listEntry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity->oclass == 0xAB0 /* moby class 2736 */) {
            char *entityVars = entity->pvars;

            *(VecQuad *)(entityVars + 0x30) = *(VecQuad *)entity->position;
            *(float *)(entityVars + 0x3C) = actor->rot[2];
            *(char **)(entityVars + 0x28) = (char *)state + 0x24;
            if (*(int *)entityVars != 0) {
                if (first == 0) {
                    *(int *)entityVars = 2;
                    first = 1;
                }
                FastVecAdd(center, center, entity->position);
                entity->state = 2;
            } else {
                entity->state = 1;
            }
        }
    }
    FastVecScale(center, center, 0.5f);
    vec_scale_to_length(off, actor->rot_rows[1], 0.5f);
    off[2] -= 0.5f;
    for (listEntry = g_entity_group_lists[actor->group];
         actor->group != MOBY_NO_GROUP && actor->group <= g_group_max_index[0] && listEntry != 0 &&
         ((listEntry != 0 && (short)listEntry[-1] >= 0) || listEntry == g_entity_group_lists[actor->group]);
         listEntry++) {
        entity = g_moby_l02_pool[0] + ((*listEntry & 0x7FFF) << 8);
        if (entity == 0)
            break;
        if (entity->oclass == 0xAB0 /* moby class 2736 */ && *((int *)entity->pvars) == 0) {
            ((unsigned char *)entity)[0x30] = 0xFF;
            entity->rot[2] = FastAddRotations(entity->rot[2], 1.5707965f);
            entity->rot[0] = 3.1415927f;
            FastVecAdd(entity->position, center, off);
            entity->collision = 0;
            entity->flags = (entity->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        }
    }
}
