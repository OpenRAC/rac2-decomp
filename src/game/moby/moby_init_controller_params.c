#include "include_asm.h"
#include "names.h"

/* func_002B41A8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt). The default vectors
   are read-only constants (D_001AA090 serves two locals): their reads must not conflict with the
   store to obj+0x34, which retail schedules after the argument spills. The pointers are set
   before they are tested, and in another order: both orders reach the register allocator. */

extern void FastVecAdd(void *, void *, void *);

typedef int Quadword __attribute__((mode(TI)));
typedef struct { float x, y, z; } Vec3;
extern const Vec3 g_controller_param_vec_a, g_controller_param_vec_b, g_controller_param_vec_c, g_controller_param_vec_d, g_controller_param_vec_e, g_controller_param_vec_f;
extern float math_random_angle(void);
extern void matrix_mul_vec3(void *, void *, void *);

/* Fills in a moby's movement controller block: position, rotation and seven three-component
   settings, using built-in defaults for any setting not given. The per-axis rates are converted
   from degrees per second to radians per frame. */
void moby_init_controller_params(char *moby, char *controller, char *local_offset, char *rotation, float *values_9c, float *degrees_per_second, float *values_48, float *values_54,
                   float *values_6c, float *values_60, float *values_78)
{
    Vec3 default_48, default_54, default_6c, default_78, default_60, default_9c, default_90;
    float *src_48, *src_54, *src_6c, *src_78, *src_60, *src_9c, *src_90;
    float *dst_78, *dst_48, *dst_60, *dst_54, *dst_6c, *dst_84, *dst_9c, *dst_90;
    int i;
    default_48 = g_controller_param_vec_a;
    default_54 = g_controller_param_vec_b;
    default_6c = g_controller_param_vec_c;
    default_78 = g_controller_param_vec_d;
    default_60 = g_controller_param_vec_e;
    default_9c = g_controller_param_vec_d;
    *(unsigned short *)(moby + 0x34) |= 0x100;
    default_90 = g_controller_param_vec_f;
    if (local_offset != 0) {
        matrix_mul_vec3(controller, local_offset, moby + 0xC0);
        FastVecAdd(controller, controller, moby + 0x10);
        *(Quadword *)(controller + 0x10) = *(Quadword *)local_offset;
    } else {
        *(Quadword *)controller = *(Quadword *)(moby + 0x10);
    }
    if (rotation != 0) {
        *(Quadword *)(controller + 0x20) = *(Quadword *)rotation;
    } else {
        *(Quadword *)(controller + 0x20) = *(Quadword *)(moby + 0xF0);
    }
    src_9c = (float *)&default_9c;
    src_90 = (float *)&default_90;
    src_78 = (float *)&default_78;
    src_60 = (float *)&default_60;
    src_54 = (float *)&default_54;
    src_48 = (float *)&default_48;
    src_6c = (float *)&default_6c;
    if (degrees_per_second) src_90 = degrees_per_second;
    if (values_9c) src_9c = values_9c;
    if (values_6c) src_6c = values_6c;
    if (values_54) src_54 = values_54;
    if (values_60) src_60 = values_60;
    if (values_48) src_48 = values_48;
    if (values_78) src_78 = values_78;
    dst_90 = (float *)(controller + 0x90);
    dst_9c = (float *)(controller + 0x9C);
    dst_84 = (float *)(controller + 0x84);
    dst_6c = (float *)(controller + 0x6C);
    dst_54 = (float *)(controller + 0x54);
    dst_60 = (float *)(controller + 0x60);
    dst_48 = (float *)(controller + 0x48);
    dst_78 = (float *)(controller + 0x78);
    for (i = 0; i < 3; i++) {
        *dst_78++ = *src_78++;
        *dst_48++ = *src_48++;
        *dst_60++ = *src_60++;
        *dst_54++ = *src_54++;
        *dst_6c++ = *src_6c++;
        *dst_84++ = math_random_angle();
        *dst_9c++ = *src_9c++;
        *dst_90++ = *src_90++ * 0.00029088825f;
    }
}
