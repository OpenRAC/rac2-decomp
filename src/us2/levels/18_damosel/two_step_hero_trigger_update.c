#include "common.h"
#include "units.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "pvars/two.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "pvars/damosel_robot.h"
#include "game/hero.h"

extern u16 g_two_step_trigger_flag;
extern u8 g_map_overlay_flag[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern u32 g_two_step_trigger_step[] __attribute__((sda));


/* Fills the record with the requested fields and derived coordinates. */
/* Watches the hero in two steps, first for one action and then for another, and then triggers an event with a sound. */
void two_step_hero_trigger_update_us2(Moby *moby) {
    TwoVars *vars;
    u32 step;
    u8 state_byte;

    vars = moby->pvars;
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        vars->timer = 0x28;
        vars->unk_0C = 0;
        moby->state = 1;
    }
    if (g_two_step_trigger_flag == 0) {
        if (g_map_overlay_flag[0] != 0) {
            if (FastDecTimer((s16 *)&vars->timer) != 0)
                subtitle_request_voice_line_us2(0xA27, 0x7E);
        }
    }
    state_byte = moby->state;
    if (state_byte != 1)
        return;
    step = vars->substate;
    switch (step) {
    case 0: {
        u8 *hero = &g_hero.motion;
        if (IsPointInCuboid(hero, vars->cuboid_index_00) != 0) {
            if (*(u32 *)(hero + 0x221C) == 15)
                vars->substate = state_byte;
        }
        break;
    }
    case 1: {
        Hero *hero = &g_hero;
        if ((u32)hero->state.current == HERO_STATE_GRIND_HURT) {
            vars->substate = 0;
        } else if (IsPointInCuboid(hero->motion.pos, vars->cuboid_index_04) != 0) {
            if (g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] == 0) {
                g_item_enabled_flags[ITEM_ARMOR_MAGNETIZER] = step;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index_us2(0x1233, -1);
                g_two_step_trigger_step[0] = step;
            }
        }
        break;
    }
    }
    return;
}

