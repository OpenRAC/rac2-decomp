#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_orbit_boss_part.h"
#include "structs/vector.h"

extern u8 *g_mothership_boss_moby __attribute__((sda));
extern u8 *D_L23_001B1484_2;
extern s32 g_enemy_charged_shot_moby __attribute__((sda));
extern s32 g_hero_charged_shot_moby __attribute__((sda));
extern s32 g_counter_effect_active __attribute__((sda));
extern s16 g_effect_sound_handle_a __attribute__((sda));
extern s16 g_effect_sound_handle_b __attribute__((sda));
extern s32 mothership_is_held(void);
extern s32 mothership_is_blast_timer_running(void);
extern s32 mothership_is_blast_cooling_down(void);
extern s32 g_hero_charge_sound_handle __attribute__((sda));
extern s32 g_enemy_charge_sound_handle __attribute__((sda));
extern s32 g_charged_shot_flag[4] __attribute__((sda));
extern s32 g_screen_effect[4] __attribute__((sda));
extern s32 g_boss_fight_timer;
extern s32 g_boss_fight_start_value __attribute__((sda));
extern s32 math_random_int_below(s32);
extern s32 g_charged_shot_color_a[3] __attribute__((sda));
extern s32 g_charged_shot_color_b[3] __attribute__((sda));
extern s32 g_hero_special_mode;
extern s16 gfx_add_point_light(VecQuad *, s32, float, float);
extern s32 snd_start_in_slot(s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void boss_part_handle_hit(u8 *);
extern float g_mothership_max_health __attribute__((sda));
extern s32 g_trail_ribbon_color_scale_a __attribute__((sda));
extern s32 g_trail_ribbon_color_scale_b __attribute__((sda));
extern s32 g_trail_ribbon_halo_value __attribute__((sda));

/* state 0 arms the draw distances and a 2000-tick timer and moves to state 1; state 1 copies the
   shared timer when it is set and moves to state 2; both then run the per-frame handler */
void boss_part_init_health_pal(Moby *moby) {
    DamoselOrbitBossPartVars *vars = moby->pvars;
    u8 state = moby->state;

    if (state == 0) {
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        moby->flags = moby->flags | MOBY_OWN_MATRIX;
        vars->info.health = 2000.0f;
        vars->info.max_health = 2000;
        moby->parts_left = 0x3FF;
        moby_set_state(moby, 1, 0);
        moby->flags = moby->flags | MOBY_TAKES_HITS;
    } else if (state == 1) {
        float t = g_mothership_max_health;

        if (t != 0.0f) {
            vars->info.health = t;
            vars->info.max_health = (s16)t;
        }
        moby_set_state(moby, 2, 0);
    }
    boss_part_handle_hit(moby);
}
