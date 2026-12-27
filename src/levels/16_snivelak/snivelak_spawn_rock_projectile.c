#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/camera_position_data.h"

extern Cuboid *g_cuboids_l16;
extern Vec4 g_camera_eye_l16;
extern float g_snivelak_rock_spawn_radius __attribute__((sda));
extern float g_snivelak_rock_spawn_height __attribute__((sda));
extern float g_snivelak_rock_flight_time __attribute__((sda));
extern void debris_piece_update_l16(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x28];
    /* 0x30 */ s32 unk_30;
} SnivelakSpawnRockProjectileVars;

/* Creates an aimed projectile or a random trajectory across the arena. */
u8 *snivelak_spawn_rock_projectile(Moby *moby, int aimed)
{
    float position[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    SnivelakVars *state = moby->pvars;
    Moby *object = CreateMoby(MOBY_CLASS_LAMP_CONTROLLER);
    SnivelakSpawnRockProjectileVars *motion;
    float angle;
    if (object) {
        moby_init_child_from_parent(object, moby);
        moby_set_state(object, 0, -1);
        motion = object->pvars;
        if (aimed) {
            vec_copy(object->position, g_camera_eye_l16.f);
            object->position[2] += 20.0f;
            angle = FastAddRotations(fast_arc_tan(state->target->position[0] - object->position[0], state->target->position[1] - object->position[1]), PI / 2);
            position[0] = FastCos(angle) * g_snivelak_rock_spawn_radius;
            position[1] = FastSin(angle) * g_snivelak_rock_spawn_radius;
            position[2] = 0.0f;
            FastVecAdd(position, position, moby->position);
            position[2] = state->initial_height + g_snivelak_rock_spawn_height;
            vec_copy((u8 *)motion + 0x10, position);
            FastVecSub(target, position, object->position);
            FastVecScale(motion, target, 1.0f / g_snivelak_rock_flight_time);
            motion->unk_30 = FloatToInt(g_snivelak_rock_flight_time * 1.2f);
        } else {
            SnivelakVars *scatterState = moby->pvars;
            vec_store_helper(position);
            position[0] = math_random_float_range(-1.0f, 1.0f);
            position[2] = math_random_float_range(-1.0f, 1.0f);
            vec_store_helper(target);
            target[0] = math_random_float_range(-1.0f, 1.0f);
            target[2] = math_random_float_range(-1.0f, 1.0f);
            position[1] = math_random_int_below(2) ? 1.0f : -1.0f;
            target[1] = -position[1];
            transform_vector(position, position, &g_cuboids_l16[scatterState->beam_index]);
            position[3] = 3.0f;
            if (fast_bsphere_check(position, 255.0f) != -1) { DeleteMoby(object); return 0; }
            transform_vector(target, target, &g_cuboids_l16[scatterState->beam_index]);
            vec_copy(object->position, position);
            vec_copy((u8 *)motion + 0x10, target);
            FastVecSub(motion, target, position);
            FastVecScale(motion, motion, PER_SEC_SQ(6));
            motion->unk_30 = 600;
        }
        object->rot[2] = fast_arc_tan(*(float *)motion, motion->unk_04);
        *(void (**)(u8 *))&object->update = debris_piece_update_l16;
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
