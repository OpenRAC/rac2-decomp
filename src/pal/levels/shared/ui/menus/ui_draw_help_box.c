#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void hud_draw_help_box_l00(int);

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void module_l00_call_handler_2_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        hud_draw_help_box_l00(&ui->hud);
}

extern void hud_draw(int);

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void ui_draw_hud_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        hud_draw(&ui->hud);
}

extern void choice_list_draw_pal(int);

/* ui_draw_choice_list_l00_pal, the PAL copy of ui_draw_choice_list_l00: the same C, where the offset becomes 0x39160 and the handler choice_list_draw_pal. */
void ui_draw_choice_list_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        choice_list_draw_pal(&ui->choice_list);
}

extern int choice_list_update_pal(int, int);

/* ui_update_choice_list_l00_pal, the PAL copy of ui_update_choice_list_l00: the same C, where the offset becomes 0x39160 and the handler choice_list_update_pal. */
int ui_update_choice_list_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return choice_list_update_pal(&ui->choice_list, argument);
    return 0;
}
