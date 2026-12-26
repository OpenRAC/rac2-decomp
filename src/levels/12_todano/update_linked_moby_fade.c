#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateLinkedMobyFadeVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s32 sound;
} UpdateLinkedMobyFadeVars;

extern s32 flag_is_third_pending_set(void);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void DeleteMoby(void *);
extern void set_moby_color(void *, s32, s32, s32);
extern void coll_push_out_of_rectangle(void *, void *);
extern s32 FloatToInt(f32);
extern void gfx_free_point_light(s32);
extern void offset_moby_class_point_pairs(void *, s32, s32);

extern char g_moby_nibble_table[];
extern SoundVoices g_sound_state;
extern u8 g_level_event_flag_b[];

typedef struct {
    u8 pad[0x464];
    u8 flags[0];
} TodanoObjectFlags;

extern TodanoObjectFlags g_object_flags;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 *g_moby_list_start __attribute__((sda));
extern f32 g_guard_state_decrement __attribute__((sda));
extern s32 g_guard_alarm_bit_shift __attribute__((sda));
extern s32 g_frame_l12_counter MACRO_ADDR;

/* Each object has a three-bit counter in one half of a packed byte. */
#define OBJECT_COUNTERS(o) \
    ((u8 *)D_0019B4A8)[((s16)*(u16 *)((o) + 0xB2) >> 1) + (D_001A79F0 << 10)]
#define INCREMENT_OBJECT_COUNTER(o) { \
    if (*(u16 *)((o) + 0xB2) & 1) { \
        if (((OBJECT_COUNTERS(o) >> 4) & 7) != 7) OBJECT_COUNTERS(o) += 16; \
    } else { \
        if ((OBJECT_COUNTERS(o) & 7) != 7) OBJECT_COUNTERS(o)++; \
    } \
}

/* Shows a looping effect until the object it is linked to has been used up, then fades itself
   out and removes itself. */
void UpdateLinkedMobyFade(Moby *object) {
    UpdateLinkedMobyFadeVars *state = object->pvars;
    s32 delta;
    u16 index;
    s32 bits;
    TodanoObjectFlags *record;

    if (flag_is_third_pending_set()) goto kill;
    index = (u16)object->uid;
    record = &g_object_flags;
    if (record->flags[(s16)index]) goto kill;
    bits = (u8)g_moby_nibble_table[((s16)index >> 1) + (g_current_map_index << 10)];
    if (index & 1) {
        if ((bits >> 4) & 7) goto kill;
    } else if (bits & 7) {
        goto kill;
    }
    goto dispatch;

kill: {
        s32 id;
        VoicePoolRow *effect;

        g_level_event_flag_b[0] = 1;
        INCREMENT_OBJECT_COUNTER((u8 *)object);
        id = state->sound;
        if (id != -1) {
            effect = VOICE_ROW(id);
            if ((u8 *)effect->voice.moby == object && effect->voice.state)
                snd_stop_voice(id);
        }
        state->sound = -1;
        DeleteMoby(object);
        return;
    }

dispatch:
    switch (object->state) {
    case 0:
        object->state = 1;
        object->alpha = 20;
        object->flags |= 0xA08;
        state->unk_0E = -1;
        state->unk_04 = 1.0f;
        set_moby_color(object, 0x80, 0x80, 0x80);
        break;
    case 1: {
        VoicePoolRow *effect;
        u16 index;
        s32 bits;

        effect = VOICE_ROW(state->sound);
        if ((u8 *)effect->voice.moby != object || !effect->voice.state)
            state->sound = PlayMobySound(0, 4, object);
        {
            s32 id = *(s32 *)state;
            u8 *linked;

            if (id != -1) {
                linked = g_moby_list_start + (id << 8);
                if (!linked || linked[0x20] == 0xFE || linked[0x20] == 0xFD)
                    goto activate;
                index = *(u16 *)(linked + 0xB2);
                bits = (u8)g_moby_nibble_table[((s16)index >> 1) + (g_current_map_index << 10)];
                if (index & 1) {
                    if ((bits >> 4) & 7) goto activate;
                    else goto update;
                } else if (!(bits & 7)) {
                    goto update;
                }
activate: {
                    state->unk_04 = 1.0f;
                    object->state = 2;
                    INCREMENT_OBJECT_COUNTER((u8 *)object);
                }
            }
        }
update:
        coll_push_out_of_rectangle(object, state);
        break;
    }
    case 2:
        state->unk_04 -= g_guard_state_decrement;
        if (state->unk_04 < 0.0f)
            object->state = 3;
        else
            object->alpha = FloatToInt(state->unk_04 * 20.0f);
        break;
    case 3: {
        s32 id;
        VoicePoolRow *effect;

        id = state->sound;
        if (id != -1) {
            effect = VOICE_ROW(id);
            if ((u8 *)effect->voice.moby == object && effect->voice.state)
                snd_stop_voice(id);
        }
        state->sound = -1;
        if (state->unk_0E != -1) {
            gfx_free_point_light(state->unk_0E);
            state->unk_0E = -1;
        }
        DeleteMoby(object);
        return;
    }
    }
    delta = 0xC0;
    state->unk_0C += 0xC0;
    if (state->unk_0C > 0x1000) {
        state->unk_0C -= 0x1000;
        delta = -0xF40;
    } else if (state->unk_0C < 0) {
        state->unk_0C += 0x1000;
        delta = 0x10C0;
    }
    if (!(g_frame_l12_counter << g_guard_alarm_bit_shift))
        offset_moby_class_point_pairs(object->pclass, delta, 0);
}
