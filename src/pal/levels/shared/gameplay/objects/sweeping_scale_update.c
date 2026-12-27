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
    float posY;
    float absPosY;
    float distFromEnd;
    float nearEnd;
    float sizeFactor;
    MobyClass *modelInfo;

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

    posY = moby->position[1];
    posY = posY - PAL_SPEED(PER_SEC(100));
    moby->position[1] = posY;
    absPosY = math_fabs(posY);

    distFromEnd = 3000.0f - absPosY;
    nearEnd = 750.0f - distFromEnd;
    sizeFactor = 1.0f - nearEnd * (1.0f / 750.0f);
    if (sizeFactor > 3.0f)
        sizeFactor = 3.0f;
    if (sizeFactor < 0.0f)
        sizeFactor = 0.0f;

    modelInfo = moby->pclass;
    moby->scale = modelInfo->scale * sizeFactor;
    if (moby->position[1] <= -3000.0f)
        moby->position[1] = 3000.0f;
}
