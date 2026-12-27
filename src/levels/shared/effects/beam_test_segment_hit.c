#include "common.h"
#include "pvars/moving_beam.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/moby.h"

extern unsigned char g_beam_weapon_index[];
/* The collision query writes this prefix and additional vector fields after it. */
extern CollisionHit g_collision_hit_l00;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 *object;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} BeamTestSegmentHitLocal;

/* Checks if the beam hits something on its way, and if so shows the impact and returns 1. */
int beam_test_segment_hit(Moby *object, void *target)
{
    char local[64];
    MovingBeamVars *state = object->pvars;
    ((BeamTestSegmentHitLocal *)local)->object = object;
    ((BeamTestSegmentHitLocal *)local)->unk_14 = 0x10000;
    ((BeamTestSegmentHitLocal *)local)->unk_20 = 1;
    ((BeamTestSegmentHitLocal *)local)->unk_1C = (&g_weapon_table_l00[g_beam_weapon_index[0]])->damage;
    vec_copy(local, state->beam_start);
    vec_scale_to_length(local, local, 1.0f);
    ((BeamTestSegmentHitLocal *)local)->oclass = (u16)object->oclass;
    ((BeamTestSegmentHitLocal *)local)->unk_0C = HIT_PUSH_MARK;
    ((BeamTestSegmentHitLocal *)local)->unk_18 = 1;
    ((BeamTestSegmentHitLocal *)local)->unk_19 = 1;
    if (state->owner_is_hero == 1)
        vec_copy(local + 0x30, state->position);
    else
        vec_copy(local + 0x30, object->position);
    if (CollLine(target, local + 48, 0, g_hero.moby, local) != 0) {
        SpawnConfiguredImpactEffects(object, g_collision_hit_l00.point.f);
        if ((void *)g_collision_hit_l00.moby != 0)
            weapon_start_health_drain((void *)g_collision_hit_l00.moby, 23, (int)object->parent);
        return 1;
    }
    return 0;
}
