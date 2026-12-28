#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/save.h"
#include "globals/hero_moby_default.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"
#include "structs/disc_table.h"
#include "game/vehicles.h"

extern void gfx_render_frame_all_layers_jp(void);
extern void RenderFrame_jp(void);

extern short g_transition_mode;
extern int g_draw_enable_mask __attribute__((sda));

/* Draws the background of the transition screen for the current transition type. */
void transition_draw_background_jp(void)
{
    switch (g_transition_mode) {
    case 0:
    case 3:
        gfx_render_frame_all_layers_jp();
        break;
    case 1:
        g_draw_enable_mask = DRAW_GAME_SCENE;
        RenderFrame_jp();
        break;
    case 2:
        transition_render_scene();
        break;
    }
}
