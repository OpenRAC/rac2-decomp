#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "pal_frames.h"

extern int moby_step_at_own_position_factor_pal(void *, float);
extern char *SpawnSpinningSparkParticle_pal(void *, int, float, float, void *, float, int, int, float);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern float g_object_anim_sparks_table[];

/* Moves the object along its animation-driven speed curve toward dest, and throws sparks at two points of the animation (PAL). */
void object_move_along_anim_sparks_pal(Moby *moby, float *targetPos)
{
    float step[4], pos[4], vel[4], random_dir[4], spawn[4];
    float frame, frameStart, brightness;
    int frameIndex, i, sparkKind;
    unsigned short lifetime;
    char *particleData;
    Particle *particle;

    if ((unsigned char)(s8)moby->seq != (unsigned char)(s8)moby->next_seq) {
        moby_turn_toward_target_l01_pal(moby, targetPos);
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
    moby_step_at_own_position_factor_pal(moby, fast_arc_tan(targetPos[0] - moby->position[0], targetPos[1] - moby->position[1]));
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
    lifetime = PAL_FRAMES(60);
    for (i = 9; i >= 0; i--) {
        vec_random_direction(random_dir, PAL_SPEED(PER_SEC(0.3f)), 0.060000002f);
        sparkKind = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
        brightness = math_random_float_range(0.3f, 1.0f) * 210000.0f;
        spawn[0] = pos[0] + math_random_signed_float_range(0.0f, 0.3f);
        spawn[1] = pos[1] + math_random_signed_float_range(0.0f, 0.3f);
        spawn[2] = pos[2] + math_random_signed_float_range(0.0f, 0.3f);
        particle = SpawnSpinningSparkParticle_pal(spawn, sparkKind, 0.0f, 1.0f, random_dir, 1.01f, 0x406080, 0, brightness);
        if (particle) {
            particle->timer = lifetime;
            particleData = particle->data;
            particle->blend = 0x44;
            particle->draw_range = FloatToInt(4.0f) + 0x40;
            *(float *)(particleData + 0x1c) = IntToFloat(4);
            *(int *)(particleData + 4) = 3;
            particleData[0xa] = 0x20;
            particleData[0xb] = (particle->timer);
        }
    }
}
