#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/hrugis_beam.h"
#include "pvars/hrugis_cloud_boss.h"
#include "pvars/mission_target.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "pvars/hanging_object.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/mission_state.h"


#define NOT_SDA __attribute__((section(".data")))

extern void *r1_D_0012F86C_0037CC20 NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */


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

/* Sets up the pulsing light: starts it in state 1, always drawn, and scaled from its class. */
void pulsing_light_init_pal(u8 *moby) {
    u8 *vars = ((Moby *)moby)->pvars;
    u8 *hero_info = (u8 *)moby_get_motion_data(moby);

    *(s32 *)(hero_info + 0x148) = 1;
    moby_init_spawned_sub_object_pal(moby, 1);
    *(s32 *)(hero_info + 0x14C) = 0;
    *(f32 *)(vars + 0x180) = 1.0f;
    moby[0x30] = 0xFF;
    moby[0x20] = 1;
    ((Moby *)moby)->draw_dist = 0x1FF;
    ((Moby *)moby)->flags |= 0x100;
    ((Moby *)moby)->scale = ((Moby *)moby)->pclass->scale * 4.1f;
}
