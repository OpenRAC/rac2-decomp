#include "include_asm.h"

#include "common.h"
#include "pvars/spark_burst4874.h"
#include "structs/moby.h"
extern f32 g_spark_burst_follow_pos __attribute__((sda));
extern f32 g_spark_burst_piece_param_c __attribute__((sda));
extern f32 g_spark_burst_piece_param_b __attribute__((sda));
extern f32 g_spark_burst_piece_param_a __attribute__((sda));
extern f32 g_spark_burst_second_value __attribute__((nosda));
extern f32 g_spark_burst_first_value __attribute__((nosda));
extern void *moby_get_hit(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void DeleteMoby(u8 *);
extern void *part_spawn_object_following_effect(float, float, void *, u8 *, s32, s32, s32, s32, s32, s32);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_compute_local_point(u8 *, f32 *, f32, f32, f32);
extern char *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                        float, float);

/* Waits for a trigger, then plays a burst of sparks and removes itself (PAL: 50 Hz timings). */
void spark_l13_burst_update_pal(Moby *moby) {
    SparkBurst4874Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        part_spawn_object_following_effect(210000.0f, 0.75f, &g_spark_burst_follow_pos, moby, 0x50204040, -1, 1, -1, 0, -1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->unbreakable == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        f32 blast_pos[4];
        part_explode_object_into_pieces_pal(moby, &g_spark_burst_piece_param_c, &g_spark_burst_piece_param_b, &g_spark_burst_piece_param_a,
                    0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        {
            f32 first = g_spark_burst_first_value;
            f32 x = g_spark_burst_follow_pos;
            f32 second = g_spark_burst_second_value;
            moby_compute_local_point(moby, blast_pos, x, second, first);
        }
        SpawnExplosion_pal(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 0.3f, 20.0f);
        DeleteMoby(moby);
        break;
    }
    }
}
