#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern void tab_screen_set_enabled(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern void *tab_screen_get_selected_value(void *);
extern UiState *g_ui[] __attribute__((sda));

int help_page_text_update_pal(void *object) { UiState *root=g_ui[0]; if (root != 0) { tab_screen_set_enabled(&root->tab_screen,1); *(void **)((char *)object+0x34)=tab_screen_get_selected_value(&g_ui[0]->tab_screen); } return 0; }

