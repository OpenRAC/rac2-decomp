#include "common.h"
#include "enums/progress_flag.h"
#include "structs/usage_stat.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/render.h"
#include "globals/lens_flare.h"
/* barlow_hint_triggers_update_pal, the PAL copy of barlow_hint_triggers_update: Barlow level object update (hint
 * triggers and the vendor checks). The same C, where the time is scaled to 50 Hz at each read and
 * the intervals become 250, 900, 200, 360000, 60000 and 90000. Each repeated division is merged
 * by cse but keeps its divide-by-zero trap, so the reads stay written out. Record 52 reads
 * maximum directly: an `old` local there moves the load ahead of the division.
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
extern unsigned char g_barlow_hint_inside_flag, g_barlow_hint_seen_flag;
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
static __inline__ unsigned int BarlowLevelBit(int level) { return 1 << level; }

static __inline__ unsigned int BarlowHintPlayed(UsageStat *hint, int level) { return hint->level_mask & BarlowLevelBit(level); }

typedef struct { char pad[0x14]; unsigned char active; } BarlowVendor;

/* Barlow level object update: plays voice-line hints when the player is in certain areas and checks the vendor (PAL: 50 Hz timings). */
void barlow_hint_triggers_update_pal(Moby *moby)
{
    HintTriggersVars *vars=moby->pvars;
    BarlowVendor *vendor;
    unsigned int prev_time;
    switch(moby->state) {
    case 0:
        moby->update_dist=255; vars->frames=2400; moby->state=1;
        lens_flare_reset_light_position(moby);
        sparkle_init_table(moby);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_00) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_subtitle_history[2519].count && !g_statistics_table[115].count) {
            subtitle_request_voice_line(0x9D7,0x2E); g_subtitle_history[46].count=65535;
        }
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_0C) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_barlow_hint_inside_flag) {
            if (++vars->frames>1200) { subtitle_request_voice_line(0x9DE,0x35); vars->frames=0; }
        }
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_28) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && g_barlow_hint_inside_flag && (g_hero.state.current==HERO_STATE_IDLE || g_hero.state.current==HERO_STATE_RUN) && (((g_game_flag_table[PROGRESS_LEVEL_HINTS_A]>>g_current_map_index)^1)&1)) {
            prev_time=g_subtitle_history[35].last_time;
            if(PAL_FRAMES(g_frame_counter)-prev_time>250 || !prev_time) subtitle_request_voice_line(0x9CC,0x23);
            else if(prev_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[35].last_time=PAL_FRAMES(g_frame_counter);
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_40)) g_game_flag_table[PROGRESS_LEVEL_HINTS_A]|=BarlowLevelBit(g_current_map_index);
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_08) && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && !g_barlow_hint_seen_flag && (s32)g_subtitle_history[49].level_mask >= 0) subtitle_request_voice_line(0x9DA,0x31);
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)g_subtitle_state_l04 && *(int *)(g_subtitle_state_l04 + 0x24)==-1 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_14)) {
                ++vars->inside_frames;
                if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_14) && vars->inside_frames>200) {
                    prev_time=g_subtitle_history[50].last_time;
                    if(PAL_FRAMES(g_frame_counter)-prev_time>900 || !prev_time) subtitle_request_voice_line(0x9DB,0x32);
                    else if(prev_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[50].last_time=PAL_FRAMES(g_frame_counter);
                }
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else vars->inside_frames=0;
        }
        if(!(g_game_flag_table[PROGRESS_LEVEL_HINTS_B]&16) && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_44) && g_hero.pack_disabled && (PAL_FRAMES(g_frame_counter)-g_progress_statistics[38].last_time>360000 || !g_progress_statistics[38].count)) {
            g_game_flag_table[PROGRESS_LEVEL_HINTS_B]|=16; hud_queue_hint_message(0xA3C,0x93);
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_48) && PAL_FRAMES(g_frame_counter)-g_progress_statistics[20].last_time>60000 && !(BarlowHintPlayed(&g_subtitle_history[32], g_current_map_index))) subtitle_request_voice_line(0x9C9,0x20);
        if(g_item_owned_flags[ITEM_THERMANATOR] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_2C)) {
            prev_time=g_subtitle_history[51].last_time;
            if(PAL_FRAMES(g_frame_counter)-prev_time>900 || !prev_time) subtitle_request_voice_line(0x9DC,0x33);
            else if(prev_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[51].last_time=PAL_FRAMES(g_frame_counter);
            if(g_hero.items[0].item_id==ITEM_THERMANATOR && g_hero.items[0].moby) {
                char *vehicle=g_hero.items[0].moby->pvars;
                if(*(int *)(vehicle + 0x54) && !*(int *)(vehicle + 0x5C)) g_subtitle_history[51].count=65535;
            }
        }
        if(vars->linked_moby!=-1 && g_item_owned_flags[ITEM_THERMANATOR]) {
            vendor=*(BarlowVendor **)(g_moby_pool_start_l04+(vars->linked_moby<<8)+0x68);
            if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_20)) {
                if(!vendor->active && !g_barlow_vendor_hint_done) {
                    if(g_subtitle_history[52].count) {
                        if(PAL_FRAMES(g_frame_counter)-g_subtitle_history[52].last_time>900 || !g_subtitle_history[52].last_time) subtitle_request_voice_line(0x9DD,0x34);
                        else if(g_subtitle_history[52].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[52].last_time=PAL_FRAMES(g_frame_counter);
                        return;
                    }
                    if(g_subtitle_history[52].count<65535) g_subtitle_history[52].count++;
                    if(g_subtitle_history[52].last_time<PAL_FRAMES(g_frame_counter)) g_subtitle_history[52].last_time=PAL_FRAMES(g_frame_counter);
                    g_subtitle_history[52].level_mask = (g_subtitle_history[52].level_mask | BarlowLevelBit(g_current_map_index)) | 0x80000000;
                    return;
                }
            }
            if(vendor->active && g_barlow_vendor_seen_inactive) { g_barlow_vendor_hint_done=1; g_subtitle_history[52].count=65535; }
            else if(!vendor->active) g_barlow_vendor_seen_inactive=1;
        }
        if(IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04) && PAL_FRAMES(g_frame_counter)-g_progress_statistics[9].last_time>90000 && !(BarlowHintPlayed(&g_subtitle_history[12], g_current_map_index))) subtitle_request_voice_line(0x9B5,12);
        break;
    }
    g_lens_flare_state_l04.intensity=screen_query_point_value(moby);
    gfx_add_draw_callback_first(gfx_draw_lens_flare_l04,moby);
}
