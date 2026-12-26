#include "common.h"
#include "enums/level.h"
#include "pvars/taxi.h"
#include "structs/moby.h"
#include "game/gameplay.h"

extern int g_current_map_index;

/* Picks the message to show for an event (0 to 4), depending on the current level and a value in the moby data. */
void hud_show_event_notice(Moby *moby, unsigned event) {
    TaxiVars *vars=moby->pvars;
    switch(event) {
    case 0:
        if(g_current_map_index==LEVEL_BOLDAN) {
            if(!vars->line_index) TryClaimNotice(8,0x27E4,1);
            else TryClaimNotice(8,0x2793,1);
        } else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,0x27E7,1);
            else TryClaimNotice(8,0x2793,1);
        } else TryClaimNotice(8,0x2793,1);
        break;
    case 1:
        if(g_current_map_index==LEVEL_DOBBO) TryClaimNotice(8,0x27CA,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,0x27E7,1);
            else TryClaimNotice(8,0x27FD,1);
        } else if(g_current_map_index==LEVEL_TODANO) TryClaimNotice(8,0x279C,1);
        else if(g_current_map_index==LEVEL_BOLDAN) {
            if(!vars->line_index) TryClaimNotice(8,0x2793,1);
            else TryClaimNotice(8,0x27E5,1);
        } else if(g_current_map_index!=LEVEL_JOBA) TryClaimNotice(8,0x27BA,1);
        else {
            if(vars->line_index) TryClaimNotice(8,0x27C2,1);
            else TryClaimNotice(8,0x27C3,1);
        }
        break;
    case 2:
        if(g_current_map_index==LEVEL_JOBA) TryClaimNotice(8,0x2793,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,0x2793,1);
            else TryClaimNotice(8,0x27E7,1);
        }
        break;
    case 3:
        if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!vars->line_index) TryClaimNotice(8,0x27E7,1);
            else TryClaimNotice(8,0x2793,1);
        }
        break;
    case 4:
        if(g_current_map_index==LEVEL_DAMOSEL && vars->line_index==1) TryClaimNotice(8,0x27E7,1);
        break;
    default:
        TryClaimNotice(8,0x2793,1);
        break;
    }
}
