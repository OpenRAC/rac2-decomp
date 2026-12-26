#include "common.h"
#include "structs/moby.h"
#include "pvars/hanging_object.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "pvars/mission_target.h"
#include "globals/mission_state.h"


extern void moby_init_spawned_sub_object_pal(u8 *arg0, s32 a1);
extern void hrugis_init_flying_piece_pal(Moby *arg0);

extern MissionState g_mission_state;


#define NOT_SDA __attribute__((section(".data")))

extern void *r1_D_0012F86C_0037CC20 NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */

extern u8 *g_spot_record_table __attribute__((sda));

/* Sets up a small flying piece: puts it at a random spot around the chosen marker. */
void hrugis_init_flying_piece_pal(Moby *moby) {
    MissionTargetVars *vars = moby->pvars;
    u8 *spot;
    f32 distance, angle_a, angle_b;

    moby->state = 1;
    moby->flags |= 0x100;
    *(s32 *)((u8 *)moby_get_motion_data(moby) + 0x148) = 10;
    moby_init_spawned_sub_object_pal(moby, 1);
    spot = g_spot_record_table + g_mission_state.idx * 128;
    vars->effect_id = -1;
    vars->info.health = 10.0f;
    vars->sound = 0;
    moby->scale = 0.04f;
    distance = math_random_float_range(0.0f, *(f32 *)spot);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby->position, distance, angle_a, angle_b);
    FastVecAdd(moby->position, spot + 0x30, moby->position);
}


extern void pulsing_light_init_pal(u8 *arg0);
extern void pulsing_light_draw_group_glows(u8 *arg0);
extern void moby_noop_callback(void);

/* State 0 waits for state_get_stored_pointer_value, then sets the object up (with an optional
   callback pair); state 1 sets flag 0x1000 only in level 10 while
   level_get_pending_value is 2, advances the phase at +0x268 by pi/30 and pulses the
   colour at +0x78 with it.  g_current_map_index is the current level number. */
extern void pulsing_light_init_pal(u8 *arg0);
extern void moby_noop_callback(void);
extern void pulsing_light_draw_group_glows(u8 *arg0);
