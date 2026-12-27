#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"

extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
extern float g_object_anim_sparks_table[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} ObjectMoveAlongAnimSparksParticleData;

/* Moves the object along its animation toward a target point and turns it to face that point. On two key frames it also sprays a burst of sparks. */
void object_move_along_anim_sparks(Moby *moby, float *targetPos)
{
    float step[4], pos[4], vel[4], random[4], spawn[4];
    float frame, frameStart, brightness;
    int frameIndex, i, sparkKind;
    unsigned short lifetime;
    ObjectMoveAlongAnimSparksParticleData *particleData;
    Particle *particle;

    if ((unsigned char)(s8)moby->seq != (unsigned char)(s8)moby->next_seq) {
        moby_turn_toward_target_l01(moby, targetPos);
        return;
    }
    frame = moby_get_anim_value(moby);
    frameIndex = FloatToInt(frame);
    {
        int nextIndex = frameIndex + 1;
        frameStart = IntToFloat(frameIndex);
        frame -= frameStart;
        FastVecScale(step, moby->rot_rows,
                      g_object_anim_sparks_table[frameIndex] + (g_object_anim_sparks_table[nextIndex] - g_object_anim_sparks_table[frameIndex]) * frame);
    }
    FastVecAdd(moby->position, step, moby->position);
    moby_step_at_own_position_factor(moby, fast_arc_tan(targetPos[0] - moby->position[0], targetPos[1] - moby->position[1]));
    moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (frameIndex != 5 && frameIndex != 15) {
        return;
    }
    if (frameIndex == 5) {
        moby_transform_joint_to_world(moby, 3, pos);
    } else {
        moby_transform_joint_to_world(moby, 2, pos);
    }
    FastVecScale(vel, moby->rot_rows, 0.5f);
    FastVecAdd(pos, pos, vel);
    pos[2] -= 0.2f;
    lifetime = 60;
    for (i = 9; i >= 0; i--) {
        vec_random_direction(random, PER_SEC(0.3f), PER_SEC(3));
        sparkKind = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
        brightness = math_random_float_range(0.3f, 1.0f) * 210000.0f;
        spawn[0] = pos[0] + math_random_signed_float_range(0.0f, 0.3f);
        spawn[1] = pos[1] + math_random_signed_float_range(0.0f, 0.3f);
        spawn[2] = pos[2] + math_random_signed_float_range(0.0f, 0.3f);
        particle = SpawnSpinningSparkParticle(spawn, 0.0f, 1.0f, 1.01f, sparkKind, random, brightness, 0x406080, 0);
        if (particle) {
            particle->timer = lifetime;
            particleData = particle->data;
            particle->blend = 0x44;
            particle->draw_range = FloatToInt(4.0f) + 0x40;
            particleData->unk_1C = IntToFloat(5);
            particleData->unk_04 = 3;
            ((u8 *)particleData)[0xa] = 0x20;
            ((u8 *)particleData)[0xb] = (*(char *)(&particle->timer));
        }
    }
}
