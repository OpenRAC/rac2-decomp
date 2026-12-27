#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "structs/usage_stat.h"
#include "game/math.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/render.h"
#include "globals/lens_flare.h"
/* barlow_hint_triggers_update: Barlow level object update (hint triggers and the vendor checks).
 *
 * -G8 because the short globals below are gp-relative. -frac2-gcse-unsplit-edges keeps the
 * q->active read at the join after the call test: with split edges PRE inserts it on the
 * critical edge instead. Retail reads q->active three times; thread_jumps sends the nonzero
 * first test to a fresh label, so cse1 does not know the value at the g_barlow_vendor_seen_inactive test,
 * and PRE turns the else-if read into a copy.
 * g_item_owned_flags[0x27] is an unsplit address (MACRO_ADDR) because retail loads it with its own
 * lui at each of its two tests, while the neighbouring flags are gp-relative.
 * Statistic record 52 uses the same saturating update as the other hint records
 * (see subtitle_update_state_machine and space_tourist_all_idle.c): the test folds, and the time is read again.
 */
#include "pvars/hint_triggers.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/system.h"
#include "enums/item_id.h"

extern UsageStat g_subtitle_history[], g_progress_statistics[], g_statistics_table[];
extern u8 g_game_flag_table[];
extern char g_subtitle_state_l04[];
extern unsigned char g_has_heli_pack, g_has_swingshot;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_current_map_index;
extern unsigned int g_frame_counter;
extern char *g_moby_pool_start_l04 __attribute__((sda));
extern int g_barlow_vendor_hint_done __attribute__((sda));
extern int g_barlow_vendor_seen_inactive __attribute__((sda));

extern LensFlare g_lens_flare_state_l04;
extern void lens_flare_reset_light_position(void *);
extern float screen_query_point_value(void *);
extern void gfx_draw_lens_flare_l04(void);
/* Returns the bit mask for a level number. */
static __inline__ unsigned int BarlowLevelBit(int level) { return 1 << level; }

/* Returns non-zero if the hint's record already has the bit for this level set. */
static __inline__ unsigned int BarlowHintPlayed(UsageStat *hint, int level) { return hint->level_mask & BarlowLevelBit(level); }

typedef struct { char pad[0x14]; unsigned char active; } BarlowVendor;

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x4];
    /* 0x5C */ s32 unk_5C;
} BarlowHintTriggersUpdateVehicle;

/* Watches the player's progress on this level and shows the right hint messages, and also checks on the vendor. */
void barlow_hint_triggers_update(Moby *moby)
{
    HintTriggersVars *pvars=moby->pvars;
    BarlowVendor *vendor;
    unsigned int frame, last_frame;
    switch(moby->state) {
    case 0:
        moby->update_dist=255; pvars->frames=2400; moby->state=1;
        lens_flare_reset_light_position(moby);
        sparkle_init_table(moby);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_00) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_subtitle_history[2519].count && !g_statistics_table[115].count) {
            subtitle_request_voice_line(0x9D7,0x2E); g_subtitle_history[46].count=65535;
        }
        if (IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_0C) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_has_heli_pack) {
            if (++pvars->frames>1200) { subtitle_request_voice_line(0x9DE,0x35); pvars->frames=0; }
        }
        if (IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_28) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && g_has_heli_pack && (g_hero.state.current==HERO_STATE_IDLE || g_hero.state.current==HERO_STATE_RUN) && (((g_game_flag_table[PROGRESS_LEVEL_HINTS_A]>>g_current_map_index)^1)&1)) {
            frame=g_frame_counter; last_frame=g_subtitle_history[35].last_time;
            if(frame-last_frame>300 || !last_frame) subtitle_request_voice_line(0x9CC,0x23);
            else if(last_frame<frame) g_subtitle_history[35].last_time=frame;
        }
        if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_40)) g_game_flag_table[PROGRESS_LEVEL_HINTS_A]|=BarlowLevelBit(g_current_map_index);
        if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_08) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_has_swingshot && (s32)g_subtitle_history[49].level_mask >= 0) subtitle_request_voice_line(0x9DA,0x31);
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_14)) {
                ++pvars->inside_frames;
                if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_14) && pvars->inside_frames>240) {
                    frame=g_frame_counter; last_frame=g_subtitle_history[50].last_time;
                    if(frame-last_frame>1080 || !last_frame) subtitle_request_voice_line(0x9DB,0x32);
                    else if(last_frame<frame) g_subtitle_history[50].last_time=frame;
                }
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else pvars->inside_frames=0;
        }
        if(!(g_game_flag_table[PROGRESS_LEVEL_HINTS_B]&16) && IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_44) && g_hero.pack_disabled && (g_frame_counter-g_progress_statistics[38].last_time>432000 || !g_progress_statistics[38].count)) {
            g_game_flag_table[PROGRESS_LEVEL_HINTS_B]|=16; hud_queue_hint_message(TEXT_MISSION_LIST_HELP,0x93);
        }
        if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_48) && g_frame_counter-g_progress_statistics[20].last_time>72000 && !(BarlowHintPlayed(&g_subtitle_history[32], g_current_map_index))) subtitle_request_voice_line(0x9C9,0x20);
        if(g_item_owned_flags[ITEM_THERMANATOR] && IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_2C)) {
            frame=g_frame_counter; last_frame=g_subtitle_history[51].last_time;
            if(frame-last_frame>1080 || !last_frame) subtitle_request_voice_line(0x9DC,0x33);
            else if(last_frame<frame) g_subtitle_history[51].last_time=frame;
            if(g_hero.items[0].item_id==ITEM_THERMANATOR && g_hero.items[0].moby) {
                BarlowHintTriggersUpdateVehicle *vehicle=g_hero.items[0].moby->pvars;
                if(vehicle->unk_54 && !vehicle->unk_5C) g_subtitle_history[51].count=65535;
            }
        }
        if(pvars->linked_moby!=-1 && g_item_owned_flags[ITEM_THERMANATOR]) {
            vendor=((Moby *)(g_moby_pool_start_l04+(pvars->linked_moby<<8)))->pvars;
            if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_20)) {
                if(!vendor->active && !g_barlow_vendor_hint_done) {
                    if(g_subtitle_history[52].count) {
                        last_frame=g_subtitle_history[52].last_time;
                        if(g_frame_counter-last_frame>1080 || !last_frame) subtitle_request_voice_line(0x9DD,0x34);
                        else if(last_frame<g_frame_counter) g_subtitle_history[52].last_time=g_frame_counter;
                        return;
                    }
                    if(g_subtitle_history[52].count<65535) g_subtitle_history[52].count++;
                    if(g_subtitle_history[52].last_time<g_frame_counter) g_subtitle_history[52].last_time=g_frame_counter;
                    g_subtitle_history[52].level_mask = (g_subtitle_history[52].level_mask | BarlowLevelBit(g_current_map_index)) | 0x80000000;
                    return;
                }
            }
            if(vendor->active && g_barlow_vendor_seen_inactive) { g_barlow_vendor_hint_done=1; g_subtitle_history[52].count=65535; }
            else if(!vendor->active) g_barlow_vendor_seen_inactive=1;
        }
        if(IsPointInCuboid(g_hero.motion.pos,pvars->cuboid_index_04) && g_frame_counter-g_progress_statistics[9].last_time>108000 && !(BarlowHintPlayed(&g_subtitle_history[12], g_current_map_index))) subtitle_request_voice_line(0x9B5,12);
        break;
    }
    g_lens_flare_state_l04.intensity=screen_query_point_value(moby);
    gfx_add_draw_callback_first(gfx_draw_lens_flare_l04,moby);
}
