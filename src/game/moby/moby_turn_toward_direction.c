#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

extern float math_approach_target_with_direction_mode(void *out, float f12, char *in, float f13, float f14, float f15, int a2);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x98];
    /* 0xB4 */ f32 unk_B4;
} MobyTurnTowardDirectionParams;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x34];
    /* 0x40 */ s32 unk_40;
} MobyTurnTowardDirectionScratch;

/* Turns the object toward a direction and returns how much it turned. */
float moby_turn_toward_direction(Moby *moby, MobyTurnTowardDirectionParams *params, char *direction, char *extra)
{
    char scratch[0x50];
    float f;

    vec_copy(scratch, direction);
    f = vec_get_heading_angle(moby, (float *)scratch, extra);
    ((MobyTurnTowardDirectionScratch *)scratch)->unk_40 = 0;
    math_approach_target_with_direction_mode(scratch + 0x40, f, &params->unk_B4, params->unk_14, params->unk_18, PI, 0);
    *(VecQuad *)scratch = 0;
    ((MobyTurnTowardDirectionScratch *)scratch)->unk_08 = params->unk_B4;
    euler_rotation_basis(scratch + 0x10, scratch);
    multiply_matrix3x3(moby->rot_rows, moby->rot_rows, scratch + 0x10);
    return math_fabs(f) - math_fabs(params->unk_B4);
}
