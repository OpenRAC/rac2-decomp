#include "common.h"
#include "pvars/moving_beam.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"

extern unsigned char g_beam_weapon_index[];
extern WeaponRow g_weapon_l00_table[];
/* The collision query writes this prefix and additional vector fields after it. */
extern CollisionHit g_collision_result;
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void SpawnConfiguredImpactEffects(char *, void *);
extern int weapon_start_health_drain(void *, int, int);

/* Checks if the beam hits something on its way, and if so shows the impact and returns 1. */
int beam_test_segment_hit(Moby *object, void *target)
{
    char local[64];
    MovingBeamVars *state = object->pvars;
    *(char **)(local + 0x10) = object;
    *(int *)(local + 0x14) = 0x10000;
    *(int *)(local + 0x20) = 1;
    *(float *)(local + 0x1C) = (&g_weapon_l00_table[g_beam_weapon_index[0]])->damage;
    *(VecQuad *)local = *(VecQuad *)state->beam_start;
    vec_scale_to_length(local, local, 1.0f);
    *(unsigned short *)(local + 0x1A) = (u16)object->oclass;
    *(float *)(local + 0xC) = HIT_PUSH_MARK;
    *(unsigned char *)(local + 0x18) = 1;
    *(unsigned char *)(local + 0x19) = 1;
    if (state->owner_is_hero == 1)
        *(VecQuad *)(local + 0x30) = *(VecQuad *)state->position;
    else
        *(VecQuad *)(local + 0x30) = *(VecQuad *)object->position;
    if (CollLine(target, local + 48, 0, g_hero.moby, local) != 0) {
        SpawnConfiguredImpactEffects(object, g_collision_result.point.f);
        if ((void *)g_collision_result.moby != 0)
            weapon_start_health_drain((void *)g_collision_result.moby, 23, (int)object->parent);
        return 1;
    }
    return 0;
}
