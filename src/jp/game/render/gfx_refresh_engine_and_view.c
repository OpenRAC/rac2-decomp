#include "common.h"
#include "game/render.h"

extern void gfx_init_view_context_jp(void);

/* The Japanese copy of gfx_refresh_engine_and_view. */
void gfx_refresh_engine_and_view_jp(void) {
    gfx_append_draw_list_header();
    gfx_init_view_context_jp();
}
