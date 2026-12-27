#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

extern unsigned short *g_moby_group_lists_l12[];
extern int g_moby_group_count_l12 __attribute__((sda));
extern u8 *g_moby_pool_start_l12[3] __attribute__((sda));
extern int g_level_frame_count_l12[3] __attribute__((sda));
extern int D_L12_001B29C8_s __asm__("D_L12_001B29C8") __attribute__((sda));
typedef struct L12PairWord {
    int a;
    int b;
} L12PairWord;
extern L12PairWord g_pulsing_group_color_pair __attribute__((nosda));
typedef struct L12Kind348 {
    char pad[0x348];
    float f348;
    float f34C;
    int f350;
} L12Kind348;

/* Turns the object's angle and its mirrored scale into its word at +0x78; when the frame
   counter g_level_frame_count_l12 differs from the object's word at +0x350, walks the object's group
   and refreshes every live entity of kind 0x11EB, then registers group_draw_entity_glows. */
void pulsing_group_update_pal(Moby *moby) {
    L12Kind348 *vars = moby->pvars;
    L12PairWord colorPair = g_pulsing_group_color_pair;
    float wave;
    unsigned short *groupEntry;
    Moby *entity;
    L12Kind348 *entityVars;

    wave = FastAddRotations(vars->f348, PAL_SPEED(PER_SEC(DEG(720))));
    vars->f348 = wave;
    wave = FastSin(wave);
    vars->f34C = wave * 0.5f + 0.5f;
    moby->glow_color = FastTweenColor(colorPair.a, colorPair.b, vars->f34C);
    if (vars->f350 != D_L12_001B29C8_s) {
        for (groupEntry = g_moby_group_lists_l12[moby->group];
             moby->group != 0xFF && moby->group <= g_moby_group_count_l12 && groupEntry != 0 &&
             ((groupEntry != 0 && (short)groupEntry[-1] >= 0) || groupEntry == g_moby_group_lists_l12[moby->group]);
             groupEntry++) {
            entity = (Moby *)(g_moby_pool_start_l12[0] + ((*groupEntry & 0x7FFF) << 8));
            if (entity == 0)
                break;
            if (entity->in_view != 0 && entity->oclass == MOBY_CLASS_HOPPING_ENEMY && entity->state != MOBY_FREE && entity->state != MOBY_DELETED) {
                entityVars = entity->pvars;
                moby_transform_joint_point(entity, 0, (char *)entityVars + 0x240);
                entityVars->f350 = g_level_frame_count_l12[0];
            }
        }
        gfx_add_draw_callback_first(group_draw_entity_glows, moby);
    }
}
