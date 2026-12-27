#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "pvars/aranos_prison_guard.h"

extern unsigned short *g_moby_group_lists_l14[];
extern int g_moby_group_count_l14;
extern unsigned char *g_moby_pool_start_l14[3] __attribute__((sda));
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
extern int g_level_frame_count_l14;

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   first colour pair and, when its stamp is not the current one, refreshes every live class-0x112B
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   group_marker_draw for the owner. */
void group_marker_update_pulse_pal(Moby *self)
{
    AranosPrisonGuardVars *vars = self->pvars;
    L14ColorPair colors = g_group_marker_colors[0];
    unsigned short *id_entry;
    Moby *member;
    L14Cfg *member_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(720))));
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    self->glow_color = FastTweenColor(colors.a, colors.b, blend);
    if (vars->stamp != g_level_frame_count_l14) {
        for (id_entry = g_moby_group_lists_l14[self->group];
             self->group != 0xFF && self->group <= g_moby_group_count_l14 && id_entry != 0 &&
             ((id_entry != 0 && (short)id_entry[-1] >= 0) || id_entry == g_moby_group_lists_l14[self->group]);
             id_entry++) {
            member = (Moby *)(g_moby_pool_start_l14[0] + ((*id_entry & 0x7FFF) << 8));
            if (member == 0)
                break;
            if (member->in_view != 0) {
                if (member->oclass == MOBY_CLASS_GUARD_2) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (member->state != MOBY_FREE) {
                        if (member->state != MOBY_DELETED) {
                            member_vars = member->pvars;
                            moby_transform_joint_point(member, 0, &member_vars->vec);
                            member_vars->stamp = g_level_frame_count_l14;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first(group_marker_draw, self);
    }
}
