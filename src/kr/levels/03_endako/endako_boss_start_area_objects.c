#include "common.h"
#include "enums/item_id.h"
#include "structs/path.h"
#include "units.h"
#include "pvars/endako_path_actor.h"
#include "pvars/endako_respawning_enemy.h"
#include "pvars/laser_bot.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "structs/voice.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/particles.h"
#include "globals/path_entry_entry.h"

extern void hud_start_overlay_kr(int icon_id, int result_code, float fade);

/* The entity's per-frame sub-states; several are still INCLUDE_ASM markers
 * further down this file, hence the prototypes that repeat their definition. */
extern void endako_boss_move_along_path(u8 *entity);
extern void endako_boss_update_attachment(u8 *entity);
extern void endako_boss_ease_view_angle(u8 *entity);
extern void endako_boss_blend_parts(Moby *entity);
extern void endako_wake_objects_low_counters(u8 *entity);
extern void endako_boss_draw_target_markers(u8 *entity);
extern void gfx_draw_beam_quad_packets(u8 *entity);

/* ticks the entity's sub-states, feeds the 0x95 counter to the engine and
 * re-arms its 200-second timer */
void endako_boss_update_parts_kr(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u32 timer;

    gfx_update_color_fade(entity, &state->fade);
    endako_boss_move_along_path(entity);
    endako_boss_ease_view_angle(entity);
    endako_boss_blend_parts(entity);
    endako_wake_objects_low_counters(entity);
    endako_boss_update_attachment(entity);
    if (entity->behavior >= 2)
        hud_start_overlay_kr(5, 0, state->info.health / IntToFloat(state->info.max_health));
    if (state->shot_count != 0)
        gfx_add_draw_callback_first(endako_boss_draw_target_markers, entity);
    if (entity->in_view != 0)
        gfx_add_draw_callback_first(gfx_draw_beam_quad_packets, entity);
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = (u16)(timer + 1);
}
