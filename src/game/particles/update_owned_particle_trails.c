#include "common.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/hit_info.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/miniturret.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;

extern char g_owned_particle_trails[][0x30];

#define PARTICLE_TRAIL_COUNT 100

/* A shot that is on its way. */
typedef struct {
    Vec4 position, velocity;
    float timer; /* frames left */
    Moby *owner; /* 0: it is free */
    u8 unk_28[8];
} ParticleTrail;

/* The part of the owner's own data that this file uses. */

#define WEAPON_ID 0x29 /* the weapon of these shots; its name is not known */

extern CollisionHit g_collision_hit; /* linker name of g_collision_hit (assumed) */
extern WeaponRow g_weapon_table[]; /* linker name of g_weapon_table (assumed) */
extern u8 g_item_slot_to_record[];

/* Moves the shots of an owner. One that hits a creature or a target hurts it; every hit makes a burst of sparks and ends
   the shot, and so do its timer and the edge of the world, without sparks. */
void UpdateOwnedParticleTrails(Moby *owner)
{
    MiniturretVars *vars = owner->pvars;
    Vec4 previous, push;
    HitInfo hit_info;
    ParticleTrail *trail;
    Moby *hit; /* KEPT: first the address of the position and then the moby that was hit, as one variable. */
    CollisionHit *collision;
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
            --vars->shots;
            continue;
        }
        if ((trail->position.f[0] < 2.0f) || (trail->position.f[0] > 1021.0f)
            || (trail->position.f[1] < 2.0f) || (trail->position.f[1] > 1021.0f)
            || (trail->position.f[2] < 2.0f) || (trail->position.f[2] > 1021.0f)) {
            trail->owner = 0;
            --vars->shots;
            continue;
        }
        qcopy(&previous, hit);
        FastVecAdd(&trail->position, &trail->position, &trail->velocity);
        if (!CollLine(&previous, &trail->position, 0, owner, 0)) {
            continue;
        }
        collision = &g_collision_hit;
        hit = collision->moby;
        if (hit) {
            if (((hit->flags & MOBY_IS_TARGET) || (hit->pclass->type == MOBY_TYPE_CREATURE))
                && (hit != g_hero.moby) && (hit->oclass != MOBY_CLASS_MINITURRET)) {
                WeaponRow *weapon;

                vec_scale_to_length(&push, &trail->velocity, 1.0f);
                weapon = &g_weapon_table[g_item_slot_to_record[WEAPON_ID]];
                make_hit_descriptor((char *)&hit_info, (int)owner, 0x210000, (Quad16 *)&push, weapon->damage);
                hit_info.source_class = owner->oclass;
                hit_info.strength = 3;
                hit_info.kind = 5;
                QueueMobyImpact(hit, &hit_info);
                /* 0xB8: the moby that made the owner (rac1-decomp's meaning, assumed). */
                weapon_start_health_drain(hit, WEAPON_ID, (int)owner->parent);
                trail->owner = 0;
                --vars->shots;
                part_spawn_impact_burst(&g_collision_hit.point, 6);
            } else {
                /* KEPT: set before the shot is freed, for retail's order. */
                void *position = &g_collision_hit.point;

                trail->owner = 0;
                --vars->shots;
                part_spawn_impact_burst(position, 3);
            }
        } else {
            trail->owner = 0;
            --vars->shots;
            part_spawn_impact_burst(&g_collision_hit.point, 3);
        }
    }
}
