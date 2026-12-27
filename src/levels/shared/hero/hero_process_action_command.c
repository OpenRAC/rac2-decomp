#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/hero.h"
#include "enums/hero_anim.h"


extern int g_current_map_index __attribute__((sda));
extern int g_arena_active_l11 __attribute__((sda));
extern u8 g_has_gravity_boots __attribute__((sda));

/* Hand-adapted from hero_process_input_command. */
/* Reads the newest button command and sets the hero action flags, then starts a new hero move if one is allowed. */
void hero_process_action_command(void)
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
        if (!g_hero.vehicle_mode && g_has_gravity_boots) g_hero.magnet_mode = 1;
    }
    if (command == GROUND_SHALLOW_WATER) {
        g_hero.in_water = 1;
        g_hero.water_depth = 0.2f;
        g_hero.water_surface_z = g_hero.ground_z + 0.2f;
    }
    if (command == GROUND_WATER) {
        float d = g_hero.water_surface_z - g_hero.ground_z;

        g_hero.water_depth = d;
        if (d < 0.85f && 0.25f < d) g_hero.wading = 1;
        g_hero.in_water = 1;
    }
    if (command == GROUND_QUICKSAND) g_hero.on_quicksand = 1;
    if (command == GROUND_DEADLY) g_hero.on_deadly_ground = 1;
    if (command == GROUND_SLIDE) g_hero.on_slide_ground = 1;
    if (command == GROUND_ICE) g_hero.on_ice_ground = 1;
    if (command == GROUND_ICE_WATER) g_hero.on_ice_water = 1;
    if (command == GROUND_BURNING) g_hero.on_burning_ground = 1;
    if (command == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (command == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_slide_ground && active && g_hero.state.control_mode != HERO_MODE_SLIDE && g_hero.state.control_mode != HERO_MODE_DYING &&
        g_hero.state.control_mode != HERO_MODE_HURT) {
        hero_set_move_state_l00(HERO_STATE_SLIDE, 1);
        return;
    }
    if (g_hero.on_burning_ground) {
        if (active && g_hero.vehicle_mode == HERO_AS_CLANK && g_hero.state.current != HERO_STATE_CLANK_BURN_DEATH) {
            hero_set_move_state_l00(HERO_STATE_CLANK_BURN_DEATH,1); return;
        }
        if (g_hero.on_burning_ground && active &&
            (g_hero.state.current != HERO_STATE_BURN_JUMP || g_hero.past_jump_apex)) {
            if (g_hero.health.hp) { hero_set_move_state_l00(HERO_STATE_BURN_JUMP,1); return; }
            if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_arena_active_l11) { hero_set_move_state_l00(HERO_STATE_ELECTRIC_DEATH,1); return; }
            if ((int)g_hero.moby->pclass->seqs[HERO_ANIM_QUICKSAND]) { hero_set_move_state_l00(HERO_STATE_BURN_DEATH,1); return; }
            hero_set_move_state_l00(HERO_STATE_DYING,1); return;
        }
    }
    if (g_hero.on_ice_water && g_hero.state.current != HERO_STATE_FREEZE_IN_WATER &&
        math_fabs(g_hero.water_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.water_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        hero_set_move_state_l00(HERO_STATE_FREEZE_IN_WATER,1); return;
    }
    if (g_hero.on_quicksand && g_hero.state.current != HERO_STATE_QUICKSAND_STUCK && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.state.current != HERO_STATE_QUICKSAND_JUMP || g_hero.past_jump_apex) &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (!g_hero.health.hp) { hero_set_move_state_l00(HERO_STATE_DEADLY_GROUND_SINK,1); return; }
        hero_set_move_state_l00(HERO_STATE_QUICKSAND_STUCK,1); return;
    }
    if (!g_hero.on_deadly_ground || g_hero.state.current == HERO_STATE_DEADLY_GROUND_SINK || g_hero.state.current == HERO_STATE_FATAL_FALL) return;
    if (!(math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f)) return;
    if (!(g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f)) return;
    if (!(g_hero.motion.displacement[2] < 0.0f) && g_hero.state.current != HERO_STATE_CHARGE_BOOTS) return;
    if (g_current_map_index == LEVEL_BOLDAN) {
        hero_set_move_state_l00(HERO_STATE_FATAL_FALL, 1);
        return;
    }
    hero_set_move_state_l00(HERO_STATE_DEADLY_GROUND_SINK, 1);
}
