#include "common.h"
#include "game/render.h"

/* gfx_refresh_engine_and_view_pal, the PAL copy of gfx_refresh_engine_and_view: the same C without the last call. */
extern void gfx_init_view_context_pal(void);

void gfx_refresh_engine_and_view_pal(void) {
    gfx_append_draw_list_header();
    gfx_init_view_context_pal();
}
