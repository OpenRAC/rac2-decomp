#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/endako_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 unk_1C;
} EndakoBossEaseViewAngleS0;

extern u8 *cam_alloc_override_slot_pal(s32 a0);
extern f32 math_approach_target_with_direction_mode(void *a0, void *a1, f32 a3, f32 a4, f32 a5, f32 a6, void *a2);
extern f32 g_endako_boss_cam_dist __attribute__((sda));
extern f32 g_endako_boss_cam_height __attribute__((sda));
extern CameraSystem g_camera_l03 __attribute__((nosda));

/* Eases the camera view angle toward the angle between the boss and the hero, then sets the
   camera override's tilt from it. */
void endako_boss_ease_view_angle_pal(Moby *moby) {
    EndakoBossVars *vars;
    CamOverride *camera_override;
    u8 *s0;
    f32 angle;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
    f32 hero_to_boss_angle;
    f32 angle_offset;

    vars = moby->pvars;
    if (moby->behavior < 2)
        return;
    if (vars->camera_override == 0)
        vars->camera_override = cam_alloc_override_slot_pal(5);
    camera_override = vars->camera_override;
    { f32 x = g_endako_boss_cam_dist; f32 y = g_endako_boss_cam_height;
    camera_override->dist = x;
    vars->camera_override->height = y; }

    f12 = moby->position[0] - g_hero.motion.pos[0];
    f13 = moby->position[1] - g_hero.motion.pos[1];
    s0 = g_camera_l03.current->state_buf;
    hero_to_boss_angle = fast_arc_tan(f12, f13);
    /* The base moves on between the two reads: combine cannot then fold the
     * second read's address, so retail's addiu and based load remain. */
    { f32 *rot = (f32 *)(s0 + 0x160);
    f12 = rot[0];
    s0 += 0x1C0;
    f13 = rot[1]; }
    angle = fast_arc_tan(f12, f13);

    f13 = PI;
    angle = FastAddRotations(angle, f13);
    angle = fast_subtract_rotations(hero_to_boss_angle, angle);

    f13 = PAL_ACCEL(DEG(0.2f));
    f14 = f13;
    f15 = PAL_SPEED(PER_SEC(DEG(720)));
    angle_offset = angle;
    f12 = 0.0f;
    math_approach_target_with_direction_mode(&angle_offset, &vars->lean, f12, f13, f14, f15, 0);

    ((EndakoBossEaseViewAngleS0 *)s0)->unk_1C = 1.0f;
    ((EndakoBossEaseViewAngleS0 *)s0)->unk_14 = -vars->lean;
}
