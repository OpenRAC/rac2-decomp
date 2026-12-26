#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoSubtitleTriggersUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer;
} TodanoSubtitleTriggersUpdateVars;

extern u8 *g_moby_list_start __attribute__((sda));

/* The subtitle history (src/game/gameplay/subtitle_update_state_machine.c): per record, its play count, the time it was last
   played and the levels it was played in (bit 31: played at all). */
typedef struct {
    unsigned short count, pad;
    unsigned int time, levels;
} SubtitleHistory;

extern void moby_set_state(void *, int, int);
extern int subtitle_request_voice_line_pal(int, int);

extern SubtitleHistory g_subtitle_history[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u32 g_frame_counter;
extern int g_current_map_index[] __attribute__((sda));
extern int IsPointInCuboid(void *, int);
extern int fast_dec_word_timer(void *);

/* func_PAL_L12_003EF838, the PAL copy of func_L12_003EB470: the same C, where func_00288E18
   becomes func_PAL_00289730, the 0x438 and 0x2A30 frame counts become 0x384 and 0x2328, and
   D_001A7390 is scaled to 50 Hz wherever it is read. Plays subtitle lines, each gated on its
   record in the subtitle history (the record index is the second argument of the call). */
void todano_subtitle_triggers_update_pal(Moby *moby) {
    TodanoSubtitleTriggersUpdateVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        vars->timer = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, *(int *)vars) && (int)g_hero.lock_moby
            && !g_subtitle_history[121].count)
            subtitle_request_voice_line_pal(0xA22, 121);
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index_04) && !g_item_owned_flags[ITEM_INFILTRATOR]) {
            if (g_subtitle_history[92].count) {
                if (((s32)g_frame_counter * 5 + 2) / 6 - g_subtitle_history[92].time > 0x384
                    || g_subtitle_history[92].time == 0)
                    subtitle_request_voice_line_pal(0xA05, 92);
                else if (g_subtitle_history[92].time < ((s32)g_frame_counter * 5 + 2) / 6)
                    g_subtitle_history[92].time = ((s32)g_frame_counter * 5 + 2) / 6;
            } else {
                if (g_subtitle_history[92].count < 65535)
                    g_subtitle_history[92].count++;
                if (g_subtitle_history[92].time < ((s32)g_frame_counter * 5 + 2) / 6)
                    g_subtitle_history[92].time = ((s32)g_frame_counter * 5 + 2) / 6;
                g_subtitle_history[92].levels = (g_subtitle_history[92].levels | (1u << g_current_map_index[0])) | 0x80000000u;
            }
        }
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index_08)) {
            u8 *guide_moby = g_moby_list_start + (vars->unk_0C << 8);

            if (guide_moby && *(s16 *)(guide_moby + 0xAA) == 0xFB8 && guide_moby[0x20] != 254 && guide_moby[0x20] != 253) {
                if (vars->timer < 0)
                    vars->timer = 0x2328;
                else if (!vars->timer) {
                    u32 seen = g_subtitle_history[93].levels & (1 << g_current_map_index[0]);

                    if (!seen)
                        subtitle_request_voice_line_pal(0xA06, 93);
                }
            }
        }
        if (g_item_owned_flags[ITEM_ARMOR_MAGNETIZER] && g_hero.state.current != HERO_STATE_STAND_STILL) {
            u32 seen = g_subtitle_history[127].levels & (1 << g_current_map_index[0]);

            if (!seen)
                subtitle_request_voice_line_pal(0xA28, 127);
        }
        if (vars->timer >= 0)
            fast_dec_word_timer(&vars->timer);
        break;
    }
}
