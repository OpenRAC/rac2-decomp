#include "common.h"
#include "game/render.h"

extern void gfx_init_view_context_us2(void);

/* gfx_refresh_engine_and_view_us2, the v2.00 copy of gfx_refresh_engine_and_view: the same C with one call fewer. */
void gfx_refresh_engine_and_view_us2(void) {
    gfx_append_draw_list_header();
    gfx_init_view_context_us2();
}
