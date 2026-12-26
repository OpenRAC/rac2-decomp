#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/scene_played_bits.h"
/* part_update_periodic_emitter_pal, the PAL copy of part_update_periodic_emitter: the same C, where rename moby_set_state becomes math_random_int_range; rename-macro part_l00_spawn_spark_burst becomes part_l00_spawn_spark_burst_pal; scale math_random_int_range(0, 0xF0); scale math_random_int_range(0x78, 0xF0); rename math_random_int_range becomes math_random_int_range; rename moby_set_state becomes moby_set_state; rename fast_dec_word_timer becomes fast_dec_word_timer; rename part_l00_spawn_spark_burst_pal becomes part_l00_spawn_spark_burst_pal. */
#include "pvars/part_periodic_emitter.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void dobbo_apply_setting_by_index(char *a0, s32 a1, char *a2, s32 a3);

extern void dobbo_apply_setting_linked(char *a0, char *a1, s32 a2, s32 a3, s32 a4);

extern void dobbo_set_linked_state(s32 a0, u8 a1);

extern void part_l00_spawn_spark_burst_pal(char *a0, float *a1, float *a2, int a3, int a4, float f12, float f13, float f14, float f15, float f16);

/* Level 09 helpers. */
/* dobbo_update_large_release_record reads small data through $gp, so it is defined in
   dobbo_start_fast_move_anim.c. */

/* part_spawn_bone_sparks: 152 bytes, one register off - the loop's trip test compares
   into $v0 where retail compares into $v1.  Deposited in
   nonmatching/levels/func_L09_00403700.c. */

void dobbo_set_linked_state(s32 a0, u8 a1);

/* dobbo_check_hero_trigger: 112 bytes against retail's 108, one saved register too many.
   Deposited in nonmatching/levels/func_L09_00406BF8.c. */

/* Sets an entity's colour key, or hands an off-kind entity to the shared body. */
void dobbo_apply_setting_linked(char *a0, char *a1, s32 a2, s32 a3, s32 a4);

/* Hands the record's colour key to every entry the index names, negating the
   three offsets when the caller asks for it. */
void dobbo_apply_setting_by_index(char *a0, s32 a1, char *a2, s32 a3);

extern ScenePlayedBits g_scene_played_bits;
extern int g_player_bolts SDATA(g_player_bolts);
extern int g_current_map_index SDATA(g_current_map_index);
extern char *g_dobbo_point_table SDATA(g_dobbo_point_table);
/* Periodic emitter: counts down a random timer, then throws a puff of sparks and re-arms the timer (PAL: 50 Hz timings). */
void part_update_periodic_emitter_pal(Moby *moby) {
    PartPeriodicEmitterVars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        vars->delay = PAL_FRAMES(math_random_int_range(0, 0xF0));
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars)) {
            if (moby->in_view) {
                Vec4 a;
                Vec4 b;
                a.q = 0;
                b.q = 0;
                a.f[1] = -PAL_SPEED(PER_SEC(2));
                a.f[2] = PAL_SPEED(PER_SEC(1));
                b.f[2] = 2.0f;
                part_l00_spawn_spark_burst_pal(moby, b.f, a.f, math_random_int_range(3, 7), 0, 0.0f, PAL_SPEED(PER_SEC(2)), 0.7f, 15.0f, 1.0f);
            }
            vars->delay = PAL_FRAMES(math_random_int_range(0x78, 0xF0));
        }
        break;
    }
}
