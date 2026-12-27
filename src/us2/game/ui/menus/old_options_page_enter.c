#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui[] __attribute__((sda));
extern float g_resident_list_page_records[];
extern void list_page_set_records_any(unsigned char *, float *);
extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));

/* Sets up the model preview helper object for the menu if the menu is open. (USA v2.00) */
int old_options_page_enter_us2(void)
{
    if (g_ui[0] != 0)
        list_page_set_records_any(&g_ui[0]->list_page, g_resident_list_page_records);
    return 0;
}
