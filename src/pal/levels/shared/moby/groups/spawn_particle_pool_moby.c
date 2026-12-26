/* func_PAL_L00_003CF868, the PAL copy of func_L00_003CB980: the same C, where the lifetime 160
 * becomes 133, the timer 20 becomes 17 and the direction scale 1.0f becomes 1.2f, so the effect
 * call's 1.0f arguments are now their own constant. Separate -G8 unit: the pool counters are
 * read through $gp, and the position copies are 16-byte (TImode) assignments. Saving the position
 * through the volatile qcopy keeps the 1.2f in a saved register: it has one use, and combine
 * would otherwise carry the constant across the plain assignment to that call.
 */
#include "common.h"
#include "structs/hero.h"

typedef int L00PoolQuad __attribute__((mode(TI)));

/* Measured partial layouts (moby fields named after rac1-decomp's Moby); original types and
   game roles are unknown. */
typedef struct {
    unsigned int word_00;
    unsigned int word_04;
    unsigned int word_08;
    unsigned int word_0C;
} L00PoolSlot;

typedef struct {
    char pad_00[0x10];
    float position[4];
    unsigned char state;
    char pad_21[0xF];
    unsigned char update_dist;
    char pad_31;
    short draw_dist;
    char pad_34[0x34];
    char *pvars;
    char pad_6C[0x3E];
    short field_AA;
} L00PoolMoby;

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

typedef struct {
    char pad_00[0x10];
    void *owner;
    char pad_14[0x1C];
} L00PoolParticle;

typedef struct {
    char pad_00[0x8C];
    int field_8C;
    char pad_90[0x10];
} L00PoolTrail;

extern L00PoolSlot g_sheepinator_slot_table[];
extern unsigned int g_sheepinator_record_count __attribute__((sda));
extern int g_sheepinator_pool_initialized __attribute__((sda));
extern L00PoolParticle *g_pool_particles MACRO_ADDR;
extern L00PoolTrail *g_pool_trails MACRO_ADDR;
extern int sheepinator_is_mode_four(void);
extern L00PoolMoby *CreateMoby(int);
extern int part_alloc_effect_slot(void *, float, float, float, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *mem_round_up_to_16(char *);
extern void part_spawn_pool_particle(void *);

/* Unless func_L00_003CBBD0 reports the table full, creates a 0xA9B moby at position, takes the
   first free of the five D_L00_002472C0 slots for it and counts it in D_L00_001B0138. Its
   effect slot is allocated with the moby moved to g_hero.motion.pos for the call. The first call
   also carves the 64 particle records (D_L00_001B2AD4) and 12 trail records (D_L00_001B2AD8)
   out of the owner's pvars + 8 buffer and clears them; each call then seeds 20 particles
   through func_L00_003CB538. */
L00PoolMoby *SpawnParticlePoolMoby_pal(L00PoolMoby *owner, int value, void *position, void *direction)
{
    char saved[16] __attribute__((aligned(16)));
    L00PoolMoby *object;
    L00PoolState *state;
    char *p;
    float scale;
    int i;

    if (sheepinator_is_mode_four())
        return 0;

    for (i = 0; i < 5 && g_sheepinator_slot_table[i].word_00 != 0; i++)
        ;
    object = CreateMoby(0xA9B);
    if (object != 0) {
        object->update_dist = object->draw_dist = 255;
        state = (L00PoolState *)object->pvars;
        object->state = 0;
        *(L00PoolQuad *)object->position = *(L00PoolQuad *)position;
        scale = 1.2f;

        qcopy(saved, object->position);
        *(L00PoolQuad *)object->position = *(L00PoolQuad *)&g_hero.motion;
        state->effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        *(L00PoolQuad *)object->position = *(L00PoolQuad *)saved;
        vec_scale_to_length(state, direction, scale);
        state->lifetime = 133;
        state->timer = 17;
        state->slot = i;
        g_sheepinator_slot_table[i].word_00 = (unsigned int)object;
        g_sheepinator_record_count++;

        state->scale = 2.5f;
        state->value = value;
        state->field_1C = 0;
        state->field_34 = 0;
        state->field_38 = 0;
        state->owner_field_AA = owner->field_AA;

        p = owner->pvars;
        if (!g_sheepinator_pool_initialized) {
            g_pool_particles = *(L00PoolParticle **)(p + 8);
            p = mem_round_up_to_16((char *)g_pool_particles + 0xC00);
            g_pool_trails = (L00PoolTrail *)p;
            mem_round_up_to_16(p + 0x780);
            g_sheepinator_pool_initialized = 1;
            for (i = 63; i >= 0; i--)
                g_pool_particles[i].owner = 0;
            for (i = 0; i < 12; i++)
                g_pool_trails[i].field_8C = 0;
        }

        for (i = 0; i < 20; i++)
            part_spawn_pool_particle(object);
    }
    return object;
}
