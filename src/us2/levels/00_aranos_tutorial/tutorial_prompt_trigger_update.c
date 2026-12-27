#include "common.h"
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

extern unsigned short g_subtitle_history[];
extern unsigned short g_tutorial_flag_third[],g_tutorial_flag_first[],g_tutorial_flag_second[];
extern int g_player_stats __attribute__((sda)),g_menu_choice_table __attribute__((sda));
extern unsigned char *g_moby_list_head_l00 __attribute__((sda));
extern TutorialPromptState g_subtitle_state_l00;

/* Shows tutorial help prompts when the hero reaches the matching trigger area, and locks interaction while a prompt is up. */
void tutorial_prompt_trigger_update_us2(Moby *object) {
    TutorialPromptTriggerVars *zones=object->pvars;
    Moby *nearby;
    switch(object->state) {
    case 0:
        object->update_dist=255; object->state=1; break;
    case 1:
        if(!g_subtitle_history[0x48/2]) {
            for(nearby=g_moby_list_head_l00;nearby;nearby=nearby->next) {
                if(nearby->oclass==MOBY_CLASS_NANOTECH_BALL && fast_vec_dist(nearby->position,g_hero.motion.pos)<10.0f && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1 && !g_subtitle_history[0x48/2] && !moby_is_state_one(nearby)) {
                    if(g_hero.health.hp<g_player_stats) subtitle_request_voice_line(0x9af,6);
                    else if(fast_vec_dist(nearby->position,g_hero.motion.pos)<1.0f && !g_subtitle_history[0x2e8/2]) subtitle_request_voice_line(0x9e7,0x3e);
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_00) && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1 && !g_subtitle_history[0x18/2]) subtitle_request_voice_line(0x9ab,2);
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_04) && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1 && !g_subtitle_history[0x24/2] && !g_subtitle_history[0x30/2]) {
            if(g_menu_choice_table==30) subtitle_request_voice_line(0x9ac,3);
            else if(g_menu_choice_table==42) subtitle_request_voice_line(0x9ad,4);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_0C) && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1 && !g_subtitle_history[0x54/2] && !g_subtitle_history[0x60/2] && !g_subtitle_history[0x6c/2] && moby_count_group_not_in_state(zones->watched_group,-1)) {
            if(g_menu_choice_table==42) subtitle_request_voice_line(0x9b0,7);
            else if(g_tutorial_flag_third[0]) subtitle_request_voice_line(0x9b1,8);
            else subtitle_request_voice_line(0x9b2,9);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_08) && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1) {
            if(flag_is_byte_set() && !g_subtitle_history[0x5a0/2]) {
                int first,second;
                g_subtitle_history[0x5a0/2]=1;
                first=GetLocalizedString(0x31B7);second=GetLocalizedString(0xa21);
                settings_store_four(first,0,second,1);menu_set_size_limits(0x40,0);game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK,10,0,0);
            } else if(!flag_is_byte_set() && !g_subtitle_history[0x3c/2] && !g_tutorial_flag_first[0]) subtitle_request_voice_line(0x9ae,5);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_10) && !g_tutorial_flag_second[0] && !g_subtitle_state_l00.active && g_subtitle_state_l00.unk_024==-1 && !g_subtitle_history[0x78/2]) subtitle_request_voice_line(0x9b3,10);
        break;
    }
    g_hero.moby->unk_7E|=1;
    { Moby *scan_moby; for(scan_moby=g_moby_list_head_l00;scan_moby;scan_moby=scan_moby->next) if(scan_moby->oclass==0xac1) scan_moby->unk_7E|=1; }
    if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_18) || IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_1C)) g_hero.vent_updraft=1;
    else g_hero.vent_updraft=0;
}
