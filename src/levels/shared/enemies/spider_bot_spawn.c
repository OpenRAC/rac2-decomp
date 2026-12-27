#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

extern char *g_hud_timer_a_state_l00 __attribute__((sda));
extern int g_spider_bot_effect_slot;

/* Spawns the object of type 0xB58 at position with velocity in its state, quarter size, and registers it as the shared one. */
char *spider_bot_spawn(VecQuad *position, VecQuad *velocity)
{
    Moby *object = CreateMoby(MOBY_CLASS_SPIDER_BOT);
    char *state;

    if (object != 0) {
        state = object->pvars;
        object->draw_dist = 255;
        object->update_dist = 255;
        *(VecQuad *)object->position = *position;
        *(VecQuad *)state = *velocity;
        object->state = 0;
        object->flags |= MOBY_OWN_MATRIX;
        object->scale *= 0.25f;
        object->rot[0] = g_hero.motion.rot[0];
        object->rot[1] = g_hero.motion.rot[1];
        object->rot[2] = g_hero.motion.rot[2];
        euler_rotation_basis(object->rot_rows, object->rot);
        *(int *)(state + 0x1c) = 0x7f000000;
        g_hud_timer_a_state_l00 = object;
        refresh_moby_spatial_bounds(object);
        g_spider_bot_effect_slot = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
    }
    return object;
}
