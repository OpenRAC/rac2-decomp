#include "structs/moby.h"
#include "names.h"

typedef int VectorBits __attribute__((mode(TI)));
typedef union { VectorBits word; float f[4]; } Vector;
typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;

extern void FastVecAdd(void *out, void *a, void *b);
extern char g_owned_particle_trails[][0x30];

#define PARTICLE_TRAIL_COUNT 100

/* A shot that is on its way. */
typedef struct {
    Vector position, velocity;
    float timer; /* frames left */
    Moby *owner; /* 0: it is free */
    u8 unk_28[8];
} ParticleTrail;

/* The part of the owner's own data that this file uses. */
typedef struct {
    u8 unk_00[0x64];
    /* 0x64 */ s32 trail_count; /* how many are on their way */
} OwnerVars;

/* The part of a moby class that this file reads. */
typedef struct {
    u8 unk_00[0x46];
    /* 0x46 */ s16 type;
} MobyClass;

#define MOBY_IS_TARGET 0x1000 /* Moby.flags: weapons can aim at it (rac1-decomp's meaning, assumed) */
#define MOBY_TYPE_CREATURE 5 /* what lives and fights (rac1-decomp's meaning, assumed) */

/* What a hit carries. make_hit_descriptor fills most of it. */
typedef struct {
    Quad16 push;
    int source, flags;
    u8 kind, strength;
    u16 source_class;
    float damage;
    int has_push;
    float second_damage;
} HitInfo;

typedef struct {
    u8 unk_00[0x70];
    /* 0x70 */ float damage;
    u8 unk_74[0xE0 - 0x74];
} WeaponRecord;

typedef struct {
    u8 unk_00[0x18];
    /* 0x18 */ Moby *moby; /* 0: it was the level */
    u8 unk_1C[4];
    /* 0x20 */ Vector position;
} CollisionResult;

typedef struct {
    u8 unk_00[0x2290];
    /* 0x2290 */ Moby *moby;
} HeroState;

#define WEAPON_ID 0x29 /* the weapon of these shots; its name is not known */

extern CollisionResult ref_003054E8_00; /* linker name of g_collision_hit (assumed) */
extern WeaponRecord ref_003054E8_02[]; /* linker name of g_weapon_table (assumed) */
extern u8 g_item_slot_to_record[];
extern HeroState g_hero_state;
extern int fast_dec_float_timer(float *timer); /* counts a frame off a float timer; true when it has run out (assumed) */
extern int CollLine(void *from, void *to, int flags, void *skip, void *hit);
extern void vec_scale_to_length(void *out, void *vector, float length);
extern void make_hit_descriptor(char *hit, int source, int flags, float damage, Quad16 *push);
extern void QueueMobyImpact(Moby *target, void *hit);
extern int weapon_start_health_drain(Moby *target, int weapon, int owner);
extern void part_spawn_impact_burst(void *position, int count);

/* Moves the shots of an owner. One that hits a creature or a target hurts it; every hit makes a burst of sparks and ends
   the shot, and so do its timer and the edge of the world, without sparks. */
void UpdateOwnedParticleTrails(Moby *owner)
{
    OwnerVars *vars = owner->pvars;
    Vector previous, push;
    HitInfo hit_info;
    ParticleTrail *trail;
    Moby *hit; /* KEPT: first the address of the position and then the moby that was hit, as one variable. */
    CollisionResult *collision;
    int index;
    char (*table)[0x30] = g_owned_particle_trails;

    for (index = 0; index < PARTICLE_TRAIL_COUNT; ++index) {
        trail = (ParticleTrail *)table[index];
        if (trail->owner != owner) {
            continue;
        }
        hit = (Moby *)&trail->position;
        if (fast_dec_float_timer(&trail->timer)) {
            trail->owner = 0;
            --vars->trail_count;
            continue;
        }
        if ((trail->position.f[0] < 2.0f) || (trail->position.f[0] > 1021.0f)
            || (trail->position.f[1] < 2.0f) || (trail->position.f[1] > 1021.0f)
            || (trail->position.f[2] < 2.0f) || (trail->position.f[2] > 1021.0f)) {
            trail->owner = 0;
            --vars->trail_count;
            continue;
        }
        qcopy(&previous, hit);
        FastVecAdd(&trail->position, &trail->position, &trail->velocity);
        if (!CollLine(&previous, &trail->position, 0, owner, 0)) {
            continue;
        }
        collision = &ref_003054E8_00;
        hit = collision->moby;
        if (hit) {
            if (((hit->flags & MOBY_IS_TARGET) || (((MobyClass *)hit->pclass)->type == MOBY_TYPE_CREATURE))
                && (hit != g_hero_state.moby) && (hit->oclass != MOBY_CLASS_MINITURRET)) {
                WeaponRecord *weapon;

                vec_scale_to_length(&push, &trail->velocity, 1.0f);
                weapon = &ref_003054E8_02[g_item_slot_to_record[WEAPON_ID]];
                make_hit_descriptor((char *)&hit_info, (int)owner, 0x210000, weapon->damage, (Quad16 *)&push);
                hit_info.source_class = *(u16 *)&owner->oclass;
                hit_info.strength = 3;
                hit_info.kind = 5;
                QueueMobyImpact(hit, &hit_info);
                /* 0xB8: the moby that made the owner (rac1-decomp's meaning, assumed). */
                weapon_start_health_drain(hit, WEAPON_ID, (int)owner->parent);
                trail->owner = 0;
                --vars->trail_count;
                part_spawn_impact_burst(&ref_003054E8_00.position, 6);
            } else {
                /* KEPT: set before the shot is freed, for retail's order. */
                void *position = &ref_003054E8_00.position;

                trail->owner = 0;
                --vars->trail_count;
                part_spawn_impact_burst(position, 3);
            }
        } else {
            trail->owner = 0;
            --vars->trail_count;
            part_spawn_impact_burst(&ref_003054E8_00.position, 3);
        }
    }
}
