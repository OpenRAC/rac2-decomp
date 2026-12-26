#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
/* breakable_l01_debris_update_2_pal, the PAL copy of breakable_l01_debris_update_2: the same C, where part_explode_object_into_pieces
   becomes part_explode_object_into_pieces_pal; 0.016666668f becomes 0.020000001f; 0.083333336f becomes
   0.10000001f; cam_moby_create becomes cam_moby_create_pal; 0.015000001f becomes
   0.018000001f; part_l01_spawn_spark_burst becomes part_l01_spawn_spark_burst_pal; 0.0066666673f becomes
   0.008f; part_spawn_masked_debris becomes part_spawn_masked_debris_pal; part_spawn_scaled_bolts becomes
   part_spawn_scaled_bolts_pal; 0x78 becomes 0x64. */
#include "pvars/breakable_debris3890.h"
#include "structs/vector.h"
#include "structs/moby.h"

extern s32 g_oozla_intro_timer SDATA(D_L01_001AEC38);
extern s32 D_L01_001AEC38_1 __asm__("D_L01_001AEC38");
extern s32 g_breakable_count SDATA(D_L01_001B3468);
extern s32 D_L01_001B3468_1 __asm__("D_L01_001B3468");
extern float g_breakable_alpha_check_a __attribute__((sda));
extern float g_breakable_alpha_check_b __attribute__((sda));
extern s32 g_breakable_active_limit NOT_SDA;
extern float g_breakable_piece_params_a[] SDATA(D_L01_001B1600);
extern float g_breakable_piece_params_b[] SDATA(D_L01_001B15F8);
extern float g_breakable_piece_params_c[] SDATA(D_L01_001B15F0);
extern float g_breakable_effect_offset_x __attribute__((sda));
extern float g_breakable_effect_offset_y NOT_SDA;
extern float g_breakable_effect_offset_z NOT_SDA;
extern char g_zero_l01_vector[] NOT_SDA;

extern void *cam_moby_create_pal(char *, s32, s32, s32, char *, char *, void *, s32, float, float);
extern void part_spawn_masked_debris_pal(char *, s32, char *, s32, float, float, float, float);
extern void part_spawn_scaled_bolts_pal(char *, s32, float);
extern void part_explode_object_into_pieces_pal(char *, void *, void *, void *, s32, s32, s32, s32, s32, u8, void *);
extern void part_l01_spawn_spark_burst_pal(float, float, float, void *, void *, s32, u32, s32);

/* Breakable object that throws debris: on a hit it bursts into pieces, a camera effect and sparks, then hides and deletes itself after a short count (PAL copy). */
void breakable_l01_debris_update_2_pal(Moby *moby)
{
    Vec4 velocity, jitter, position;
    BreakableDebris3890Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        g_oozla_intro_timer = D_L01_001AEC38_1 + 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->unbreakable == 0) {
            g_oozla_intro_timer = D_L01_001AEC38_1 - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        if (moby->in_view != 0 && g_breakable_alpha_check_a < 0.9f && g_breakable_alpha_check_b < 0.9f
            && g_breakable_count < g_breakable_active_limit) {
            part_explode_object_into_pieces_pal(moby, g_breakable_piece_params_a, g_breakable_piece_params_b, g_breakable_piece_params_c,
                65535, 0, 0, 6, 65535, 255, 0);
            jitter.q = 0;
            jitter.f[0] = math_random_float_range(-1.0f, 1.0f) * PAL_SPEED(PER_SEC(1));
            jitter.f[1] = math_random_float_range(-1.0f, 1.0f) * PAL_SPEED(PER_SEC(1));
            jitter.f[2] = PAL_SPEED(PER_SEC(5));
            velocity.q = (VecQuad)jitter.q;
            cam_moby_create_pal(moby, 2, moby->oclass, 0, moby->position, moby->rot,
                &velocity, 255, math_random_float_range(180.0f, 360.0f), 15.0f);
            jitter.q = 0;
            jitter.f[1] = -PAL_SPEED(PER_SEC(0.9f));
            vec_local_offset_to_world(moby, &position, g_breakable_effect_offset_x, g_breakable_effect_offset_y, g_breakable_effect_offset_z);
            matrix_mul_vec3(&jitter, &jitter, moby->rot_rows);
            part_l01_spawn_spark_burst_pal(0.008f, 1.0f, 1.03f, &position, &jitter, 10, 0x80808080, 0);
            moby_set_state(moby, 3, -1);
        } else {
            part_spawn_masked_debris_pal(moby, 17, g_zero_l01_vector, 255, 1.0f, 3.0f, 2.0f, 5.0f);
            part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
            PlayMobySound(0, 0, moby);
        }
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            Moby *retiring = (Moby *)moby;
            unsigned int flags = retiring->flags;
            int count;
            retiring->in_view = 0;
            retiring->collision = 0;
            count = D_L01_001B3468_1;
            retiring->flags = flags | 1;
            vars->timer = 0x64;
            D_L01_001B3468_1 = count + 1;
        }
        if (fast_dec_word_timer(&vars->timer) != 0) {
            g_breakable_count = g_breakable_count - 1;
            DeleteMoby(moby);
        }
        break;
    }
}
