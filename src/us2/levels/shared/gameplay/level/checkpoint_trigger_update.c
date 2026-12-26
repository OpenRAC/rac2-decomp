#include "common.h"
#include "pvars/checkpoint_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern int g_frame_l00_counter;
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[], g_moby_nibble_table[];
typedef struct { char pad[0x464]; u8 disabled[1]; } TriggerTable;
extern TriggerTable g_level_work_area, g_controller_level_state;
extern char *g_last_checkpoint_actor __attribute__((sda));
extern void cam_reset_entry(int arg0);
extern int fast_dec_word_timer(int *), IsPointInCuboid(void *, int);
extern void moby_mark_table_entry_flagged(unsigned int);
extern float coll_probe_ground_height_below(void *, int, float), math_fabs(float);
extern void level_capture_checkpoint_state(void *, void *), value_set_entry_by_index(int, int);
/* Applies a regional activation trigger and records its checkpoint flags. */
void checkpoint_trigger_update_us2(Moby *trigger) {
    CheckpointTriggerVars *state = trigger->pvars;
    unsigned long long flags;
    unsigned short id;
    unsigned char *packed;
    int bits;
    int active;
    float point[4];
    if (trigger->update_dist < 0x20) trigger->update_dist = 0x20;
    if (g_frame_l00_counter == 0 && state->camera != -1) cam_reset_entry(state->camera);
    {
        int current_flags = state->current_flags;
        int disabled = current_flags & 8;
        flags = current_flags;
        if (disabled) return;
    }
    if (trigger->command == 0) {
        trigger->command = 1;
        state->unk_1C = 0;
        state->delay = 0;
        return;
    }
    if (state->needed_group_flag != -1 && !(g_moby_group_flags[state->needed_group_flag + g_current_map_index * 16] & 0x80)) return;
    if ((flags & 2) && g_hero.vehicle_mode != HERO_AS_CLANK) return;
    if ((flags & 4) && g_hero.vehicle_mode != 3 && g_hero.vehicle_mode != HERO_AS_RATCHET) return;
    if ((flags & 16) && *(u32 *)((char *)&g_hero + 0x229C) > 1 && *(u32 *)((char *)&g_hero + 0x229C) != 9) return;
    if ((flags & 32) && g_hero.state.current == HERO_STATE_RIDE) return;
    if (state->is_waiting == 2 && fast_dec_word_timer((int *)&state->delay)) state->is_waiting = 0;
    active = IsPointInCuboid((&g_hero.motion), state->cuboid_index);
    if (active) goto activate;
    {
        unsigned short trigger_id = (u16)trigger->uid;
        if (g_controller_level_state.disabled[(short)trigger_id]) goto activate;
        bits = g_moby_nibble_table[((short)trigger_id >> 1) + g_current_map_index * 0x400];
        if (trigger_id & 1) {
            if ((bits >> 4) & 7) goto activate;
            goto inactive;
        }
        if (!(bits & 7)) goto inactive;
    }
activate:
    {
        if (state->is_waiting && (state->is_active == 0 || state->delay != 0)) goto finish;
        state->is_waiting = 1;
        moby_mark_table_entry_flagged(trigger->mission);
        qcopy(point, trigger->position);
        point[2] = coll_probe_ground_height_below(point, 0, 0.5f);
        if (math_fabs(trigger->position[2] - point[2]) > 2.0f) point[2] = trigger->position[2];
        level_capture_checkpoint_state(point, trigger->rot);
        g_level_work_area.disabled[trigger->uid] = 0;
        g_controller_level_state.disabled[trigger->uid] = 0;
        id = (u16)trigger->uid;
        {
            int index = (short)id >> 1;
            index += g_current_map_index * 0x400;
            packed = g_moby_nibble_table + index;
        }
        bits = *packed;
        {
            int value = bits & 0xF8;
            if (id & 1) value = bits & 0x8F;
            *packed = value;
        }
        if (state->saves_checkpoint && g_last_checkpoint_actor != trigger) {
            value_set_entry_by_index(0x2DCC, 90);
            g_last_checkpoint_actor = trigger;
        }
        state->delay = 900;
        goto finish;
    }
inactive:
    if (state->is_waiting) state->is_waiting = 2;
finish:
    if (trigger->state == 0 && (g_moby_group_flags[trigger->mission + g_current_map_index * 16] & 0x80)) trigger->state = 1;
}
