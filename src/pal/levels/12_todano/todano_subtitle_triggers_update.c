#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/math.h"
#include "game/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoSubtitleTriggersUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer;
} TodanoSubtitleTriggersUpdateVars;

extern Moby *g_moby_pool_start_l12 __attribute__((sda));


extern int subtitle_request_voice_line_pal(int, int);

extern UsageStat g_subtitle_history[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u32 g_frame_counter;
extern int g_current_map_index[] __attribute__((sda));

/* todano_subtitle_triggers_update_pal, the PAL copy of UpdateTodanoSubtitleTriggers: the same C, where subtitle_request_voice_line
   becomes subtitle_request_voice_line_pal, the 0x438 and 0x2A30 frame counts become 0x384 and 0x2328, and
   g_frame_counter is scaled to 50 Hz wherever it is read. Plays subtitle lines, each gated on its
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
        if (IsPointInCuboid(g_hero.motion.pos, *(int *)vars) && (int)g_hero.lock_moby
            && !g_subtitle_history[121].count)
            subtitle_request_voice_line_pal(0xA22, 121);
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_04) && !g_item_owned_flags[ITEM_INFILTRATOR]) {
            if (g_subtitle_history[92].count) {
                if (PAL_FRAMES(g_frame_counter) - g_subtitle_history[92].last_time > 0x384
                    || g_subtitle_history[92].last_time == 0)
                    subtitle_request_voice_line_pal(0xA05, 92);
                else if (g_subtitle_history[92].last_time < PAL_FRAMES(g_frame_counter))
                    g_subtitle_history[92].last_time = PAL_FRAMES(g_frame_counter);
            } else {
                if (g_subtitle_history[92].count < 65535)
                    g_subtitle_history[92].count++;
                if (g_subtitle_history[92].last_time < PAL_FRAMES(g_frame_counter))
                    g_subtitle_history[92].last_time = PAL_FRAMES(g_frame_counter);
                g_subtitle_history[92].level_mask = (g_subtitle_history[92].level_mask | (1 << g_current_map_index[0])) | 0x80000000;
            }
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_08)) {
            Moby *guide_moby = &g_moby_pool_start_l12[vars->unk_0C];

            if (guide_moby && guide_moby->oclass == MOBY_CLASS_THREE_CHILD_BREAK_CONTROLLER && guide_moby->state != MOBY_FREE && guide_moby->state != MOBY_DELETED) {
                if (vars->timer < 0)
                    vars->timer = 0x2328;
                else if (!vars->timer) {
                    u32 seen = g_subtitle_history[93].level_mask & (1 << g_current_map_index[0]);

                    if (!seen)
                        subtitle_request_voice_line_pal(0xA06, 93);
                }
            }
        }
        if (g_item_owned_flags[ITEM_ARMOR_MAGNETIZER] && g_hero.state.current != HERO_STATE_STAND_STILL) {
            u32 seen = g_subtitle_history[127].level_mask & (1 << g_current_map_index[0]);

            if (!seen)
                subtitle_request_voice_line_pal(0xA28, 127);
        }
        if (vars->timer >= 0)
            fast_dec_word_timer(&vars->timer);
        break;
    }
}
