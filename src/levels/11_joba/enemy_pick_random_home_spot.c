#include "common.h"
#include "structs/moby.h"


#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaEnemyPickVars {
    /* 0x00 */ u8 pad_00[0x250];
    /* 0x250 */ f32 unk_250[4];
    /* 0x260 */ u8 pad_260[0x26];
    /* 0x286 */ s16 unk_286;
} JobaEnemyPickVars;

typedef int TI128 __attribute__((mode(TI)));

extern float fast_arc_tan(float f12, float f13);
extern float math_random_float_range(float f12, float f13);
extern float FastCos(float f12);
extern float FastSin(float f12);

/* Same body as func_L11_0044C688, with this function's own callees. */
/* Picks a random resting spot near a point, a short way from the object, and stores it as the object's home spot. */
void enemy_pick_random_home_spot(Moby *moby, TI128 *target)
{
    JobaEnemyPickVars *vars = moby->pvars;
    float f12, f13;
    if (vars->unk_286 != 0) {
        float sum, scale;
        f12 = moby->position[0] - *(float *)target;
        f13 = moby->position[1] - *(float *)((char *)target + 4);
        sum = fast_arc_tan(f12, f13) + math_random_float_range(-0.78539825f, 0.78539825f);
        scale = 15.0f;
        qcopy(vars->unk_250, target);
        vars->unk_250[0] += FastCos(sum) * scale;
        vars->unk_250[1] += FastSin(sum) * scale;
        vars->unk_250[2] = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float sum, k;
        f12 = moby->position[0] - *(float *)target;
        f13 = moby->position[1] - *(float *)((char *)target + 4);
        sum = fast_arc_tan(f12, f13);
        sum += math_random_float_range(-0.78539825f, 0.78539825f);
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy(vars->unk_250, target);
        vars->unk_250[0] = vars->unk_250[0] + k * FastCos(sum);
        k *= FastSin(sum);
        vars->unk_250[1] += k;
    }
}
