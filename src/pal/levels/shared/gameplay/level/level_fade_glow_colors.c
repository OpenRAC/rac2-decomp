#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/hero.h"
typedef struct {
    unsigned char pad[120];
    int field120;
} LevelFadeGlowNode;
extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_glow_fade_mode __attribute__((sda));
/* Fades the colors of the level glow objects back and forth over time (PAL: 50 Hz step sizes). */
void level_fade_glow_colors_pal(void)
{
    Moby *node;
    node = g_hero.items[4].moby;
    if (node != 0) {
        if (g_glow_fade_mode == 2)
            g_hero.item_glow_angles[0] = FastAddRotations(g_hero.item_glow_angles[0], 0.024434613f);
        else
            g_hero.item_glow_angles[0] = FastAddRotations(g_hero.item_glow_angles[0], 0.04188791f);
        node->glow_color = FastTweenColor(0xd2d2d2, 0x285050,
                                 FastSin(g_hero.item_glow_angles[0]) * 0.5f + 0.5f);
    }
    node = g_hero.items[4].moby2;
    if (node != 0) {
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE) {
            float angle;
            int target_color;
            angle = FastAddRotations(g_hero.item_glow_angles[1], PAL_SPEED(PER_SEC(DEG(170))));
            g_hero.item_glow_angles[1] = angle;
            target_color = 0x1ee628;
            if (angle > 0.0f && angle < DEG(110)) {
                target_color = 0x1e1ed2;
            }
            node->glow_color = FastTweenColor(node->glow_color, target_color, 0.07f);
        } else {
            g_hero.item_glow_angles[1] = FastAddRotations(g_hero.item_glow_angles[1], PAL_SPEED(PER_SEC(DEG(90))));
            node->glow_color = FastTweenColor(0x1e1ed2, 0x1e1e50,
                                     FastSin((&g_hero)->item_glow_angles[1]) * 0.5f + 0.5f);
        }
    }
    if (g_hero.items[4].moby3 != 0) {
        if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE)
            math_store_angle_update_result((int)g_hero.items[4].moby3, &g_hero.item_glow_angles[2], 0xdcdcdc, 0x323232,
                    PAL_SPEED(PER_SEC(DEG(90))));
        else
            math_store_angle_update_result((int)g_hero.items[4].moby3, &g_hero.item_glow_angles[2], 0xdcdcdc, 0x323232,
                    0.048869226f);
    }
}
