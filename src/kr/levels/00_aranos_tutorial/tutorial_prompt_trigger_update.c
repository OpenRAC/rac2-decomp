#include "common.h"
#include "enums/text_id_kr.h"
#include "enums/message_mode.h"
#include "globals/subtitle_state.h"
#include "structs/usage_stat.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "pvars/tutorial_prompt_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/text.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/ui.h"
#include "globals/tutorial_prompt_state.h"

extern int subtitle_request_voice_line_kr(int key, int selection);
extern void menu_set_size_limits_kr(int first, int second);
extern UsageStat g_subtitle_history[];
extern unsigned short g_tutorial_flag_third[],g_tutorial_flag_first[],g_tutorial_flag_second[];
extern int g_player_stats __attribute__((sda)),g_chosen_items __attribute__((sda));
extern unsigned char *g_moby_list_head_l00 __attribute__((sda));
extern SubtitleState g_subtitle_state_l00;

/* Shows tutorial help prompts when the hero reaches the matching trigger area, and locks interaction while a prompt is up. */
void tutorial_prompt_trigger_update_kr(Moby *object) {
    TutorialPromptTriggerVars *zones=object->pvars;
    Moby *nearby;
    switch(object->state) {
    case 0:
        object->update_dist=255; object->state=1; break;
    case 1:
        if(!g_subtitle_history[6].count) {
            for(nearby=g_moby_list_head_l00;nearby;nearby=nearby->next) {
                if(nearby->oclass==MOBY_CLASS_NANOTECH_BALL && fast_vec_dist(nearby->position,g_hero.motion.pos)<10.0f && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[6].count && !moby_is_state_one(nearby)) {
                    if(g_hero.health.hp<g_player_stats) subtitle_request_voice_line_kr(0x9af,6);
                    else if(fast_vec_dist(nearby->position,g_hero.motion.pos)<1.0f && !g_subtitle_history[62].count) subtitle_request_voice_line_kr(0x9e7,0x3e);
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_00) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[2].count) subtitle_request_voice_line_kr(0x9ab,2);
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_04) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[3].count && !g_subtitle_history[4].count) {
            if(g_chosen_items==30) subtitle_request_voice_line_kr(0x9ac,3);
            else if(g_chosen_items==42) subtitle_request_voice_line_kr(0x9ad,4);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_0C) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[7].count && !g_subtitle_history[8].count && !g_subtitle_history[9].count && moby_count_group_not_in_state(zones->watched_group,-1)) {
            if(g_chosen_items==42) subtitle_request_voice_line_kr(0x9b0,7);
            else if(g_tutorial_flag_third[0]) subtitle_request_voice_line_kr(0x9b1,8);
            else subtitle_request_voice_line_kr(0x9b2,9);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_08) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1) {
            if(is_challenge_mode() && !g_subtitle_history[120].count) {
                int first,second;
                g_subtitle_history[120].count=1;
                first=GetLocalizedString(TEXT_TO_CONTINUE);second=GetLocalizedString(TEXT_BOLT_MULTIPLIER_HELP);
                settings_store_four(first,0,second,1);menu_set_size_limits_kr(0x60,0);game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK,MESSAGE_NOTICE,0,0);
            } else if(!is_challenge_mode() && !g_subtitle_history[5].count && !g_tutorial_flag_first[0]) subtitle_request_voice_line_kr(0x9ae,5);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_10) && !g_tutorial_flag_second[0] && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[10].count) subtitle_request_voice_line_kr(0x9b3,10);
        break;
    }
    g_hero.moby->unk_7E|=1;
    { Moby *scan_moby; for(scan_moby=g_moby_list_head_l00;scan_moby;scan_moby=scan_moby->next) if(scan_moby->oclass==0xac1) scan_moby->unk_7E|=1; }
    if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_18) || IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_1C)) g_hero.vent_updraft=1;
    else g_hero.vent_updraft=0;
}
