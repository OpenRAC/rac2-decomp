#include "common.h"
#include "structs/moby.h"
extern void *moby_get_hit(u8 *, s32, s32);
extern f32 moby_update_aim_target_strength(u8 *, s32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void moby_set_state(u8 *, u8, s32);
extern f32 g_bomb_scale __attribute__((sda));
typedef struct { u8 pad[0x20]; f32 angle; u8 pad24[12]; u32 flags; } SpinnerState;
/* Starts the homing bomb on its first update. After that it counts its fuse angle down and switches to state 3 when it runs out. */
void homing_bomb_tick_fuse(Moby *moby)
{
    SpinnerState *vars = moby->pvars;

    if (moby->state == 0) {
        f32 scale;
        vars->flags = 0;
        scale = g_bomb_scale;
        moby->scale = moby->pclass->scale * scale;
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    {
        s32 id = moby_get_hit(moby, 0x10000, 0);
        f32 angle = moby_update_aim_target_strength(moby, id);
        ApproachValue(&vars->angle, 0.0f, angle);
    }
    if (vars->angle <= 0.0f)
        moby_set_state(moby, 3, -1);
    moby->hit_slot = MOBY_NO_HIT;
}

