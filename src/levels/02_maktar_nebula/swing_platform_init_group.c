#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* swing_platform_init_group is a unit of its own: it needs the opt-in quadword-copy profile with its
   scheduling barrier and the clear's barrier (-frac2-qcopy -frac2-qcopy-barrier
   -frac2-zero-ti-barrier, config/cflags.txt). The zero clear at the top is retail's
   `sq $zero,0($sp)` followed at once by a reload of the group byte, and the entity's +0x10
   quadword reaches the +0x30 of its private data through register addresses; with the copy a
   barrier, retail's own statement order (copy, +0x3C, +0x28) keeps `state + 0x24` after the copy.
   g_moby_pool_start_l02 and g_moby_group_count_l02 are `sda` arrays of unknown size read as [0]: bare-symbol
   loads, and the `$gp` form in the delay slot of the first walk's `beq`. */


extern unsigned short *g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02[] __attribute__((sda));
extern int g_moby_group_count_l02[] __attribute__((sda));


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
    for (listEntry = g_moby_group_lists_l02[actor->group];
         actor->group != MOBY_NO_GROUP && actor->group <= g_moby_group_count_l02[0] && listEntry != 0 &&
         ((listEntry != 0 && (short)listEntry[-1] >= 0) || listEntry == g_moby_group_lists_l02[actor->group]);
         listEntry++) {
        entity = &g_moby_pool_start_l02[0][*listEntry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->oclass == MOBY_CLASS_SWING_PLATFORM) {
            MaktarNebulaSwingPlatformVars *entityVars = entity->pvars;

            vec_copy(entityVars->home, entity->position);
            entityVars->home[3] = actor->rot[2];
            entityVars->swing_frame = &state->value_24;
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
    for (listEntry = g_moby_group_lists_l02[actor->group];
         actor->group != MOBY_NO_GROUP && actor->group <= g_moby_group_count_l02[0] && listEntry != 0 &&
         ((listEntry != 0 && (short)listEntry[-1] >= 0) || listEntry == g_moby_group_lists_l02[actor->group]);
         listEntry++) {
        entity = &g_moby_pool_start_l02[0][*listEntry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->oclass == MOBY_CLASS_SWING_PLATFORM && *((int *)entity->pvars) == 0) {
            ((unsigned char *)entity)[0x30] = 0xFF;
            entity->rot[2] = FastAddRotations(entity->rot[2], DEG(90));
            entity->rot[0] = PI;
            FastVecAdd(entity->position, center, off);
            entity->collision = 0;
            entity->flags = (entity->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        }
    }
}
