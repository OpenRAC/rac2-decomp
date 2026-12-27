#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern struct {
    u8 pad0[0x150];
    float x, y, z;
} D_L00_001B8C80_A508;
extern void anim_start_blended_pal(void *obj, int a, int b, int c);

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0xE];
    /* 0x76 */ s16 unk_76;
} HeroSetupAttachedObjectTransformVars;

/* Once per hero state, set up the object at resident +0x1220 (the special case uses a stored angle
   and the level vector at +0x150 of the block hero_probe_ground_slope_ahead queries, otherwise the unit scale
   and the parent transform) and pass the composed transform to the object at +0xF0.
   Does nothing once the byte at +0x123A is set. */
void hero_setup_attached_object_transform_pal(void)
{
    float scratch[4];
    u8 transform[48], level_transform[48], composed[64];
    Moby *object;
    HeroSetupAttachedObjectTransformVars *record;
    char *matrix;
    int special;

    if (g_hero.items[0].thrown)
        return;

    special = 0;
    if (g_hero.item_mode)
        special = 1;
    if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        special = 0;
        if (g_hero.state_timer > 17)
            special = 1;
    }

    if (special && !hero_probe_ground_slope_ahead()) {
        g_hero.aim_yaw = D_L00_001B8C80_A508.z;
        g_hero.aim_pitch = FastAddRotations(-D_L00_001B8C80_A508.y, DEG(7));
    }

    object = g_hero.items[0].moby;
    if (!moby_is_wrench(object))
        return;
    g_hero.items[0].thrown = 1;
    if (special)
        hero_play_sound(17, 0);

    object->state = 10;
    record = object->pvars;
    if (g_hero.wall_probe_distance < 1.2f && g_hero.wall_normal_pitch > DEG(38)
        && !g_hero.wall_is_crate)
        record->unk_76 = 1;

    matrix = (u8 *)record + 0x40;
    vec_clear_128(matrix);
    if (!special)
        cam_offset_point_by_side_direction(matrix, matrix, 1.0f);
    else
        vec_build_spherical_offset(matrix, 1.0f, g_hero.aim_yaw, g_hero.aim_pitch);

    vec_clear_128(scratch);
    euler_rotation_basis(transform, scratch);
    if (special) {
        scratch[0] = D_L00_001B8C80_A508.x;
        scratch[1] = D_L00_001B8C80_A508.y;
        scratch[2] = D_L00_001B8C80_A508.z;
        euler_rotation_basis(level_transform, scratch);
        multiply_matrix3x3(transform, level_transform, transform);
    } else {
        multiply_matrix3x3(transform, g_hero.moby->rot_rows, transform);
    }
    copy_matrix_rotation(composed, transform);
    mat_get_euler_angles(composed, object->rot);

    record->unk_64 = 0;
    record->unk_60 = 0.46000004f;
    if (g_hero.motion.platform_speed < PAL_SPEED(PER_SEC(20))) {
        moby_trail_start(object, ((u8 *)(&g_hero.wrench_trail)));
        moby_trail_add_copy(((u8 *)(&g_hero.wrench_trail)), 48, 3, 0.0f);
        moby_trail_add_copy(((u8 *)(&g_hero.wrench_trail)), 23, 5, 0.0f);
    }
    anim_start_blended_pal(object, 6, 0, 4);
}
