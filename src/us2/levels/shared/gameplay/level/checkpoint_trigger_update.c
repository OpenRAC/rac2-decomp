#include "common.h"
#include "enums/hero_state.h"
#include "pvars/checkpoint_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "structs/checkpoint.h"
extern int g_level_frame_count_l00;
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[], g_moby_nibble_table[];
extern CheckpointState g_level_l00_state, g_level_l00_checkpoint;
extern char *g_last_checkpoint_actor __attribute__((sda));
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
    if (g_level_frame_count_l00 == 0 && state->camera != -1) cam_reset_entry(state->camera);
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
    if ((flags & 4) && g_hero.vehicle_mode != HERO_AS_HOLOGUISE && g_hero.vehicle_mode != HERO_AS_RATCHET) return;
    if ((flags & 16) && (u32)g_hero.state.control_mode > 1 && (u32)g_hero.state.control_mode != HERO_MODE_NO_CONTROL) return;
    if ((flags & 32) && g_hero.state.current == HERO_STATE_RIDE) return;
    if (state->is_waiting == 2 && fast_dec_word_timer((int *)&state->delay)) state->is_waiting = 0;
    active = IsPointInCuboid(g_hero.motion.pos, state->cuboid_index);
    if (active) goto activate;
    {
        unsigned short trigger_id = (u16)trigger->uid;
        if (g_level_l00_checkpoint.mobys.gone[(short)trigger_id]) goto activate;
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
        g_level_l00_state.mobys.gone[trigger->uid] = 0;
        g_level_l00_checkpoint.mobys.gone[trigger->uid] = 0;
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
            msg_box_show_short_text_id(0x2DCC, 90);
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
