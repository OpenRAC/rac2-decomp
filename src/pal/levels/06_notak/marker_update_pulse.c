#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/notak_wandering_creature.h"
extern u8 *g_moby_group_lists_l06[];
extern unsigned char *g_moby_pool_start_l06[3] __attribute__((sda));
extern int g_moby_group_count_l06;
extern int g_level_frame_count_l06;
typedef struct {
    char pad0[0x220];
    float vec[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int stamp;
} L06Cfg;
typedef struct {
    int a;
    int b;
} L06ColorPair;
extern void marker_draw_group(Moby *);
extern L06ColorPair g_marker_color_pairs[];

/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   colour pair and, when its stamp is not the current one, refreshes every live class-0xDB0
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   marker_draw_group for the owner. */
void marker_update_pulse_pal(Moby *self)
{
    NotakWanderingCreatureVars *vars = self->pvars;
    L06ColorPair colors = g_marker_color_pairs[0];
    unsigned short *id_cursor;
    Moby *entity;
    L06Cfg *entity_vars;
    float angle;
    float blend;

    angle = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(720))));
    vars->angle = angle;
    blend = FastSin(angle) * 0.5f + 0.5f;
    vars->blend = blend;
    self->glow_color = FastTweenColor(colors.a, colors.b, blend);
    if (vars->stamp != g_level_frame_count_l06) {
        for (id_cursor = (unsigned short *)g_moby_group_lists_l06[self->group];
             self->group != 0xFF && self->group <= g_moby_group_count_l06 && id_cursor != 0 &&
             ((id_cursor != 0 && (short)id_cursor[-1] >= 0) || id_cursor == (unsigned short *)g_moby_group_lists_l06[self->group]);
             id_cursor++) {
            entity = (Moby *)(g_moby_pool_start_l06[0] + ((*id_cursor & 0x7FFF) << 8));
            if (entity == 0)
                break;
            if (entity->in_view != 0) {
                if (entity->oclass == MOBY_CLASS_WANDERING_CREATURE) {
                    /* two tests, as retail has them: `!= 0xFE && != 0xFD` is folded into one */
                    if (entity->state != MOBY_FREE) {
                        if (entity->state != MOBY_DELETED) {
                            entity_vars = entity->pvars;
                            moby_transform_joint_point(entity, 0, &entity_vars->vec);
                            entity_vars->stamp = g_level_frame_count_l06;
                        }
                    }
                }
            }
        }
        gfx_add_draw_callback_first(marker_draw_group, self);
    }
}
