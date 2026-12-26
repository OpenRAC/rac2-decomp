#include "common.h"
#include "units.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
#include "vector_math.h"

#include "pvars/homing_bomb.h"
#include "pvars/siberius_beam.h"
#include "pvars/siberius_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern f32 g_boss_cam_distance __attribute__((sda));

extern f32 g_boss_cam_height __attribute__((sda));

extern u32 g_boss_screen_color __attribute__((sda));

extern f32 g_bomb_scale __attribute__((sda));


/* Advances the object's own state: three step kinds by the 0x20 flag, then the shared
   spin and the two sampled vectors. */
/* The object up to its flag word, its state pointer and its counter. */


/* Seeds the two shared field defaults, then fills the 0x450 record once. */

typedef struct { f32 x, y; u8 pad08[0x2C]; u32 color; } Effect;
typedef struct { u8 pad[0x450]; Effect *effect; } EffectState;
/* Sets up the screen effect of the boss. For one variant it also creates the effect record once and fills it in. */
void boss_setup_screen_effect_pal(Moby *moby)
{
    EffectState *vars = moby->pvars;

    follow_camera_set_distance(0, g_boss_cam_distance, 0.003f);
    follow_camera_set_height(g_boss_cam_height, 0.003f);
    if (moby->behavior != 0) {
        if (vars->effect == 0)
            vars->effect = (Effect *)cam_alloc_override_slot_pal(5);
        {
            f32 x = g_boss_cam_distance;
            f32 y = g_boss_cam_height;
            u32 color;
            vars->effect->x = x;
            color = g_boss_screen_color;
            vars->effect->y = y;
            vars->effect->color = color;
        }
    }
}
