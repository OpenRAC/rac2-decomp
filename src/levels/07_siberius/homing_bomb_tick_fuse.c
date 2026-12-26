#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"
#include "pvars/homing_bomb.h"
extern f32 g_bomb_scale __attribute__((sda));
typedef struct { u8 pad[0x20]; f32 angle; u8 pad24[12]; u32 flags; } SpinnerState;
/* Starts the homing bomb on its first update. After that it counts its fuse angle down and switches to state 3 when it runs out. */
void homing_bomb_tick_fuse(Moby *moby)
{
    HomingBombVars *vars = moby->pvars;

    if (moby->state == 0) {
        f32 scale;
        vars->info.aim_height = 0;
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
        ApproachValue(&vars->info.health, 0.0f, angle);
    }
    if (vars->info.health <= 0.0f)
        moby_set_state(moby, 3, -1);
    moby->hit_slot = MOBY_NO_HIT;
}
