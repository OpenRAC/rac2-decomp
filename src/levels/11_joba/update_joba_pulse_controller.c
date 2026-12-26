#include "common.h"
#include "pvars/joba_pulse.h"
#include "structs/moby.h"

extern int g_enemy_freeze_flag;
extern int g_pulse_last_value[] NOT_SDA __attribute__((sda));
extern int g_arena_progress_level[] NOT_SDA __attribute__((sda));
extern void moby_set_state(void *, int, int);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_draw_spinning_glow_sprites(char *);
/* Fades the object in and out by pulsing its colour value up and down, and counts its frames. It asks for a refresh whenever the level counter changes. */
void UpdateJobaPulseController(Moby *moby)
{
    JobaPulseVars *vars = moby->pvars;
    unsigned short frame_count;
    int fade;
    int old, current;

    if (g_enemy_freeze_flag != 0)
        return;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        vars->color = 0x1000000;
        vars->fade = 1;
        vars->fade_step = 1;
        break;
    case 1:
        if (moby->state_time >= 0x2D) {
            moby->state_time = 0;
            vars->fade_step = -vars->fade_step;
        }
        fade = vars->fade + vars->fade_step;
        old = g_pulse_last_value[0];
        current = g_arena_progress_level[0];
        vars->color = fade << 24;
        vars->fade = fade;
        if (old != current) {
            g_pulse_last_value[0] = current;
            gfx_add_draw_callback_first(gfx_draw_spinning_glow_sprites, moby);
        }
        break;
    }
    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE)
        moby->state_time = frame_count + 1;
}
