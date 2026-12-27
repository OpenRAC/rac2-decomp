#include "common.h"
#include "structs/explosion.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"

extern float g_slot_effect_scale_table[] __attribute__((sda));
extern int g_slot_effect_alpha_table[] __attribute__((sda));
extern int g_slot_effect_in_use[] __attribute__((sda));
extern float g_active_slot_effect_count __attribute__((sda));
extern char g_camera_eye_l23[];
extern void DrawExpandingBillboardEffect(void *);

/* Per-frame update of an effect object. It picks its strength from the distance to the
   camera and removes itself when it is done. */
void slot_effect_update(Moby *object)
{
    ExplosionVars *state = object->pvars;

    if (!object->state) {
        g_slot_effect_scale_table[state->owner_or_slot] = 0.01f;
        g_slot_effect_alpha_table[state->owner_or_slot] = 0xFF;
        object->state = 1;
        if (fast_vec_dist(object->position, g_camera_eye_l23) > 200.0f)
            state->size = 4.0f;
        else if (fast_vec_dist(object->position, g_camera_eye_l23) > 100.0f)
            state->size = 2.0f;
        else if (fast_vec_dist(object->position, g_camera_eye_l23) > 25.0f)
            state->size = 1.0f;
        else if (fast_vec_dist(object->position, g_camera_eye_l23) > 0.0f)
            state->size = 0.5f;
    }
    if (!FastDecTimer(state)) {
        FastDecTimer(&state->flash_frames);
        gfx_add_draw_callback_second(DrawExpandingBillboardEffect, object);
    } else {
        g_slot_effect_in_use[state->owner_or_slot] = 0;
        g_active_slot_effect_count -= 1.0f;
        DeleteMoby(object);
    }
}
