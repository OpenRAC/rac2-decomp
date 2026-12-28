#include "common.h"
#include "structs/menu.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void pack_image_descriptor_kr(unsigned short *box, struct MenuScreen *screen);

/* Draws a menu text box: the box from the menu's own geometry (pack_image_descriptor), then per
   state (+0x50) either the -1 terminated list of text ids at +0x34, centred by the line
   count at +0x3C, flagging +0x54 when it ends 0x18 above the bottom, or the single text
   id at +0x34 (states 4, 11, 15, 19). */
extern void SetupGifPaging(long);

/* Draws a menu text box. Depending on the state at +0x50 it draws either the -1 terminated list
   of text ids at +0x34, setting +0x54 once the list ends above the bottom, or the single text id
   at +0x34. Returns 2. */
int text_timed_pages_draw_kr(MenuPagedLabel *text)
{
    short window[12];
    int ypos;
    int scroll_offset;
    int i;

    VU1_addGSregister(GS_REG_TEST, GS_DEPTH_ALWAYS);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    SetupGifPaging(0);
    pack_image_descriptor_kr(window, &text->label.screen);
    window[9] = 9;
    window[3] = text->label.screen.x + text->label.screen.width;
    window[0] = text->label.screen.y + 4;
    window[1] = text->label.screen.y + text->label.screen.height - 4;
    window[2] = text->label.screen.x;
    window[4] = text->label.screen.x + (text->label.screen.width >> 1);
    window[10] = 0;
    window[11] = 0;
    switch (text->kind) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
    case 14:
    case 16:
    case 17:
    case 18:
        scroll_offset = (text->label.scroll_offset >> 4) - 4;
        ypos = text->label.screen.y - scroll_offset;
        for (i = 0; ((int *)text->label.text_id)[i] != -1; i++) {
            window[5] = ypos;
            window[11] = (text->label.scroll_offset >> 4) & 0xF;
            text_draw_window_small(window, 0x80FFA888L, GetLocalizedString(((int *)text->label.text_id)[i]), -1);
            ypos += window[7];
            ypos += 10;
        }
        if (ypos + 0x18 < text->label.screen.y + text->label.screen.height)
            text->value = 1;
        break;
    case 4:
    case 11:
    case 15:
    case 19:
        window[5] = text->label.screen.y + 0x20;
        text_draw_window_small(window, 0x80FFA888L, GetLocalizedString(text->label.text_id), -1);
        break;
    case 0:
        break;
    }
    DoGifPaging();
    return 2;
}
