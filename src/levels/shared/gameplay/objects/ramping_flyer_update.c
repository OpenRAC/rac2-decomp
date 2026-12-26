#include "common.h"
#include "pvars/ramping_flyer.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* the two ends of the speed ramp, the three words of the direction vector and the
 * two scales the turn uses, all through $gp. */
extern f32 g_flyer_ramp_start __attribute__((sda));

extern f32 g_flyer_ramp_end __attribute__((sda));

extern f32 g_flyer_l22_speed __attribute__((sda));

extern f32 g_flyer_offset_x __attribute__((sda));

extern f32 g_flyer_offset_y __attribute__((sda));

extern f32 g_flyer_offset_z __attribute__((sda));

extern f32 g_flyer_scale __attribute__((sda));

extern u8 g_camera_l22_position[];

extern void matrix_mul_vec3(f32 *, f32 *, u8 *);

extern void FastVecAdd(u8 *, u8 *, u8 *);

extern f32 fast_arc_tan(f32, f32);

extern f32 vec_distance_xy(u8 *, u8 *);

extern f32 FastAddRotations(f32, f32);

extern void DeleteMoby(void *);

/* Runs the object's speed ramp, then either tears it down (no controller slot, or a
 * slot of kind 0xFE/0xFD) or points it along the level's direction vector and stores
 * the turn it must make plus the angle it turns at. */
void ramping_flyer_update(u8 *moby) {
    Moby *obj = moby;
    RampingFlyerVars *ctl = obj->pvars;
    u8 *sub = obj->pclass;
    Moby *target;
    u8 *dst;
    u8 *buf;
    f32 v[8];
    f32 t;
    f32 x, y, z, angle, scale, speed;

    obj->scale = *(f32 *)(sub + 0x24)
        * (g_flyer_ramp_start + (g_flyer_ramp_end - g_flyer_ramp_start) * ctl->unk_18);
    target = (u8 *)ctl->target;
    if (target == 0 || target->state == 0xFE || target->state == 0xFD) {
        DeleteMoby(obj);
        return;
    }
    dst = obj->position;
    speed = g_flyer_l22_speed;
    x = g_flyer_offset_x;
    y = g_flyer_offset_y;
    z = g_flyer_offset_z;
    ctl->speed = speed;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    matrix_mul_vec3(v, v, g_camera_l22_position + 0x230);
    buf = (u8 *)(v + 4);
    FastVecAdd(buf, (u8 *)v, g_camera_l22_position);
    qcopy(dst, buf);
    obj->rot[2] = fast_arc_tan(ctl->unk_00 - obj->position[0],
                                         ctl->unk_04 - obj->position[1]);
    t = vec_distance_xy(dst, ctl);
    angle = -fast_arc_tan(t, ctl->unk_08 - obj->position[2]);
    scale = g_flyer_scale;
    obj->rot[1] = angle;
    obj->rot[0] = FastAddRotations(obj->rot[0], scale * 0.00029088825f);
}
