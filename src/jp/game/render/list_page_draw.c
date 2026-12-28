#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"

extern void prompt_bar_draw_jp(char *);
extern void menu_set_word_cc_jp(char *, int);
extern void option_list_draw_rows_jp(char *);
extern unsigned char g_language;
extern int g_list_page_field_table[2] __attribute__((sda));

/* Draws a list page: its prompt bar and the language dependent list widget. */
void list_page_draw_jp(UiListPage *object)
{
    UiOptionList *p;
    prompt_bar_draw_jp(&object->prompts);
    p = &object->list;
    menu_set_word_cc_jp(p, g_list_page_field_table[g_language]);
    option_list_draw_rows_jp(p);
}
