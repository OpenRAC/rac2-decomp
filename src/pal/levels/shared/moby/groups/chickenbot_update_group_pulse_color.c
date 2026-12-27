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
void chickenbot_update_group_pulse_color_pal(Moby *owner) {
    ChickenbotVars *vars = owner->pvars;
    L02PairWord color_pair = g_chickenbot_color_pair;
    float phase;
    unsigned short *cursor;
    Moby *entity;
    L02Kind330 *ent_vars;

    phase = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(720))));
    vars->angle = phase;
    phase = FastSin(phase);
    vars->glow_pulse = phase * 0.5f + 0.5f;
    owner->glow_color = FastTweenColor(color_pair.a, color_pair.b, vars->glow_pulse);
    if (vars->pulse_frame != g_level_frame_count_l02) {
        for (cursor = (unsigned short *)g_moby_group_lists_l02[owner->group];
             owner->group != MOBY_NO_GROUP && owner->group <= g_moby_group_count_l02 && cursor != 0 &&
             ((cursor != 0 && (short)cursor[-1] >= 0) || cursor == (unsigned short *)g_moby_group_lists_l02[owner->group]);
             cursor++) {
            entity = &g_moby_pool_start_l02[*cursor & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->in_view != 0 && entity->oclass == MOBY_CLASS_MEGACORP_CHICKENBOT && entity->state != MOBY_FREE && entity->state != MOBY_DELETED) {
                ent_vars = entity->pvars;
                moby_transform_joint_point(entity, 0, (char *)ent_vars + 0x220);
                ent_vars->f330 = g_level_frame_count_l02;
            }
        }
        gfx_add_draw_callback_first(chickenbot_emit_sparks, owner);
    }
}
