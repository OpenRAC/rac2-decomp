#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/moby.h"

extern void prompt_bar_draw_jp(void *);

extern void prompt_bar_draw_jp();
extern int map_page_frame_draw();
extern void label_draw_jp();
extern void planet_screen_draw_counters_jp();

/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
void info_panel_draw_jp(char *object)
{
    prompt_bar_draw_jp(object + 8);
    map_page_frame_draw(0);
    label_draw_jp(object + 792);
    label_draw_jp(object + 880);
    label_draw_jp(object + 968);
    icon_draw(object + 732);
    sprite_draw(object + 1056);
    label_draw_jp(object + 1576);
    label_draw_jp(object + 1488);
    planet_screen_draw_counters_jp(object);
}
