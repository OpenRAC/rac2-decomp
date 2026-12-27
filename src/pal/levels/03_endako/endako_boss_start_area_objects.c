#include "common.h"
#include "enums/item_id.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"

extern Moby *g_moby_pool_start_l03 __attribute__((sda));
extern u8 *g_moby_group_lists_l03[];
extern u8 g_has_sheepinator[0x40] __attribute__((sda));
extern s32 g_moby_group_count_l03[] __attribute__((sda));

/* Raises the two flags, sets the entity up from the state's words 0x58 and 0x5C, runs the two
 * boot steps with 13 (hero_equip_item returns a value that the caller drops; declaring it that way
 * is what fixes the register choice of the table address), then hands every entity of the
 * state's group (word 0x80) to DeleteMoby and ends with MemcardSave(0, -1). */
void endako_boss_start_area_objects_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u16 *p;
    Moby *e;

    part_start_record_effect_by_index(*(s32 *)&state->aim.position[2], *(s32 *)&state->aim.position[3]);
    g_has_sheepinator[0x04] = 1;
    g_has_sheepinator[0x3C] = 1;
    give_item(ITEM_SWINGSHOT);
    hero_equip_item(ITEM_SWINGSHOT);
    for (p = (u16 *)g_moby_group_lists_l03[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l03[0] &&
         p != 0 && ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)g_moby_group_lists_l03[state->group]);
         p++) {
        e = &g_moby_pool_start_l03[*p & 0x7FFF];
        if (e == 0)
            break;
        DeleteMoby(e);
    }
    MemcardSave(0, -1);
}


extern void gfx_update_color_fade_pal(void *entity, void *target);
extern void endako_boss_move_along_path(u8 *entity);
extern void endako_boss_update_attachment(u8 *entity);
extern void endako_boss_ease_view_angle(u8 *entity);
extern void endako_boss_blend_parts(u8 *entity);
extern void endako_wake_objects_low_counters(u8 *entity);
extern void endako_boss_draw_target_markers(u8 *entity);
extern void gfx_draw_beam_quad_packets(u8 *entity);

/* ticks the entity's sub-states, feeds the 0x95 counter to the engine and
 * re-arms its 200-second timer */
void endako_boss_update_parts_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u32 timer;

    gfx_update_color_fade_pal(entity, &state->fade);
    endako_boss_move_along_path(entity);
    endako_boss_ease_view_angle(entity);
    endako_boss_blend_parts(entity);
    endako_wake_objects_low_counters(entity);
    endako_boss_update_attachment(entity);
    if (entity->behavior >= 2)
        hud_start_overlay(5, 0, state->info.health / IntToFloat(state->info.max_health));
    if (state->shot_count != 0)
        gfx_add_draw_callback_first(endako_boss_draw_target_markers, entity);
    if (entity->in_view != 0)
        gfx_add_draw_callback_first(gfx_draw_beam_quad_packets, entity);
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = (u16)(timer + 1);
}
