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


extern void cloud_puff_init_pal(u8 *arg0);


#define NOT_SDA __attribute__((section(".data")))

extern void *r1_D_0012F86C_0037CC20 NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */
/* Sets up the cloud puff: starts it in state 1, always drawn, and gives it a small size. */
void cloud_puff_init_pal(u8 *moby) {
    u8 *vars = ((Moby *)moby)->pvars;
    u8 *hero_info = (u8 *)moby_get_motion_data(moby);

    *(s32 *)(hero_info + 0x148) = 2;
    moby_init_spawned_sub_object_pal(moby, 1);
    *(s32 *)(vars + 0x268) = -1;
    *(f32 *)(vars + 0x180) = 2.0f;
    moby[0x20] = 1;
    moby[0x30] = 0xFF;
    ((Moby *)moby)->draw_dist = 0x1FF;
    ((Moby *)moby)->flags |= 0x100;
    ((Moby *)moby)->scale = 0.16f;
}
