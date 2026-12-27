#include "common.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "pvars/level_marker.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"

extern CheckpointState g_level_state_l19;
extern CheckpointState g_level_checkpoint_l19;

/* Fading level marker: spawn, link/visibility check, fade out, and slot
 * bookkeeping on removal. -O2 -G0 -g (levels 19 and 20). */
#define MACRO_ADDR __attribute__((section(".sdata")))

extern u8 g_moby_group_flags[];
extern u8 g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern u8 g_mission_flags_l19[] MACRO_ADDR;

/* Shows a glowing level marker that fades out when its linked object is activated, then removes itself. */
void level_marker_update_fading(Moby *actor)
{
    LevelMarkerVars *state = actor->pvars;
    float scale = 9.77f;
    int flags;
    int step;
    if (actor->oclass == MOBY_CLASS_LEVEL_MARKER_FADING)
        scale = 6.2f;
    switch (actor->state) {
    case 0:
        state->sound = -1;
        actor->alpha = 0x50;
        actor->state = 1;
        actor->flags |= 0xb0c;
        vec_scale_to_length(actor->rot_rows, actor->rot_rows, state->size / scale);
        vec_scale_to_length(actor->rot_rows[1], actor->rot_rows[1], 0.8f);
        actor->bsphere[3] *= state->size / scale;
        state->light = -1;
        state->glow = 1.0f;
        set_moby_color(actor, 0x80, 0x80, 0x80);
        if (actor->mission != MISSION_NONE && (g_moby_group_flags[actor->mission + g_current_map_index * 16] & 0x80))
            moby_set_state(actor, 3, -1);
        break;
    case 1: {
        VoicePoolRow *link = VOICE_ROW(state->sound);
        int index;
        if ((u8 *)link->voice.moby != actor || link->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(0, 4, actor);
        index = state->group_flag;
        if (index != -1) {
            Moby *entry = &g_moby_pool_start_l19[index];
            if (entry && entry->state != 0xfe && entry->state != 0xfd) {
                flags = g_moby_nibble_table[((int)((unsigned short)entry->uid << 16) >> 17) + g_current_map_index * 0x400];
                if ((unsigned short)entry->uid & 1) {
                    if ((flags >> 4) & 7)
                        goto active;
                    break;
                } else {
                    flags &= 7;
                    goto test_active;
                }
            }
        } else {
            flags = flag_is_third_pending_set(actor);
        test_active:
            if (!flags)
                break;
        }
    active:
        state->glow = 1.0f;
        actor->state = 2;
        break; }
    case 2: {
        int index = state->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if ((u8 *)entry->voice.moby == actor && entry->voice.state)
                snd_stop_voice(index);
        }
        state->glow -= 0.05f;
        state->sound = -1;
        if (state->glow < 0.0f)
            actor->state = 3;
        else
            actor->alpha = FloatToInt(state->glow * 80.0f);
        break; }
    case 3:
        if (state->light != -1) {
            gfx_free_point_light(state->light);
            state->light = -1;
        }
        g_level_state_l19.mobys.gone[actor->uid] = actor->mission + 2;
        if (actor->mission == MISSION_NONE || (!(*(g_mission_flags_l19 + actor->mission) & 0x80) &&
                (g_moby_group_flags[actor->mission + g_current_map_index * 16] & 0x80)))
            g_level_checkpoint_l19.mobys.gone[actor->uid] = actor->mission + 2;
        DeleteMoby(actor);
        return;
    }
    step = 0x10;
    state->turn += 0x10;
    if (state->turn > 0x1000) {
        state->turn -= 0x1000;
        step = -0xff0;
    } else if (state->turn < 0) {
        state->turn += 0x1000;
        step = 0x1010;
    }
    offset_moby_class_point_pairs(actor->pclass, step, 0);
}
