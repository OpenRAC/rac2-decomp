#include "names.h"
/* func_PAL_L04_00426EF0, the PAL copy of func_L04_00422318: Barlow level object update (hint
 * triggers and the vendor checks). The same C, where the time is scaled to 50 Hz at each read and
 * the intervals become 250, 900, 200, 360000, 60000 and 90000. Each repeated division is merged
 * by cse but keeps its divide-by-zero trap, so the reads stay written out. Record 52 reads
 * maximum directly: an `old` local there moves the load ahead of the division.
 *
 * -G8 because the short globals below are gp-relative. -frac2-gcse-unsplit-edges keeps the
 * q->active read at the join after the call test: with split edges PRE inserts it on the
 * critical edge instead. Retail reads q->active three times; thread_jumps sends the nonzero
 * first test to a fresh label, so cse1 does not know the value at the D_L04_001B0D00 test,
 * and PRE turns the else-if read into a copy.
 * D_001A7AF8[0x27] is an unsplit address (MACRO_ADDR) because retail loads it with its own
 * lui at each of its two tests, while the neighbouring flags are gp-relative.
 * Statistic record 52 uses the same saturating update as the other hint records
 * (see func_00289178 and L12_00398E50-g8.c): the test folds, and the time is read again.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
typedef struct { unsigned short count, pad; unsigned int maximum; int levels; } Statistics;
typedef struct { unsigned char b[0x76]; } HintFlags;
typedef union { char b[0x2600]; int i[0x980]; char *vars[0x980]; } HeroStateView;
extern Statistics g_subtitle_history[], g_progress_statistics[], g_statistics_table[];
extern HintFlags g_game_flag_table;
extern char g_barlow_hint_state[];
extern unsigned char g_barlow_hint_inside_flag, g_barlow_hint_seen_flag;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_current_map_index;
extern unsigned int g_frame_counter;
extern char *g_moby_l04_pool __attribute__((sda));
extern int g_barlow_vendor_hint_done __attribute__((sda));
extern int g_barlow_vendor_seen_inactive __attribute__((sda));

typedef struct { void *object; int state; float intensity; } HintFlare;
extern HintFlare g_lens_flare;
extern int IsPointInCuboid(void *,int);
extern int subtitle_request_voice_line(int,int);
extern void hud_queue_hint_message(int,int);
extern void lens_flare_reset_light_position(void *);
extern void sparkle_init_table(void *);
extern float screen_query_point_value(void *);
extern void gfx_l04_draw_lens_flare(void);
extern void gfx_add_draw_callback_first(void *,void *);
static __inline__ unsigned int BarlowLevelBit(int level) { return 1U << level; }

static __inline__ unsigned int BarlowHintPlayed(Statistics *hint, int level) { return hint->levels & BarlowLevelBit(level); }

typedef struct { char pad[0x14]; unsigned char active; } BarlowVendor;

/* Barlow level object update: plays voice-line hints when the player is in certain areas and checks the vendor (PAL: 50 Hz timings). */
void barlow_hint_triggers_update_pal(Moby *moby)
{
    char *vars=moby->pvars;
    BarlowVendor *q;
    unsigned int prev_time;
    switch(moby->state) {
    case 0:
        moby->update_dist=255; *(int *)(vars + 0x10)=2400; moby->state=1;
        lens_flare_reset_light_position(moby);
        sparkle_init_table(moby);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0)) && !*(int *)(g_barlow_hint_state + 0) && *(int *)(g_barlow_hint_state + 0x24)==-1 && !g_subtitle_history[2519].count && !g_statistics_table[115].count) {
            subtitle_request_voice_line(0x9D7,0x2E); g_subtitle_history[46].count=65535;
        }
        if (IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0xC)) && !*(int *)(g_barlow_hint_state + 0) && *(int *)(g_barlow_hint_state + 0x24)==-1 && !g_barlow_hint_inside_flag) {
            if (++*(int *)(vars + 0x10)>1200) { subtitle_request_voice_line(0x9DE,0x35); *(int *)(vars + 0x10)=0; }
        }
        if (IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x28)) && !*(int *)(g_barlow_hint_state + 0) && *(int *)(g_barlow_hint_state + 0x24)==-1 && g_barlow_hint_inside_flag && (*(int *)(((char *)&g_hero + 0x80) + 0x2214)==0 || *(int *)(((char *)&g_hero + 0x80) + 0x2214)==2) && (((g_game_flag_table.b[116]>>g_current_map_index)^1)&1)) {
            prev_time=g_subtitle_history[35].maximum;
            if(((s32)(g_frame_counter) * 5 + 2) / 6-prev_time>250 || !prev_time) subtitle_request_voice_line(0x9CC,0x23);
            else if(prev_time<((s32)(g_frame_counter) * 5 + 2) / 6) g_subtitle_history[35].maximum=((s32)(g_frame_counter) * 5 + 2) / 6;
        }
        if(IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x40))) g_game_flag_table.b[116]|=BarlowLevelBit(g_current_map_index);
        if(IsPointInCuboid(&g_hero.motion,*(int *)(vars + 8)) && !*(int *)(g_barlow_hint_state + 0) && *(int *)(g_barlow_hint_state + 0x24)==-1 && !g_barlow_hint_seen_flag && g_subtitle_history[49].levels>=0) subtitle_request_voice_line(0x9DA,0x31);
        if(g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !*(int *)(g_barlow_hint_state + 0) && *(int *)(g_barlow_hint_state + 0x24)==-1 && IsPointInCuboid(((HeroStateView *)&g_hero)->b+0x80,*(int *)(vars + 0x14))) {
                ++*(int *)(vars + 0x18);
                if(IsPointInCuboid(((HeroStateView *)&g_hero)->b+0x80,*(int *)(vars + 0x14)) && *(int *)(vars + 0x18)>200) {
                    prev_time=g_subtitle_history[50].maximum;
                    if(((s32)(g_frame_counter) * 5 + 2) / 6-prev_time>900 || !prev_time) subtitle_request_voice_line(0x9DB,0x32);
                    else if(prev_time<((s32)(g_frame_counter) * 5 + 2) / 6) g_subtitle_history[50].maximum=((s32)(g_frame_counter) * 5 + 2) / 6;
                }
        } else {
            if(g_hero.state.control_mode==HERO_MODE_SWIM) g_subtitle_history[50].count=65535;
            else *(int *)(vars + 0x18)=0;
        }
        if(!(g_game_flag_table.b[117]&16) && IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x44)) && g_hero.pack_disabled && (((s32)(g_frame_counter) * 5 + 2) / 6-g_progress_statistics[38].maximum>360000 || !g_progress_statistics[38].count)) {
            g_game_flag_table.b[117]|=16; hud_queue_hint_message(0xA3C,0x93);
        }
        if(IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x48)) && ((s32)(g_frame_counter) * 5 + 2) / 6-g_progress_statistics[20].maximum>60000 && !(BarlowHintPlayed(&g_subtitle_history[32], g_current_map_index))) subtitle_request_voice_line(0x9C9,0x20);
        if(g_item_owned_flags[ITEM_THERMANATOR] && IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x2C))) {
            prev_time=g_subtitle_history[51].maximum;
            if(((s32)(g_frame_counter) * 5 + 2) / 6-prev_time>900 || !prev_time) subtitle_request_voice_line(0x9DC,0x33);
            else if(prev_time<((s32)(g_frame_counter) * 5 + 2) / 6) g_subtitle_history[51].maximum=((s32)(g_frame_counter) * 5 + 2) / 6;
            if(g_hero.items[0].item_id==ITEM_THERMANATOR && g_hero.items[0].moby) {
                char *vehicle=*(char **)(((char *)g_hero.items[0].moby)+0x68);
                if(*(int *)(vehicle + 0x54) && !*(int *)(vehicle + 0x5C)) g_subtitle_history[51].count=65535;
            }
        }
        if(*(int *)(vars + 0x1C)!=-1 && g_item_owned_flags[ITEM_THERMANATOR]) {
            q=*(BarlowVendor **)(g_moby_l04_pool+(*(int *)(vars + 0x1C)<<8)+0x68);
            if(IsPointInCuboid(&g_hero.motion,*(int *)(vars + 0x20))) {
                if(!q->active && !g_barlow_vendor_hint_done) {
                    if(g_subtitle_history[52].count) {
                        if(((s32)(g_frame_counter) * 5 + 2) / 6-g_subtitle_history[52].maximum>900 || !g_subtitle_history[52].maximum) subtitle_request_voice_line(0x9DD,0x34);
                        else if(g_subtitle_history[52].maximum<((s32)(g_frame_counter) * 5 + 2) / 6) g_subtitle_history[52].maximum=((s32)(g_frame_counter) * 5 + 2) / 6;
                        return;
                    }
                    if(g_subtitle_history[52].count<65535) g_subtitle_history[52].count++;
                    if(g_subtitle_history[52].maximum<((s32)(g_frame_counter) * 5 + 2) / 6) g_subtitle_history[52].maximum=((s32)(g_frame_counter) * 5 + 2) / 6;
                    g_subtitle_history[52].levels = (g_subtitle_history[52].levels | BarlowLevelBit(g_current_map_index)) | 0x80000000;
                    return;
                }
            }
            if(q->active && g_barlow_vendor_seen_inactive) { g_barlow_vendor_hint_done=1; g_subtitle_history[52].count=65535; }
            else if(!q->active) g_barlow_vendor_seen_inactive=1;
        }
        if(IsPointInCuboid(&g_hero.motion,*(int *)(vars + 4)) && ((s32)(g_frame_counter) * 5 + 2) / 6-g_progress_statistics[9].maximum>90000 && !(BarlowHintPlayed(&g_subtitle_history[12], g_current_map_index))) subtitle_request_voice_line(0x9B5,12);
        break;
    }
    g_lens_flare.intensity=screen_query_point_value(moby);
    gfx_add_draw_callback_first(gfx_l04_draw_lens_flare,moby);
}
