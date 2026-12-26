#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "pvars/sandfly.h"
#include "structs/moby.h"

#include "structs/hero.h"
extern u8 g_hero_position_vec[];
typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
} Quad;
typedef struct {
    u8  pad00[0x24];
    f32 unk_24;
} Sub24;
extern void value_set_and_smooth_pal(Moby *, void *, s32, s32, f32);
extern s32 moby_apply_damage_to_object_pal(Moby *, void *, s32);
extern f32 g_ground_height_result;
extern void vehicle_compute_height_limits(Moby *);
extern void sandfly_release_sounds(Moby *);
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_request_l08_queue[];
extern s32 g_cutscene_l08_active_flag[] __attribute__((sda));
extern s32 g_glider_flag_table[] __attribute__((sda));
extern u8 *g_collision_box_table[] __attribute__((sda));

/* the driver is primed, the entry follows its mount and then its own update runs */
/* Checks the sandfly for hits: when it is hurt a timer starts or it begins to die, and its sounds are stopped (PAL version). */
void sandfly_check_hit_pal(Moby *moby)
{
    SandflyVars *vars = moby->pvars;
    Sub24 *sub;
    f32 half_size;
    s32 hit_result;

    value_set_and_smooth_pal(moby, (u8 *)vars + 0x1E0, 2, 1, 2.5f);
    vehicle_compute_height_limits(moby);
    sub = moby->pclass;
    half_size = sub->unk_24 * 0.5f;
    moby->scale = half_size;
    hit_result = moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (hit_result != 0) {
        if (vars->info.health <= 0.0f) {
            vars->reaction.flags |= 2;
            vars->reaction.spin[1] = 1.0053098f;
        } else {
            vars->stuck_frames = 275;
        }
        snd_stop_queued(moby);
        sandfly_release_sounds(moby);
    }
}
