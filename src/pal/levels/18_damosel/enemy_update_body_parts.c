#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

extern void gfx_update_color_fade_pal(u8 *arg0, u8 *arg1);
extern void value_set_and_smooth_pal(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, float arg4);
extern Vec4 g_camera_eye_alt4;
extern u16 *g_moby_group_lists_l18[];
extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern s32 g_moby_group_count_l18[] __attribute__((sda));
extern u16 *g_moby_group_lists_l18[];
extern Moby *g_moby_pool_start_l18[] __attribute__((sda));
extern s32 g_moby_group_count_l18[] __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x766];
    /* 0x766 */ u16 unk_766;
    /* 0x768 */ u16 unk_768;
    /* 0x76A */ u16 unk_76A;
} EnemyUpdateBodyPartsVars;

/* Updates the enemy's body each frame: runs its animation helpers, clears its hit flags, and switches it to a new state when the hero's spot is close. (PAL version) */
void enemy_update_body_parts_pal(u8 *moby) {
    Moby *thisMoby = moby;
    EnemyUpdateBodyPartsVars *vars = thisMoby->pvars;
    gfx_update_color_fade_pal(moby, (u8 *)vars + 0x50);
    joint_turn_update(thisMoby, (u8 *)vars + 0x680, 1, 0.0432f,
                  PAL_ACCEL(0.3f));
    joint_turn_update(thisMoby, (u8 *)vars + 0x600, 0, 0.0432f,
                  PAL_ACCEL(0.3f));
    value_set_and_smooth_pal(thisMoby, (u8 *)vars + 0x770, 2, 1, 2.5f);
    if (thisMoby->state_time <= 0xFFFE) {
        thisMoby->state_time = thisMoby->state_time + 1;
    }
    vars->unk_766 = 0;
    vars->unk_768 = 0;
    vars->unk_76A = 0;
    if (thisMoby->in_view != 0) {
        if (fast_vec_dist(thisMoby->position, &g_camera_eye_alt4) < 24.0f) {
            moby_update_ground_check(thisMoby);
            thisMoby->shadow_range = 0x16;
        }
    }
}
