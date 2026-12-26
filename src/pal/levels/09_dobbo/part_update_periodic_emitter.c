#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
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

/* UpdateDobboPaidOfferNpc reads g_item_owned_flags[k] and stores g_dobbo_setting_flags[2] as elements of sda arrays:
 * (mem (const (plus sym k))) is a two-word move, so these stay out of delay slots. */
typedef struct { char pad[0x5c]; int state; int flags; } DobboPlayerFlags;
extern DobboPlayerFlags g_request_flag_table;
extern int g_player_bolts SDATA(D_001A79F8);
extern int g_current_map_index SDATA(D_001A79F0);
extern char *g_dobbo_point_table SDATA(D_L09_001B294C);
/* Periodic emitter: counts down a random timer, then throws a puff of sparks and re-arms the timer (PAL: 50 Hz timings). */
void part_update_periodic_emitter_pal(Moby *moby) {
    PartPeriodicEmitterVars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        vars->delay = (((int)(math_random_int_range(0, 0xF0)) * 5 + 2) / 6);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars)) {
            if (moby->in_view) {
                Vec4 a;
                Vec4 b;
                a.q = 0;
                b.q = 0;
                a.f[1] = -0.040000003f;
                a.f[2] = 0.020000001f;
                b.f[2] = 2.0f;
                part_l00_spawn_spark_burst_pal(moby, b.f, a.f, math_random_int_range(3, 7), 0, 0.0f, 0.040000003f, 0.7f, 15.0f, 1.0f);
            }
            vars->delay = (((int)(math_random_int_range(0x78, 0xF0)) * 5 + 2) / 6);
        }
        break;
    }
}
