#include "include_asm.h"
#include "names.h"


typedef int TI128 __attribute__((mode(TI)));
extern float g_moby_offset_x __attribute__((sda));
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Same body as func_L00_003ACC88, with this function's own callees. */
extern float g_moby_point_offset_x __attribute__((sda));
/* Finds a point at a fixed offset from the object, turned by the object's rotation. */
void moby_get_offset_point(char *moby, char *outPos)
{
    float worldOffset[4];
    float localOffset[4];
    TI128 zeroVec = 0;

    *(TI128 *)localOffset = zeroVec;
    localOffset[0] = g_moby_point_offset_x;
    localOffset[3] = 1.0f;
    *(TI128 *)worldOffset = *(TI128 *)localOffset;
    matrix_mul_vec3(worldOffset, worldOffset, moby + 0xC0);
    FastVecAdd(outPos, worldOffset, moby + 0x10);
}
