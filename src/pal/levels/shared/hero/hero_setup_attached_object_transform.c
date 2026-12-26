#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern struct {
    u8 pad0[0x150];
    float x, y, z;
} D_L00_001B8C80_A508;
extern float FastAddRotations(float a, float b);
extern int moby_is_class_71(void *obj);
extern void vec_clear_128(void *m);
extern void cam_offset_point_by_side_direction(void *dst, void *src, float f);
extern void vec_build_spherical_offset(void *m, float a, float b, float c);
extern void euler_rotation_basis(void *dst, void *v);
extern void multiply_matrix3x3(void *dst, void *a, void *b);
extern void copy_matrix_rotation(void *dst, void *src);
extern void mat_get_euler_angles(void *src, void *dst);
extern void level_init_pending_slot(void *obj, void *area);
extern void level_append_record_to_table(void *area, int a, int b, float f);
extern void anim_start_blended_pal(void *obj, int a, int b, int c);

/* Once per hero state, set up the object at resident +0x1220 (the special case uses a stored angle
   and the level vector at +0x150 of the block func_L00_002BA410 queries, otherwise the unit scale
   and the parent transform) and pass the composed transform to the object at +0xF0.
   Does nothing once the byte at +0x123A is set. */
void hero_setup_attached_object_transform_pal(void)
{
    float scratch[4];
    u8 transform[48], level_transform[48], composed[64];
    Moby *object;
    char *record, *matrix;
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
        g_hero.aim_pitch = FastAddRotations(-D_L00_001B8C80_A508.y, 0.12217305600643158f);
    }

    object = g_hero.items[0].moby;
    if (!moby_is_class_71(object))
        return;
    g_hero.items[0].thrown = 1;
    if (special)
        hero_play_sound(17, 0);

    object->state = 10;
    record = object->pvars;
    if (g_hero.wall_probe_distance < 1.2f && g_hero.wall_normal_pitch > 0.6632251739501953f
        && !g_hero.wall_is_crate)
        *(short *)(record + 0x76) = 1;

    matrix = record + 0x40;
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

    *(int *)(record + 0x64) = 0;
    *(float *)(record + 0x60) = 0.46000004f;
    if (g_hero.motion.platform_speed < 0.40000004f) {
        level_init_pending_slot(object, ((u8 *)((char *)&g_hero + 0x1A30)));
        level_append_record_to_table(((u8 *)((char *)&g_hero + 0x1A30)), 48, 3, 0.0f);
        level_append_record_to_table(((u8 *)((char *)&g_hero + 0x1A30)), 23, 5, 0.0f);
    }
    anim_start_blended_pal(object, 6, 0, 4);
}






