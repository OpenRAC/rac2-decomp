#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/chickenbot.h"
extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char *g_moby_group_lists_l02[];
extern int g_moby_group_count_l02 __attribute__((sda));
typedef int L02Word;
extern L02Word g_moby_group_count_l02 __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));
extern void chickenbot_emit_sparks(char *);
extern int g_level_frame_count_l02 __attribute__((sda));
typedef struct L02PairWord {
    int a;
    int b;
} L02PairWord;
extern L02PairWord g_chickenbot_color_pair;
typedef struct L02Kind330 {
    char pad[0x328];
    float f328;
    float f32C;
    int f330;
} L02Kind330;

/* Turns the object's angle and its mirrored scale into its word at +0x78; when the frame
   counter g_level_frame_count_l02 differs from the object's word at +0x330, walks the object's group
   and refreshes every live entity of kind 0xA4E, then registers chickenbot_emit_sparks. */
void chickenbot_update_group_pulse_color_pal(Moby *moby) {
    ChickenbotVars *pulse = moby->pvars;
    L02PairWord colors = g_chickenbot_color_pair;
    float value;
    unsigned short *member;
    Moby *entity;
    L02Kind330 *entity_data;

    value = FastAddRotations(pulse->angle, PAL_SPEED(PER_SEC(DEG(720))));
    pulse->angle = value;
    value = FastSin(value);
    pulse->unk_32C = value * 0.5f + 0.5f;
    moby->glow_color = FastTweenColor(colors.a, colors.b, pulse->unk_32C);
    if (pulse->unk_330 != g_level_frame_count_l02) {
        for (member = (unsigned short *)g_moby_group_lists_l02[moby->group];
             moby->group != 0xFF && moby->group <= g_moby_group_count_l02 && member != 0 &&
             ((member != 0 && (short)member[-1] >= 0) || member == (unsigned short *)g_moby_group_lists_l02[moby->group]);
             member++) {
            entity = &g_moby_pool_start_l02[*member & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->in_view != 0 && entity->oclass == MOBY_CLASS_MEGACORP_CHICKENBOT && entity->state != MOBY_FREE && entity->state != MOBY_DELETED) {
                entity_data = entity->pvars;
                moby_transform_joint_point(entity, 0, (char *)entity_data + 0x220);
                entity_data->f330 = g_level_frame_count_l02;
            }
        }
        gfx_add_draw_callback_first(chickenbot_emit_sparks, moby);
    }
}
