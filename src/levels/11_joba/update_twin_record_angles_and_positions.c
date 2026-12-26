#include "common.h"
#include "structs/moby.h"

extern void vec_clear_128(void *a0);

extern void vec_scale_to_length(f32 *dst, f32 *a, f32 len);

extern f32 FastCos(f32 a0);

extern f32 FastSin(f32 a0);

extern f32 FastAddRotations(f32 a0, f32 a1);

extern f32 g_joba_beam_center_length __attribute__((sda));

typedef int TI128 __attribute__((mode(TI)));

/* Swings the points of each of the two beam arms around toward their target angles, around the object. */
void UpdateTwinRecordAnglesAndPositions(u8 *moby_arg) {
    Moby *moby = moby_arg;
    u8 *vars = moby->pvars;
    f32 center[4];
    u8 *arm;
    u8 *joint;
    s32 i, next_index;

    for (i = 0; i < 2; i = next_index) {
        s32 j;

        arm = vars + 0xA0 + i * 0xA0;
        vec_clear_128((TI128 *)center);
        {
            u8 *flagRecord = vars + i * 2;
            if (*(s16 *)(flagRecord + 0x278) != 1) {
                vec_scale_to_length(center, moby->rot_rows[2], g_joba_beam_center_length);
            }
        }
        next_index = i + 1;
        i = (s32)arm;
        joint = (u8 *)i;
        for (j = 1; j >= 0; j--) {
            *(f32 *)(joint + 0x40) = FastAddRotations(*(f32 *)(joint + 0x40), *(f32 *)(joint + 0x60));
            *(f32 *)(joint + 0x44) = FastAddRotations(*(f32 *)(joint + 0x44), *(f32 *)(joint + 0x64));
            *(f32 *)(joint + 0x48) = FastAddRotations(*(f32 *)(joint + 0x48), *(f32 *)(joint + 0x68));
            *(f32 *)(joint + 0x20) = center[0] + FastCos(*(f32 *)(joint + 0x40)) * *(f32 *)(joint + 0x80);
            *(f32 *)(joint + 0x24) = center[1] + FastSin(*(f32 *)(joint + 0x44)) * *(f32 *)(joint + 0x84);
            *(f32 *)(joint + 0x28) = center[2] - FastSin(*(f32 *)(joint + 0x48)) * *(f32 *)(joint + 0x88);
            joint += 0x10;
        }
    }
}
