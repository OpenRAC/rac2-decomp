#include "names.h"
/* func_L08_002BE8E8: the level 8 copy of the hero trigger reset (func_L18_002CA350 in
 * src/levels/18_damosel/hero_reset_mode_flags.c is the level 18 copy). As there, the two arms on
 * the busy field at +0x340 are one in retail: jump2 cross-jumps them, the branch goes and its
 * load stays as the dead lw, which also ends the extended block, so later blocks rebuild the
 * hero address (docs/contributing/matching-blockers.md, "jump2 cross-jumps two arms that end the same").
 * The rebase of `h` before the 0x1494 store is retail's address rebuild there.
 */
#include "common.h"
#include "structs/hero.h"

extern u8 g_hero_input_enabled __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern void FastMemZero16(void *, s32);
extern float math_fabs(float);
extern s32 hero_l08_set_move_state(s32, s32);

/* Clears the hero's 16-byte trigger block at +0x1490 but keeps the current action code and the
   byte at +0x149D, sets the flags that action calls for, then switches the hero to the matching
   move state (0x7C, 0x78, 0x65 or 0x74) when the height and speed tests pass. */
void hero_refresh_action_triggers(void)
{
    Hero *hero = &g_hero;
    s16 action = hero->ground_type;
    u8 saved_149d = hero->ground_sound_class;

    FastMemZero16(&hero->ground_type, 16);
    hero->ground_type = action;
    hero->ground_sound_class = saved_149d;
    hero->wading = 0;
    hero->magnet_mode = 0;
    if (hero->tilt_disabled)
        return;
    if (hero->grounded_frames != 0) {
        if (action == -1)
            return;
    } else {
        if (action == -1)
            return;
    }
    {
        if (action == GROUND_MAGNET) {
            Hero *hero_state = &g_hero;
            if (hero_state->grab_lockout == 0 && (hero_state->frames_off_ground == 0 || hero_state->ground_distance < 2.5f)) {
                hero_state->on_magnet_ground = 1;
                if (hero_state->vehicle_mode == HERO_AS_RATCHET && g_hero_input_enabled != 0)
                    hero_state->magnet_mode = 1;
            }
        }
        if (action == GROUND_SHALLOW_WATER) {
            Hero *hero_base = &g_hero;
            hero_base->in_water = 1;
            hero_base->water_depth = 0.2f;
            hero_base->water_surface_z = hero_base->ground_z + 0.2f;
        }
        if (action == GROUND_WATER) {
            float height_above;
            Hero *hero_base = &g_hero;
            height_above = hero_base->water_surface_z - hero_base->ground_z;
            hero_base->water_depth = height_above;
            if (height_above < 0.85f && height_above > 0.25f)
                hero_base->wading = 1;
            hero_base = &g_hero;
            hero_base->in_water = 1;
        }
        if (action == GROUND_QUICKSAND) {
            Hero *hero_base = &g_hero;
            hero_base->on_quicksand = 1;
        }
        if (action == GROUND_DEADLY) {
            Hero *hero_base = &g_hero;
            hero_base->on_deadly_ground = 1;
        }
        if (action == GROUND_ICE) {
            Hero *hero_base = &g_hero;
            hero_base->on_ice_ground = 1;
        }
        if (action == GROUND_ICE_WATER) {
            Hero *hero_base = &g_hero;
            hero_base->on_ice_water = 1;
        }
        if (action == GROUND_SLIPPERY) {
            Hero *hero_base = &g_hero;
            hero_base->on_slip_ground = 1;
        }
        if (action == GROUND_SLIPPERY_NO_LEDGE) {
            Hero *hero_base = &g_hero;
            hero_base->on_slip_ground = 1;
        }
    }

    if ((char)g_hero.on_ice_water && g_hero.state.current != HERO_STATE_FREEZE_IN_WATER &&
        math_fabs(g_hero.water_surface_z - (g_hero.motion.pos[2] + 0.25f)) < 1.0f &&
        g_hero.water_surface_z - g_hero.motion.pos[2] > 0.0f &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        hero_l08_set_move_state(HERO_STATE_FREEZE_IN_WATER, 1);
    } else if ((char)g_hero.on_quicksand && g_hero.state.current != HERO_STATE_QUICKSAND_STUCK &&
        g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        math_fabs(g_hero.sink_surface_z - (g_hero.motion.pos[2] + 0.25f)) < 1.0f &&
        g_hero.sink_surface_z - g_hero.motion.pos[2] > 0.0f &&
        (g_hero.state.current != HERO_STATE_QUICKSAND_JUMP || (char)g_hero.past_jump_apex) &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (!g_hero.health.hp)
            hero_l08_set_move_state(HERO_STATE_DEADLY_GROUND_SINK, 1);
        else
            hero_l08_set_move_state(HERO_STATE_QUICKSAND_STUCK, 1);
    } else if ((char)g_hero.on_deadly_ground && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        g_hero.state.current != HERO_STATE_FATAL_FALL &&
        math_fabs(g_hero.sink_surface_z - (g_hero.motion.pos[2] + 0.25f)) < 1.0f &&
        g_hero.sink_surface_z - g_hero.motion.pos[2] > 0.0f &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (g_current_map_index == 13)
            hero_l08_set_move_state(HERO_STATE_FATAL_FALL, 1);
        else
            hero_l08_set_move_state(HERO_STATE_DEADLY_GROUND_SINK, 1);
    }
}
