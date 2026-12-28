#include "common.h"
#include "enums/text_id_kr.h"
#include "kill_counts.h"
#include "missions.h"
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

extern void msg_box_show_short_text_id_kr(int first, int second);
extern int g_level_frame_count_l00;
extern int g_current_map_index;
extern unsigned char g_saved_mission_flags[], g_moby_kill_counts[];
extern CheckpointState g_level_state_l00, g_level_checkpoint_l00;
extern char *g_last_checkpoint_actor __attribute__((sda));
/* Applies a regional activation trigger and records its checkpoint flags. */
void checkpoint_trigger_update_kr(Moby *actor) {
    CheckpointTriggerVars *state = actor->pvars;
    unsigned long long flags;
    unsigned short id;
    unsigned char *packed;
    int bits;
    int active;
    float point[4];
    if (actor->update_dist < 0x20) actor->update_dist = 0x20;
    if (g_level_frame_count_l00 == 0 && state->camera != -1) cam_reset_entry(state->camera);
    {
        int currentFlags = state->current_flags;
        int disabled = currentFlags & 8;
        flags = currentFlags;
        if (disabled) return;
    }
    if (actor->command == 0) {
        actor->command = 1;
        state->unk_1C = 0;
        state->delay = 0;
        return;
    }
    if (state->needed_group_flag != -1 && !MISSION_IS_DONE(state->needed_group_flag)) return;
    if ((flags & 2) && g_hero.vehicle_mode != HERO_AS_CLANK) return;
    if ((flags & 4) && g_hero.vehicle_mode != HERO_AS_HOLOGUISE && g_hero.vehicle_mode != HERO_AS_RATCHET) return;
    if ((flags & 16) && (u32)g_hero.state.control_mode > 1 && (u32)g_hero.state.control_mode != HERO_MODE_NO_CONTROL) return;
    if ((flags & 32) && g_hero.state.current == HERO_STATE_RIDE) return;
    if (state->is_waiting == 2 && fast_dec_word_timer((int *)&state->delay)) state->is_waiting = 0;
    active = IsPointInCuboid(g_hero.motion.pos, state->cuboid_index);
    if (active) goto activate;
    {
        unsigned short triggerId = (u16)actor->uid;
        if (g_level_checkpoint_l00.mobys.gone[(short)triggerId]) goto activate;
        bits = KILL_COUNT_BYTE(triggerId);
        if (triggerId & 1) {
            if ((bits >> 4) & 7) goto activate;
            goto inactive;
        }
        if (!(bits & 7)) goto inactive;
    }
activate:
    {
        if (state->is_waiting && (state->is_active == 0 || state->delay != 0)) goto finish;
        state->is_waiting = 1;
        mission_set_done(actor->mission);
        qcopy(point, actor->position);
        point[2] = coll_probe_ground_height_below(point, 0, 0.5f);
        if (math_fabs(actor->position[2] - point[2]) > 2.0f) point[2] = actor->position[2];
        level_capture_checkpoint_state(point, actor->rot);
        g_level_state_l00.mobys.gone[actor->uid] = 0;
        g_level_checkpoint_l00.mobys.gone[actor->uid] = 0;
        id = (u16)actor->uid;
        {
            int index = (short)id >> 1;
            index += g_current_map_index * 0x400;
            packed = g_moby_kill_counts + index;
        }
        bits = *packed;
        {
            int value = bits & 0xF8;
            if (id & 1) value = bits & 0x8F;
            *packed = value;
        }
        if (state->saves_checkpoint && g_last_checkpoint_actor != actor) {
            msg_box_show_short_text_id_kr(TEXT_CONTINUE_POINT, 90);
            g_last_checkpoint_actor = actor;
        }
        state->delay = 900;
        goto finish;
    }
inactive:
    if (state->is_waiting) state->is_waiting = 2;
finish:
    if (actor->state == 0 && MISSION_IS_DONE(actor->mission)) actor->state = 1;
}
