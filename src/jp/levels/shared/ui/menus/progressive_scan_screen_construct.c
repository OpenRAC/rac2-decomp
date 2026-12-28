#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "structs/ui.h"

extern void *prompt_bar_construct_jp(void *);
extern unsigned long long option_list_construct(void *);

/* Destroys the page record and then its second sub-object; returns the object pointer. */
void *list_page_construct_l00_jp(UiListPage *object) {
    prompt_bar_construct_jp(&object->prompts.position);
    option_list_construct((u8 *)object + 0x2E0);
    return object;
}

/* Destroys the page record and initializes its second sub-object; returns the object pointer. */
void *menu_init_two_sub_objects_b_jp(char *object) {
    prompt_bar_construct_jp(object + 0x8);
    label_construct_l00(object + 0x2E0);
    return object;
}
