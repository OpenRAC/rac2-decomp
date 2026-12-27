#include "common.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"

extern int g_current_game_mode_l00 __attribute__((sda));

/* Slides an object back and forth along one axis and shrinks it near both ends (PAL: 50 Hz speed). */
void sweeping_scale_update_pal(Moby *moby)
{
    float pos;
    float distance;
    float near_dist;
    float fade_in;
    float scale;
    MobyClass *model;

    if (moby->state == 0) {
        moby->draw_dist = 0xAF0;
        moby->update_dist = 0xFF;
        moby->state = 1;
        gfx_set_clamped_view_distance(3000.0f);
    }
    if (moby->state != 1)
        return;
    if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
        return;

    pos = moby->position[1];
    pos = pos - PAL_SPEED(PER_SEC(100));
    moby->position[1] = pos;
    distance = math_fabs(pos);

    near_dist = 3000.0f - distance;
    fade_in = 750.0f - near_dist;
    scale = 1.0f - fade_in * (1.0f / 750.0f);
    if (scale > 3.0f)
        scale = 3.0f;
    if (scale < 0.0f)
        scale = 0.0f;

    model = moby->pclass;
    moby->scale = model->scale * scale;
    if (moby->position[1] <= -3000.0f)
        moby->position[1] = 3000.0f;
}
