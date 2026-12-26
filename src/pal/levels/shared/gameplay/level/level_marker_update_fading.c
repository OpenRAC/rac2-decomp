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

/* Shows a glowing level marker that fades out when its linked object is activated, then removes itself (PAL). */
void level_marker_update_fading_pal(Moby *moby)
{
    LevelMarkerVars *vars = moby->pvars;
    float scale = 9.77f;
    int flags;
    int step;
    if (moby->oclass == 0x1204)
        scale = 6.2f;
    switch (moby->state) {
    case 0:
        vars->sound = -1;
        moby->alpha = 0x50;
        moby->state = 1;
        moby->flags |= 0xb0c;
        vec_scale_to_length(moby->rot_rows, moby->rot_rows, vars->unk_0C / scale);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 0.8f);
        moby->bsphere[3] *= vars->unk_0C / scale;
        vars->unk_0A = -1;
        vars->unk_04 = 1.0f;
        set_moby_color(moby, 0x80, 0x80, 0x80);
        if (moby->mission != MISSION_NONE && (g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80))
            moby_set_state(moby, 3, -1);
        break;
    case 1: {
        VoicePoolRow *link = VOICE_ROW(vars->sound);
        int index;
        if ((u8 *)link->voice.moby != moby || link->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0, 4, (char *)moby);
        index = *(int *)vars;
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
            flags = flag_is_third_pending_set(moby);
        test_active:
            if (!flags)
                break;
        }
    active:
        vars->unk_04 = 1.0f;
        moby->state = 2;
        break; }
    case 2: {
        int index = vars->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if ((u8 *)entry->voice.moby == moby && entry->voice.state)
                snd_stop_voice(index);
        }
        vars->unk_04 -= 0.060000002f;
        vars->sound = -1;
        if (vars->unk_04 < 0.0f)
            moby->state = 3;
        else
            moby->alpha = FloatToInt(vars->unk_04 * 80.0f);
        break; }
    case 3:
        if (vars->unk_0A != -1) {
            gfx_free_point_light(vars->unk_0A);
            vars->unk_0A = -1;
        }
        g_marker_slot_table.slot[moby->uid] = moby->mission + 2;
        if (moby->mission == MISSION_NONE || (!(*(g_level_marker_flags + moby->mission) & 0x80) &&
                (g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80)))
            g_trigger_active_table.slot[moby->uid] = moby->mission + 2;
        DeleteMoby(moby);
        return;
    }
    step = 0x10;
    vars->unk_08 += 0x10;
    if (vars->unk_08 > 0x1000) {
        vars->unk_08 -= 0x1000;
        step = -0xff0;
    } else if (vars->unk_08 < 0) {
        vars->unk_08 += 0x1000;
        step = 0x1010;
    }
    offset_moby_class_point_pairs(moby->pclass, step, 0);
}
