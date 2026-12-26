#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"


extern int g_current_map_index __attribute__((sda));
extern u8 g_hero_input_enabled __attribute__((sda));
extern void FastMemZero16(void *, int);
extern float math_fabs(float);
extern int hero_l07_set_move_state(int, int);
typedef int Quadword __attribute__((mode(TI)));

/* Hand-adapted from func_L01_002ADDC8. */
/* Reads the newest button command and starts the matching hero action, such as an attack, a hover or a ledge grab. */
void hero_queue_action_from_input(void)
{
    short command = g_hero.ground_type;
    u8 saved = g_hero.ground_sound_class;
    int active;

    FastMemZero16((short *)&g_hero.ground_type, 16);
    g_hero.ground_type = command;
    g_hero.ground_sound_class = saved;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled) return;
    active = 0;
    if (g_hero.grounded_frames || (g_hero.state.current == HERO_STATE_CHARGE_BOOTS && g_hero.ground_distance < 0.4f)) active = 1;
    if (command == -1) return;
    if (command == GROUND_MAGNET && !g_hero.grab_lockout &&
        (!g_hero.frames_off_ground || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (!g_hero.vehicle_mode && g_hero_input_enabled) g_hero.magnet_mode = 1;
    }
    if (command == GROUND_QUICKSAND) g_hero.on_quicksand = 1;
    if (command == GROUND_DEADLY) g_hero.on_deadly_ground = 1;
    if (command == GROUND_SLIDE) g_hero.on_slide_ground = 1;
    if (command == GROUND_ICE_WATER) g_hero.on_ice_water = 1;
    if (command == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (command == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_slide_ground && active && g_hero.state.control_mode != HERO_MODE_SLIDE && g_hero.state.control_mode != HERO_MODE_DYING &&
        g_hero.state.control_mode != HERO_MODE_HURT) {
        hero_l07_set_move_state(HERO_STATE_SLIDE, 1);
        return;
    }
    if (g_hero.on_ice_water && g_hero.state.current != HERO_STATE_FREEZE_IN_WATER &&
        math_fabs(g_hero.water_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.water_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        hero_l07_set_move_state(HERO_STATE_FREEZE_IN_WATER,1); return;
    }
    if (g_hero.on_quicksand && g_hero.state.current != HERO_STATE_QUICKSAND_STUCK && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.state.current != HERO_STATE_QUICKSAND_JUMP || g_hero.past_jump_apex) &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (!g_hero.health.hp) { hero_l07_set_move_state(HERO_STATE_DEADLY_GROUND_SINK,1); return; }
        hero_l07_set_move_state(HERO_STATE_QUICKSAND_STUCK,1); return;
    }
    if (!g_hero.on_deadly_ground || g_hero.state.current == HERO_STATE_DEADLY_GROUND_SINK || g_hero.state.current == HERO_STATE_FATAL_FALL) return;
    if (!(math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f)) return;
    if (!(g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f)) return;
    if (!(g_hero.motion.displacement[2] < 0.0f) && g_hero.state.current != HERO_STATE_CHARGE_BOOTS) return;
    if (g_current_map_index == 13) {
        hero_l07_set_move_state(HERO_STATE_FATAL_FALL, 1);
        return;
    }
    hero_l07_set_move_state(HERO_STATE_DEADLY_GROUND_SINK, 1);
}
