#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
extern s32 weapon_select_aim_target(u8 *, s32, float, float, void *, s32);
/* Checks if the Protopet was hit or lost its target, and switches its state when needed. */
void protopet_check_hit_target(Moby *object)
{
    ProtopetVars *state = object->pvars;
    u8 *contact;
    u8 saved;
    u64 mode;
    contact = moby_get_hit(object, 0x10000, 1);
    if (contact && *(u8 **)(contact + 0x20) && ((Moby *)(*(u8 **)(contact + 0x20)))->oclass == MOBY_CLASS_FIREBALL) {
        if (object->state < PROTOPET_STANDS || object->state == 19 || object->state == PROTOPET_IS_CAUGHT) return;
        moby_set_state(object, PROTOPET_IS_CAUGHT, -1);
        return;
    }
    saved = object->prev_state;
    if (moby_apply_damage_to_object(object, &state->reaction.fade.timer, 0)) {
        if (object->prev_state == 17 || object->prev_state == 8 || object->prev_state == 9 || object->prev_state == 16 || object->prev_state == 10 || object->prev_state == 7) object->prev_state = saved;
        if (object->prev_state != 14) group_update_members(object);
    }
    object->hit_slot = MOBY_NO_HIT;
    if (object->position[2] < 90.0f || (state->lowest_z != -1.0f && object->position[2] < state->lowest_z)) protopet_end_action(object, 0);
    if (state->info.morph == 2) {
        protopet_end_action(object, 1);
        return;
    }
    contact = (void *)state->move.ground_moby;
    if (contact && ((Moby *)contact)->oclass == MOBY_CLASS_EFFECT_RING) {
        SetDeathBits(object, 0, 1);
        protopet_end_action(object, 0);
        return;
    }
    mode = object->state;
    if (state->move.blocked_frames > 300 && mode != 2) goto stop;
    if ((u8)mode >= 6 && state->configuration != -1 && !point_in_path_xy_by_id(object->position, state->configuration, 0)) {
stop:
        protopet_end_action(object, 0);
        return;
    }
    state->sees_target = weapon_select_aim_target(object, state->aim_target, state->range, 0.0f, 0, 0);
    if (state->linked_pet) protopet_set_ready_flag(state->linked_pet);
    if (g_hero.state.current == HERO_STATE_STAND_STILL && (u32)(object->state - 9) < 4) moby_set_state(object, PROTOPET_STANDS, -1);
}
