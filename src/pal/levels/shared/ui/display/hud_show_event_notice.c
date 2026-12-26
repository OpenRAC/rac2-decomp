#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HudShowVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ s32 unk_100;
} HudShowVars;

extern int g_current_map_index;
extern int TryClaimNotice(int, int, int);

/* Picks the message to show for an event (0 to 4), depending on the current level and a value in the moby data. */
void hud_show_event_notice_pal(Moby *moby, unsigned event) {
    HudShowVars *vars=moby->pvars;
    switch(event) {
    case 0:
        if(g_current_map_index==13) {
            if(!vars->unk_100) TryClaimNotice(8,0x1336,1);
            else TryClaimNotice(8,0x12E5,1);
        } else if(g_current_map_index==18) {
            if(!vars->unk_100) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x12E5,1);
        } else TryClaimNotice(8,0x12E5,1);
        break;
    case 1:
        if(g_current_map_index==9) TryClaimNotice(8,0x131C,1);
        else if(g_current_map_index==18) {
            if(!vars->unk_100) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x134F,1);
        } else if(g_current_map_index==12) TryClaimNotice(8,0x12EE,1);
        else if(g_current_map_index==13) {
            if(!vars->unk_100) TryClaimNotice(8,0x12E5,1);
            else TryClaimNotice(8,0x1337,1);
        } else if(g_current_map_index!=11) TryClaimNotice(8,0x130C,1);
        else {
            if(vars->unk_100) TryClaimNotice(8,0x1314,1);
            else TryClaimNotice(8,0x1315,1);
        }
        break;
    case 2:
        if(g_current_map_index==11) TryClaimNotice(8,0x12E5,1);
        else if(g_current_map_index==18) {
            if(!vars->unk_100) TryClaimNotice(8,0x12E5,1);
            else TryClaimNotice(8,0x1339,1);
        }
        break;
    case 3:
        if(g_current_map_index==18) {
            if(!vars->unk_100) TryClaimNotice(8,0x1339,1);
            else TryClaimNotice(8,0x12E5,1);
        }
        break;
    case 4:
        if(g_current_map_index==18 && vars->unk_100==1) TryClaimNotice(8,0x1339,1);
        break;
    default:
        TryClaimNotice(8,0x12E5,1);
        break;
    }
}
