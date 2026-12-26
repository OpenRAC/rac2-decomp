#include "common.h"
#include "game/gameplay.h"

#include "enums/level.h"
#include "pvars/taxi.h"
#include "structs/moby.h"

extern int g_current_map_index;

/* Picks the notice text to show for a level event, depending on the current map (v2.00 copy). */
void hud_show_event_notice_us2(Moby *moby, unsigned event) {
    TaxiVars *state=moby->pvars;
    switch(event) {
    case 0:
        if(g_current_map_index==LEVEL_BOLDAN) {
            if(!state->line_index) TryClaimNotice(8,0x1336,1);
            else TryClaimNotice(8,0x12E5,1);
        } else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!state->line_index) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x12E5,1);
        } else TryClaimNotice(8,0x12E5,1);
        break;
    case 1:
        if(g_current_map_index==LEVEL_DOBBO) TryClaimNotice(8,0x131C,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!state->line_index) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x134F,1);
        } else if(g_current_map_index==LEVEL_TODANO) TryClaimNotice(8,0x12EE,1);
        else if(g_current_map_index==LEVEL_BOLDAN) {
            if(!state->line_index) TryClaimNotice(8,0x12E5,1);
            else TryClaimNotice(8,0x1337,1);
        } else if(g_current_map_index!=LEVEL_JOBA) TryClaimNotice(8,0x130C,1);
        else {
            if(state->line_index) TryClaimNotice(8,0x1314,1);
            else TryClaimNotice(8,0x1315,1);
        }
        break;
    case 2:
        if(g_current_map_index==LEVEL_JOBA) TryClaimNotice(8,0x12E5,1);
        else if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!state->line_index) TryClaimNotice(8,0x12E5,1);
            else TryClaimNotice(8,0x1339,1);
        }
        break;
    case 3:
        if(g_current_map_index==LEVEL_DAMOSEL) {
            if(!state->line_index) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x12E5,1);
        }
        break;
    case 4:
        if(g_current_map_index==LEVEL_DAMOSEL && state->line_index==1) TryClaimNotice(8,0x1339,1);
        break;
    default:
        TryClaimNotice(8,0x12E5,1);
        break;
    }
}
