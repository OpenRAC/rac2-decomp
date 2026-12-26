#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LevelMarkerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 sound;
} LevelMarkerVars;

/* Fading level marker: spawn, link/visibility check, fade out, and slot
 * bookkeeping on removal. -O2 -G0 -g (levels 19 and 20). */
#define MACRO_ADDR __attribute__((section(".sdata")))


extern SoundVoices g_sound_state;
extern u8 g_moby_group_flags[];
extern u8 g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
extern u8 *g_moby_l19_array __attribute__((sda));
extern u8 g_level_marker_flags[] MACRO_ADDR;
typedef struct { u8 pad[0x464]; u8 slot[1]; } SlotTable;
extern SlotTable g_marker_slot_table;
extern SlotTable g_trigger_active_table;
extern void vec_scale_to_length(void *, void *, float);
extern void set_moby_color(void *, int, int, int);
extern void moby_set_state(u8 *, u8, s32);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(s32);
extern s32 flag_is_third_pending_set(u8 *);
extern s32 FloatToInt(float);
extern void gfx_free_point_light(s32);
extern void DeleteMoby(void *);
extern void offset_moby_class_point_pairs(unsigned char *, int, int);

/* Shows a glowing level marker that fades out when its linked object is activated, then removes itself. */
void level_marker_update_fading(Moby *actor)
{
    LevelMarkerVars *state = actor->pvars;
    float scale = 9.77f;
    int flags;
    int step;
    if (actor->oclass == 0x1204 /* moby class 4612 */)
        scale = 6.2f;
    switch (actor->state) {
    case 0:
        state->sound = -1;
        actor->alpha = 0x50;
        actor->state = 1;
        actor->flags |= 0xb0c;
        vec_scale_to_length(actor->rot_rows, actor->rot_rows, state->unk_0C / scale);
        vec_scale_to_length(actor->rot_rows[1], actor->rot_rows[1], 0.8f);
        actor->bsphere[3] *= state->unk_0C / scale;
        state->unk_0A = -1;
        state->unk_04 = 1.0f;
        set_moby_color(actor, 0x80, 0x80, 0x80);
        if (actor->mission != MISSION_NONE && (g_moby_group_flags[actor->mission + g_current_map_index * 16] & 0x80))
            moby_set_state(actor, 3, -1);
        break;
    case 1: {
        VoicePoolRow *link = VOICE_ROW(state->sound);
        int index;
        if ((u8 *)link->voice.moby != actor || link->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(0, 4, (char *)actor);
        index = *(int *)state;
        if (index != -1) {
            u8 *entry = g_moby_l19_array + index * 0x100;
            if (entry && entry[0x20] != 0xfe && entry[0x20] != 0xfd) {
                flags = g_moby_nibble_table[((int)(*(unsigned short *)(entry + 0xb2) << 16) >> 17) + g_current_map_index * 0x400];
                if (*(unsigned short *)(entry + 0xb2) & 1) {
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
        state->unk_04 = 1.0f;
        actor->state = 2;
        break; }
    case 2: {
        int index = state->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if ((u8 *)entry->voice.moby == actor && entry->voice.state)
                snd_stop_voice(index);
        }
        state->unk_04 -= 0.05f;
        state->sound = -1;
        if (state->unk_04 < 0.0f)
            actor->state = 3;
        else
            actor->alpha = FloatToInt(state->unk_04 * 80.0f);
        break; }
    case 3:
        if (state->unk_0A != -1) {
            gfx_free_point_light(state->unk_0A);
            state->unk_0A = -1;
        }
        g_marker_slot_table.slot[actor->uid] = actor->mission + 2;
        if (actor->mission == MISSION_NONE || (!(*(g_level_marker_flags + actor->mission) & 0x80) &&
                (g_moby_group_flags[actor->mission + g_current_map_index * 16] & 0x80)))
            g_trigger_active_table.slot[actor->uid] = actor->mission + 2;
        DeleteMoby(actor);
        return;
    }
    step = 0x10;
    state->unk_08 += 0x10;
    if (state->unk_08 > 0x1000) {
        state->unk_08 -= 0x1000;
        step = -0xff0;
    } else if (state->unk_08 < 0) {
        state->unk_08 += 0x1000;
        step = 0x1010;
    }
    offset_moby_class_point_pairs(actor->pclass, step, 0);
}
