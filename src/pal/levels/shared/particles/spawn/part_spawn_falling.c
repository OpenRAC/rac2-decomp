#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawnFallingVars {
    /* 0x00 */ u8 pad_00[0x35];
    /* 0x35 */ u8 unk_35;
} PartSpawnFallingVars;

extern int math_random_int_range(int a0, int a1);
extern float vec_distance_xy(void *a, void *b);
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern int coll_sweep_from_object(void *owner, void *start, int queryMode, int first, int second, int mode,
                         f32 radius, f32 distance, f32 scale);
extern int math_random_int_below(int a0);
extern float math_random_float_range(float lo, float hi);
extern char *part_spawn_scaling(void *pos, void *vel, unsigned int color, int a3, int size, int life,
                           int fade, int a7);
extern float g_falling_part_hero_range __attribute__((sda));
extern float g_falling_l09_part_drop __attribute__((sda));
extern float g_falling_part_sweep_radius __attribute__((sda));
extern float g_hero_busy_amount_b MACRO_ADDR;
extern float g_hero_busy_amount_a MACRO_ADDR;
extern int g_frame_l09_counter MACRO_ADDR;
typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Quad;

/* For joints 5 to 7: queries near g_hero.motion.pos when close enough, then spawns falling particles
   (two colours by the toggle word, then a third). While neither level weight is above 0.95
   and +0x31 is set, joints 3 and 4 also spawn particles along the +0xC0 vector. */
void part_spawn_falling_pal(Moby *object) {
    PartSpawnFallingVars *data = object->pvars;
    Quad pos, vel, zero;
    int i, j, size, life;

    for (i = 5; i < 8; i++) {
        moby_transform_joint_to_world(object, i, &pos);
        if (vec_distance_xy(&pos, g_hero.motion.pos) < g_falling_part_hero_range) {
            qcopy(&vel, &pos);
            vel.f[2] -= g_falling_l09_part_drop;
            coll_sweep_from_object(object, &vel, 0x10001, 0, 1, 0, g_falling_part_sweep_radius,
                          (float)data->unk_35, 2.0f);
        }
        if ((!(g_hero_busy_amount_b > 0.95f) && !(g_hero_busy_amount_a > 0.95f) && object->in_view)
            || math_random_int_below(2)) {
            zero.q = 0;
            zero.f[2] = -(math_random_float_range(4.5f, 5.5f) * (0.020000001f));
            vel.q = zero.q;
            if (g_frame_l09_counter & 1)
                part_spawn_scaling(&pos, &vel, 0xCF0000FF, 207, ((s32)(math_random_int_range(18, 22)) * 5 + 2) / 6, 180, -10, 1);
            else
                part_spawn_scaling(&pos, &vel, 0x6000FFFF, 128, ((s32)(math_random_int_range(20, 24)) * 5 + 2) / 6, 350, -10, 1);
            life = math_random_int_range(20, 90);
            size = ((s32)(math_random_int_range(10, 15)) * 5 + 2) / 6;
            part_spawn_scaling(&pos, &vel, 0xEFFF7F4F, 0xFF0000, size, life, -life, 1);
        }
    }
    if (!(g_hero_busy_amount_b > 0.95f) && !(g_hero_busy_amount_a > 0.95f) && object->in_view) {
        for (j = 3; j < 5; j++) {
            vec_scale_to_length(&vel, object->rot_rows, -(math_random_float_range(4.5f, 5.5f) * (0.020000001f)));
            moby_transform_joint_to_world(object, j, &pos);
            if (g_frame_l09_counter & 1)
                part_spawn_scaling(&pos, &vel, 0xCF0000FF, 207, ((s32)(math_random_int_range(18, 22)) * 5 + 2) / 6, 50, -10, 1);
            else
                part_spawn_scaling(&pos, &vel, 0x6000FFFF, 128, ((s32)(math_random_int_range(20, 24)) * 5 + 2) / 6, 100, -10, 1);
            life = math_random_int_range(10, 25);
            size = ((s32)(math_random_int_range(10, 15)) * 5 + 2) / 6;
            part_spawn_scaling(&pos, &vel, 0xEFFF7F4F, 0xFF0000, size, life, -life, 1);
        }
    }
}
