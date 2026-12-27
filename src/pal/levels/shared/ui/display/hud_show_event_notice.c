#include "common.h"
#include "enums/text_id_pal.h"
#include "game/gameplay.h"

#include "enums/level.h"
#include "pvars/taxi.h"
#include "structs/moby.h"

extern int g_current_map_index;

/* Picks the message to show for an event (0 to 4), depending on the current level and a value in the moby data. */
void hud_show_event_notice_pal(Moby *moby, unsigned event) {
    TaxiVars *vars=moby->pvars;
    switch(event) {
    case 0:
        if(g_current_map_index==LEVEL_BOLDAN) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_GO_TO_HYPER_EXPRESSWAY_ENTRANCE,1);
            else TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        } else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_VISIT_THE_DOWNTOWN_BANK,1);
            else TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        } else TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        break;
    case 1:
        if(g_current_map_index==LEVEL_DOBBO) TryClaimNotice(8,TEXT_RETURN_TO_GIANT_CLANK_LAUNCH_PAD,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_VISIT_THE_DOWNTOWN_BANK,1);
            else TryClaimNotice(8,TEXT_RETURN_TO_PARK_DOME,1);
        } else if(g_current_map_index==LEVEL_TODANO) TryClaimNotice(8,TEXT_RETURN_TO_DAM_OBSERVATION_DECK,1);
        else if(g_current_map_index==LEVEL_BOLDAN) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
            else TryClaimNotice(8,TEXT_GO_TO_ARMOR_VENDOR,1);
        } else if(g_current_map_index!=LEVEL_JOBA) TryClaimNotice(8,TEXT_RETURN_TO_THE_FACTORY,1);
        else {
            if(vars->line_index) TryClaimNotice(8,TEXT_RETURN_TO_ARENA,1);
            else TryClaimNotice(8,TEXT_RETURN_TO_LEVITATOR_VENDOR,1);
        }
        break;
    case 2:
        if(g_current_map_index==LEVEL_JOBA) TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
            else TryClaimNotice(8,TEXT_VISIT_THE_DOWNTOWN_BANK,1);
        }
        break;
    case 3:
        if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,TEXT_VISIT_THE_DOWNTOWN_BANK,1);
            else TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        }
        break;
    case 4:
        if(g_current_map_index==LEVEL_DAMOSEL && vars->line_index==1) TryClaimNotice(8,TEXT_VISIT_THE_DOWNTOWN_BANK,1);
        break;
    default:
        TryClaimNotice(8,TEXT_RETURN_TO_SHIP,1);
        break;
    }
}
