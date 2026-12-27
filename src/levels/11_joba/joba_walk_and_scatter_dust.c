#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* A unit of its own for -frac2-keep-block-order (config/cflags.txt): retail keeps the
   frame-15 joint call behind the frame-5 one, reached by a jump. */

extern float g_walk_dust_scale_curve[];
extern Particle *SpawnSpinningSparkParticle(float *, float, float, float, int, float *, float, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} JobaWalkAndScatterDustData;

/* Steps along the vector at +0xC0, weighted by the walk table at the animation frame, and
   turns toward the target; on frames 5 and 15 it scatters ten dust particles at a joint
   (3, then 2). A state change hands over to the shared handler instead. */
void joba_walk_and_scatter_dust(Moby *obj, float *target)
{
    float offset[4], origin[4], half[4], velocity[4], pos[4];
    float frame, frameStart, scale;
    int index, i, type, next;
    short lifetime;
    JobaWalkAndScatterDustData *data;
    Particle *particle;

    if (obj->seq != obj->next_seq) {
        moby_turn_toward_target_l01(obj, target);
        return;
    }
    frame = moby_get_anim_value(obj);
    index = FloatToInt(frame);
    next = index + 1;
    frameStart = IntToFloat(index);
    FastVecScale(offset, obj->rot_rows, g_walk_dust_scale_curve[index] + (g_walk_dust_scale_curve[next] - g_walk_dust_scale_curve[index]) * (frame - frameStart));
    FastVecAdd(obj->position, offset, obj->position);
    moby_step_at_own_position_factor(obj, fast_arc_tan(target[0] - obj->position[0], target[1] - obj->position[1]));
    if (index == 5 || index == 15) {
        if (index == 5) {
            moby_transform_joint_to_world(obj, 3, origin);
        } else {
            moby_transform_joint_to_world(obj, 2, origin);
        }
        FastVecScale(half, obj->rot_rows, 0.5f);
        FastVecAdd(origin, origin, half);
        origin[2] -= 0.2f;
        lifetime = 60;
        for (i = 9; i >= 0; i--) {
            vec_random_direction(velocity, PER_SEC(0.3f), PER_SEC(3));
            type = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
            scale = math_random_float_range(0.3f, 1.0f) * 210000.0f;
            pos[0] = origin[0] + math_random_signed_float_range(0, 0.3f);
            pos[1] = origin[1] + math_random_signed_float_range(0, 0.3f);
            pos[2] = origin[2] + math_random_signed_float_range(0, 0.3f);
            particle = SpawnSpinningSparkParticle(pos, 0, 1.0f, 1.01f, type, velocity, scale, 0x406080, 0);
            if (particle != 0) {
                particle->timer = lifetime;
                particle->blend = 0x44;
                data = particle->data;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                data->unk_1C = IntToFloat(5);
                data->unk_04 = 3;
                ((u8 *)data)[0xA] = 0x20;
                ((u8 *)data)[0xB] = (*(char *)(&particle->timer));
            }
        }
    }
}
