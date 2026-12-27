#include "names.h"
/* SpawnParticlePoolMoby_pal, the PAL copy of SpawnParticlePoolMoby: the same C, where the lifetime 160
 * becomes 133, the timer 20 becomes 17 and the direction scale 1.0f becomes 1.2f, so the effect
 * call's 1.0f arguments are now their own constant. Separate -G8 unit: the pool counters are
 * read through $gp, and the position copies are 16-byte (TImode) assignments. Saving the position
 * through the volatile qcopy keeps the 1.2f in a saved register: it has one use, and combine
 * would otherwise carry the constant across the plain assignment to that call.
 */
#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "globals/sheepinator_slot_entry.h"
#include "globals/pool_particles.h"
#include "globals/pool_trails.h"

/* Measured partial layouts (moby fields named after rac1-decomp's Moby); original types and
   game roles are unknown. */

typedef struct {
    float direction[4];
    int lifetime;
    int slot;
    float scale;
    int field_1C;
    char pad_20[0x10];
    int timer;
    int field_34;
    int field_38;
    int value;
    int owner_field_AA;
    int effect_slot;
} L00PoolState;

extern SheepinatorSlotEntry g_sheepinator_slot_table[];
extern unsigned int g_sheepinator_record_count __attribute__((sda));
extern int g_sheepinator_pool_initialized __attribute__((sda));
extern PoolParticles *g_glow_ring_entries_l00 MACRO_ADDR;
extern PoolTrails *g_spark_slot_pool_l00 MACRO_ADDR;
extern int sheepinator_is_mode_four(void);
extern int part_alloc_effect_slot(void *, float, float, float, void *);
extern void part_spawn_pool_particle(void *);

/* Unless sheepinator_is_mode_four reports the table full, creates a 0xA9B moby at position, takes the
   first free of the five g_sheepinator_slot_table slots for it and counts it in g_sheepinator_record_count. Its
   effect slot is allocated with the moby moved to g_hero.motion.pos for the call. The first call
   also carves the 64 particle records (g_glow_ring_entries_l00) and 12 trail records (g_spark_slot_pool_l00)
   out of the owner's pvars + 8 buffer and clears them; each call then seeds 20 particles
   through part_spawn_pool_particle. */
Moby *SpawnParticlePoolMoby_pal(Moby *owner, int value, void *position, void *direction)
{
    char saved[16] __attribute__((aligned(16)));
    Moby *object;
    L00PoolState *state;
    char *p;
    float scale;
    int i;

    if (sheepinator_is_mode_four())
        return 0;

    for (i = 0; i < 5 && g_sheepinator_slot_table[i].moby != 0; i++)
        ;
    object = CreateMoby(MOBY_CLASS_THROWN_SHOT);
    if (object != 0) {
        object->update_dist = object->draw_dist = 255;
        state = (L00PoolState *)object->pvars;
        object->state = 0;
        vec_copy(object->position, position);
        scale = PAL_SPEED(1.0f);

        qcopy(saved, object->position);
        vec_copy(object->position, &g_hero.motion);
        state->effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        vec_copy(object->position, saved);
        vec_scale_to_length(state, direction, scale);
        state->lifetime = 133;
        state->timer = 17;
        state->slot = i;
        g_sheepinator_slot_table[i].moby = (unsigned int)object;
        g_sheepinator_record_count++;

        state->scale = 2.5f;
        state->value = value;
        state->field_1C = 0;
        state->field_34 = 0;
        state->field_38 = 0;
        state->owner_field_AA = owner->oclass;

        p = owner->pvars;
        if (!g_sheepinator_pool_initialized) {
            g_glow_ring_entries_l00 = *(PoolParticles **)(p + 8);
            p = mem_round_up_to_16((char *)g_glow_ring_entries_l00 + 0xC00);
            g_spark_slot_pool_l00 = (PoolTrails *)p;
            mem_round_up_to_16(p + 0x780);
            g_sheepinator_pool_initialized = 1;
            for (i = 63; i >= 0; i--)
                g_glow_ring_entries_l00[i].owner = 0;
            for (i = 0; i < 12; i++)
                g_spark_slot_pool_l00[i].field_8_c = 0;
        }

        for (i = 0; i < 20; i++)
            part_spawn_pool_particle(object);
    }
    return object;
}
