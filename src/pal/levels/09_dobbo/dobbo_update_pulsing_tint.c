#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/wandering.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    s32 a, b;
} ColorPair;

extern s32 g_moby_group_count_l09;
extern Moby *g_moby_pool_start_l09;
extern u16 *g_moby_group_lists_l09[];
extern ColorPair g_dobbo_tint_colors[2];
extern s32 g_level_frame_count_l09;
void dobbo_draw_pulsing_glows(u8 *moby);

/* Steps the object's pulse: the angle at +0x348 advances by 2*pi/30 through the resident angle
   blend, its sine is mapped to 0..1 and kept at +0x34C, and the colour pair g_dobbo_tint_colors is
   blended by it into the object's word at +0x78. When the state's stamp (+0x350) differs from
   g_level_frame_count_l09, every visible class-0xD90 entity of the object's group that is not in state
   0xFE or 0xFD gets its point refreshed (moby_transform_joint_point, selector 0) into its vector at +0x240
   and the same stamp; then dobbo_draw_pulsing_glows is registered as the object's callback. */
void dobbo_update_pulsing_tint_pal(Moby *moby) {
    WanderingVars *state = moby->pvars;
    ColorPair color = g_dobbo_tint_colors[0];
    u16 *id_ptr;
    Moby *entity;
    WanderingVars *entity_vars;
    f32 angle;
    f32 wave;

    angle = FastAddRotations(state->angle, PAL_SPEED(PER_SEC(DEG(720))));
    state->angle = angle;
    wave = FastSin(angle) * 0.5f + 0.5f;
    state->wave = wave;
    moby->glow_color = FastTweenColor(color.a, color.b, wave);
    if (state->last_frame != g_level_frame_count_l09) {
        for (id_ptr = g_moby_group_lists_l09[moby->group];
             moby->group != 0xFF && moby->group <= g_moby_group_count_l09 && id_ptr != 0 &&
             ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_moby_group_lists_l09[moby->group]);
             id_ptr++) {
            entity = &g_moby_pool_start_l09[*id_ptr & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->in_view != 0 && entity->oclass == MOBY_CLASS_DOBBO_WANDERING) {
                if (entity->state != MOBY_FREE) {
                    if (entity->state != MOBY_DELETED) {
                        entity_vars = (WanderingVars *)entity->pvars;
                        moby_transform_joint_point(entity, 0, &entity_vars->pad_23C[4]);
                        entity_vars->last_frame = g_level_frame_count_l09;
                    }
                }
            }
        }
        gfx_add_draw_callback_first(dobbo_draw_pulsing_glows, moby);
    }
}
