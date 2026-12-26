#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamTestVars {
    /* 0x00 */ u8 pad_00[0x12];
    /* 0x12 */ s16 unk_12;
} BeamTestVars;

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
    BeamTestVars *state = object->pvars;
    *(char **)(local + 16) = object;
    *(int *)(local + 20) = 0x10000;
    *(int *)(local + 32) = 1;
    *(float *)(local + 28) = (&g_weapon_l00_table[g_beam_weapon_index[0]])->damage;
    *(VecQuad *)local = *(VecQuad *)state;
    vec_scale_to_length(local, local, 1.0f);
    *(unsigned short *)(local + 26) = (u16)object->oclass;
    *(float *)(local + 12) = HIT_PUSH_MARK;
    *(unsigned char *)(local + 24) = 1;
    *(unsigned char *)(local + 25) = 1;
    if (state->unk_12 == 1)
        *(VecQuad *)(local + 48) = *(VecQuad *)((char *)state + 0x30);
    else
        *(VecQuad *)(local + 48) = *(VecQuad *)object->position;
    if (CollLine(target, local + 48, 0, g_hero.moby, local) != 0) {
        SpawnConfiguredImpactEffects(object, g_collision_result.point.f);
        if ((void *)g_collision_result.moby != 0)
            weapon_start_health_drain((void *)g_collision_result.moby, 23, (int)object->parent);
        return 1;
    }
    return 0;
}
