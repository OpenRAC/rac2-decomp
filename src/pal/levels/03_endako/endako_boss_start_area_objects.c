#include "common.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"

extern u8 *g_moby_record_base __attribute__((sda));
extern u8 *g_entity_id_lists[];
extern void part_start_record_effect_by_index(s32, s32);
extern void help_unlock_entry(s32);
extern s32 moby_handle_request_slot_state(s32);
extern void DeleteMoby(u8 *);
extern int MemcardSave(s32, s32);
extern u8 g_status_flag_b[0x40] __attribute__((sda));
extern s32 g_object_group_count[] __attribute__((sda));

/* Raises the two flags, sets the entity up from the state's words 0x58 and 0x5C, runs the two
 * boot steps with 13 (func_002AD860 returns a value that the caller drops; declaring it that way
 * is what fixes the register choice of the table address), then hands every entity of the
 * state's group (word 0x80) to func_0029F338 and ends with func_0029B3E0(0, -1). */
void endako_boss_start_area_objects_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u16 *id_ptr;
    u8 *record;

    part_start_record_effect_by_index(*(s32 *)&state->aim.position[2], *(s32 *)&state->aim.position[3]);
    g_status_flag_b[0x04] = 1;
    g_status_flag_b[0x3C] = 1;
    help_unlock_entry(13);
    moby_handle_request_slot_state(13);
    for (id_ptr = (u16 *)g_entity_id_lists[*(s32 *)((u8 *)state + 0x80)];
         (*(s32 *)((u8 *)state + 0x80) & 0xFF) != 0xFF && *(s32 *)((u8 *)state + 0x80) <= g_object_group_count[0] &&
         id_ptr != 0 && ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == (u16 *)g_entity_id_lists[*(s32 *)((u8 *)state + 0x80)]);
         id_ptr++) {
        record = g_moby_record_base + ((*id_ptr & 0x7FFF) << 8);
        if (record == 0)
            break;
        DeleteMoby(record);
    }
    MemcardSave(0, -1);
}




extern void func_320318(void *entity, void *target);
extern u32 func_31CFF8(void *a, void *b, u32 c);
extern float func_2F0148(int a);
extern void func_2FD088(int a, int b, float f);
extern void func_2E77F0(void *fn, void *entity);
extern void endako_boss_move_along_path(u8 *entity);
extern void endako_boss_update_attachment(u8 *entity);
extern void endako_boss_ease_view_angle(u8 *entity);
extern void endako_boss_blend_parts(u8 *entity);
extern void endako_wake_objects_low_counters(u8 *entity);
extern void endako_boss_draw_target_markers(u8 *entity);
extern void gfx_draw_beam_quad_packets(u8 *entity);

/* ticks the entity's sub-states, feeds the 0x95 counter to the engine and
 * re-arms its 200-second timer */
void endako_boss_update_helpers_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u32 timer;

    func_320318(entity, (u8 *)state + 0x70);
    endako_boss_move_along_path(entity);
    endako_boss_ease_view_angle(entity);
    endako_boss_blend_parts(entity);
    endako_wake_objects_low_counters(entity);
    endako_boss_update_attachment(entity);
    if (entity->behavior >= 2)
        func_2FD088(5, 0, state->info.health / func_2F0148(state->info.max_health));
    if (state->unk_3BC != 0)
        func_2E77F0(endako_boss_draw_target_markers, entity);
    if (entity->in_view != 0)
        func_2E77F0(gfx_draw_beam_quad_packets, entity);
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = (u16)(timer + 1);
}


