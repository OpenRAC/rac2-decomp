#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/big_burst_spark_emitter.h"
#include "structs/vector.h"
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, u8, void *);
extern void *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void part_l00_spawn_spark_burst_pal(void *, void *, void *, f32, f32, s32, s32, f32, f32, f32);
extern f32 g_big_burst_piece_positions[8] SDATA(D_L12_001B1FD0) __attribute__((sda));
extern f32 g_big_burst_piece_speeds[2] __attribute__((sda));
extern f32 g_spark_emitter_piece_params[2] __attribute__((sda));
extern s32 g_big_burst_piece_effect __attribute__((sda));
extern f32 g_big_burst_spark_offset[] __attribute__((sda));
extern f32 g_big_burst_spark_offset_gp SDATA(D_L12_001B1FF0) __attribute__((sda));

/* Plays a flash and a big burst, then keeps throwing out puffs of sparks for a while before it stops (PAL: 50 Hz timings). */
void big_burst_spark_emitter_update_pal(Moby *self) {
    BigBurstSparkEmitterVars *vars = self->pvars;
    f32 spark_pos[4];
    switch (self->state) {
    case 0:
        part_explode_object_into_pieces_pal(self, g_big_burst_piece_positions, g_big_burst_piece_speeds, g_spark_emitter_piece_params, 65535, 0, g_big_burst_piece_effect, 0, 65535, 255, 0);
        *(s16 *)((char *)self + 0x7c) = 0;
        vec_local_offset_to_world(self, spark_pos, g_big_burst_spark_offset_gp, g_big_burst_spark_offset[1], g_big_burst_spark_offset[2]);
        SpawnExplosion_pal(spark_pos, 0, 25, 20, 20, 20, 45, 0, 1, 1, 1, 0, self->scale*7.0f, 20.0f);
        vars->delay = 17;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars)) {
            vec_local_offset_to_world(self, spark_pos, g_big_burst_spark_offset_gp, g_big_burst_spark_offset[1], g_big_burst_spark_offset[2]);
            SpawnExplosion_pal(spark_pos, 0, 25, 20, 20, 20, 45, 0, 0, 0, 0, 0, self->scale*3.5f, 20.0f);
            vars->burst_delay = 100;
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer((s32 *)&vars->burst_delay) || vars->burst_delay >= 76) {
            *(VecQuad *)spark_pos = 0;
            spark_pos[1] = -PAL_SPEED(PER_SEC(1));
            spark_pos[2] = 0.060000002f;
            matrix_mul_vec3(spark_pos, spark_pos, self->rot_rows);
            part_l00_spawn_spark_burst_pal(self, &g_big_burst_spark_offset_gp, spark_pos, 0.0f, PAL_SPEED(PER_SEC(2)), math_random_int_range(3, 6), 0, 0.5f, 15.0f, 2.0f);
            part_l00_spawn_spark_burst_pal(self, &g_big_burst_spark_offset_gp, spark_pos, 0.0f, PAL_SPEED(PER_SEC(2)), math_random_int_range(3, 6), 1, 0.5f, 15.0f, 2.0f);
            vars->burst_delay = PAL_FRAMES(math_random_int_range(45, 90));
        }
        break;
    }
}
