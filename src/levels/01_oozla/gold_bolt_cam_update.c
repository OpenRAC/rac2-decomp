#include "common.h"
#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern float moby_get_anim_value(char *);
extern float FastAddRotations(float, float), fast_subtract_rotations(float, float);
extern float FastCos(float), FastSin(float);
extern void FastVecAdd(void *, void *, void *), vec_clear_128(void *);
extern void lerp_vector(void *, void *, void *, float);
extern void object_copy_vector_to_selected(void *), cam_set_state_rotation(void *);
extern char *g_swamp_patrol_positions __attribute__((sda));

/* Blend the configured cameras, or orbit the player when either endpoint is absent. */
void gold_bolt_cam_update(Moby *object)
{
    GoldBolt4688Vars *state = object->pvars;
    Vec4 position, rotation, first, second;
    float weight, heading, value;
    if (object->seq == 1)
        value = moby_get_anim_value(object);
    else
        value = 170.0f;
    weight = value * 0.0058823530562222003937f;
    if (state->owner_b == -1 || state->owner_c == -1) {
        heading = FastAddRotations(weight * 0.69813179969787597656f - 0.34906589984893798828f, g_hero.motion.rot[2]);
        position.f[0] = FastCos(heading) * 5.0f;
        position.f[1] = FastSin(heading) * 5.0f;
        position.f[2] = 0;
        FastVecAdd(&position, &position, (Vec4 *)g_hero.motion.pos);
        position.f[2] += 1.0f;
        vec_clear_128(&rotation);
        rotation.f[2] = FastAddRotations(heading, 3.141590118408203125f);
        rotation.f[1] = weight * -0.17000000178813934326f;
    } else {
        lerp_vector(&position, g_swamp_patrol_positions + state->owner_b * 0x80 + 0x30, g_swamp_patrol_positions + state->owner_c * 0x80 + 0x30, weight);
        first.q = ((Vec4 *)(g_swamp_patrol_positions + state->owner_b * 0x80 + 0x70))->q;
        second.q = ((Vec4 *)(g_swamp_patrol_positions + state->owner_c * 0x80 + 0x70))->q;
        rotation.f[2] = FastAddRotations(fast_subtract_rotations(second.f[2], first.f[2]) * weight, first.f[2]);
        rotation.f[1] = FastAddRotations(fast_subtract_rotations(second.f[1], first.f[1]) * weight, first.f[1]);
        rotation.f[0] = FastAddRotations(fast_subtract_rotations(second.f[0], first.f[0]) * weight, first.f[0]);
    }
    object_copy_vector_to_selected(&position);
    cam_set_state_rotation(&rotation);
}
