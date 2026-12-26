#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "pvars/aranos_prison_guard.h"

extern unsigned short *g_group_entity_lists[];
extern int g_group_link_limit;
extern unsigned char *D_L14_001B259C_base[3] __asm__("D_L14_001B259C") __attribute__((sda));
typedef struct {
    char pad0[0x220];
    float vec[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int stamp;
} L14Cfg;
typedef struct {
    int a;
    int b;
} L14ColorPair;
extern void group_marker_draw(Moby *);
extern L14ColorPair g_group_marker_colors[];
extern int g_frame_tick_counter;

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   first colour pair and, when its stamp is not the current one, refreshes every live class-0x112B
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   group_marker_draw for the owner. */
void group_marker_update_pulse_pal(Moby *moby)
{
    AranosPrisonGuardVars *vars = moby->pvars;
    L14ColorPair colors = g_group_marker_colors[0];
    unsigned short *list;
    Moby *member;
    L14Cfg *member_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(720))));
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    moby->glow_color = FastTweenColor(colors.a, colors.b, blend);
    if (vars->stamp != g_frame_tick_counter) {
        for (list = g_group_entity_lists[moby->group];
             moby->group != 0xFF && moby->group <= g_group_link_limit && list != 0 &&
             ((list != 0 && (short)list[-1] >= 0) || list == g_group_entity_lists[moby->group]);
             list++) {
            member = (Moby *)(D_L14_001B259C_base[0] + ((*list & 0x7FFF) << 8));
            if (member == 0)
                break;
            if (member->in_view != 0) {
                if (member->oclass == 0x112B) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (member->state != MOBY_FREE) {
                        if (member->state != MOBY_DELETED) {
                            member_vars = member->pvars;
                            moby_transform_joint_point(member, 0, &member_vars->vec);
                            member_vars->stamp = g_frame_tick_counter;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first((void *)group_marker_draw, moby);
    }
}
