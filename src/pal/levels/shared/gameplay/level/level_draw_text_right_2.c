#include "common.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int);
extern void module_l00_call_handler_13_pal(void);
extern int ref_PAL_L00_0034ADE4_00 __attribute__((sda));
extern int ref_PAL_L00_0034ADE4_01[] __attribute__((sda));

/* level_l00_draw_text_right_2_pal, the PAL copy of special_page_draw: the same C, where the
 * text position comes from two PAL words in place of 0x1A5 and the scaled 256,
 * the string id becomes 0xB60, and the draw call is text_draw_right_aligned_small. Retail reads
 * the first word through $gp and the second through lui, hence the two
 * declaration forms, as in weapons_page_draw_pal. */
int level_l00_draw_text_right_2_pal(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_13_pal();
    text_draw_right_aligned_small(ref_PAL_L00_0034ADE4_00, ref_PAL_L00_0034ADE4_01[0], 0x80F0F0F0ULL,
                  (u8 *)GetLocalizedString(0xB60), -1);
    DoGifPaging();
    return 0;
}
