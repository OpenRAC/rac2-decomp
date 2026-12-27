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
extern void part_spawn_spark_burst_l00_pal(void *, void *, void *, f32, f32, s32, s32, f32, f32, f32);
extern f32 g_big_burst_piece_positions[8] SDATA(D_L12_001B1FD0) __attribute__((sda));
extern f32 g_big_burst_piece_speeds[2] __attribute__((sda));
extern f32 g_spark_emitter_piece_params[2] __attribute__((sda));
extern s32 g_big_burst_piece_effect __attribute__((sda));
extern f32 g_big_burst_spark_offset[] __attribute__((sda));
extern f32 g_big_burst_spark_offset_gp SDATA(D_L12_001B1FF0) __attribute__((sda));

/* Plays a flash and a big burst, then keeps throwing out puffs of sparks for a while before it stops (PAL: 50 Hz timings). */
void big_burst_spark_emitter_update_pal(Moby *self) {
    BigBurstSparkEmitterVars *st = self->pvars;
    f32 vec[4];
    switch (self->state) {
    case 0:
        part_explode_object_into_pieces_pal(self, g_big_burst_piece_positions, g_big_burst_piece_speeds, g_spark_emitter_piece_params, 65535, 0, g_big_burst_piece_effect, 0, 65535, 255, 0);
        *(s16 *)&self->parts_left = 0;
        vec_local_offset_to_world(self, vec, g_big_burst_spark_offset_gp, g_big_burst_spark_offset[1], g_big_burst_spark_offset[2]);
        SpawnExplosion_pal(vec, 0, 25, 20, 20, 20, 45, 0, 1, 1, 1, 0, self->scale*7.0f, 20.0f);
        st->delay = 17;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(st)) {
            vec_local_offset_to_world(self, vec, g_big_burst_spark_offset_gp, g_big_burst_spark_offset[1], g_big_burst_spark_offset[2]);
            SpawnExplosion_pal(vec, 0, 25, 20, 20, 20, 45, 0, 0, 0, 0, 0, self->scale*3.5f, 20.0f);
            st->burst_delay = 100;
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (fast_dec_word_timer((s32 *)&st->burst_delay) || st->burst_delay >= 76) {
            *(VecQuad *)vec = 0;
            vec[1] = -PAL_SPEED(PER_SEC(1));
            vec[2] = 0.060000002f;
            matrix_mul_vec3(vec, vec, self->rot_rows);
            part_spawn_spark_burst_l00_pal(self, &g_big_burst_spark_offset_gp, vec, 0.0f, PAL_SPEED(PER_SEC(2)), math_random_int_range(3, 6), 0, 0.5f, 15.0f, 2.0f);
            part_spawn_spark_burst_l00_pal(self, &g_big_burst_spark_offset_gp, vec, 0.0f, PAL_SPEED(PER_SEC(2)), math_random_int_range(3, 6), 1, 0.5f, 15.0f, 2.0f);
            st->burst_delay = PAL_FRAMES(math_random_int_range(45, 90));
        }
        break;
    }
}
