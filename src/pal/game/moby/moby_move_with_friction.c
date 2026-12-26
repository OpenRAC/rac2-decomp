#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyMoveVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ f32 speed;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
} MobyMoveVars;

extern float g_move_friction_step __attribute__((sda));
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void BuildEightDirectionOffsets(void *);
extern void moby_probe_surface_and_move_pal(void *);
extern void vehicle_align_to_ground_surface_pal(void *);

/* Moves an object along its heading with friction: speeds up toward its limit while driven, slows down otherwise, then re-probes the surface and ground under it. */
void moby_move_with_friction_pal(Moby *object)
{
    float vector[4];
    MobyMoveVars *data = object->pvars;
    float speed = data->speed;
    if (speed != 0.0f && data->unk_34) {
        float magnitude;
        float step;
        data->unk_18 += speed * (0.010000001f);
        magnitude = math_fabs(data->unk_18);
        step = g_move_friction_step;
        if (step * (0.020000001f) < magnitude)
            data->unk_18 = step * data->speed * (0.020000001f);
    } else {
        data->unk_18 *= 0.85f;
    }
    object->anim_speed = data->unk_18 * 25.0f;
    if (data->unk_34 == 0)
        object->anim_speed += data->unk_38 * 2.0f;
    vec_scale_to_length(vector, object->rot_rows, data->unk_18);
    FastVecAdd(object->position, object->position, vector);
    BuildEightDirectionOffsets(object);
    moby_probe_surface_and_move_pal(object);
    vehicle_align_to_ground_surface_pal(object);
}
