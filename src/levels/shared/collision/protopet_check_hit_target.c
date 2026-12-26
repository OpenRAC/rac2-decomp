#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
extern void *moby_get_hit(void *, u32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_apply_damage_to_object(void *, void *, s32);
extern void group_update_members(u8 *);
extern void protopet_end_action(u8 *, s32);
extern void SetDeathBits(u8 *, s32, s32);
extern s32 point_in_path_xy_by_id(s32, s32, s32);
extern s32 weapon_select_aim_target(u8 *, s32, void *, s32, float, float);
extern void protopet_set_ready_flag(u8 *);
/* Checks if the Protopet was hit or lost its target, and switches its state when needed. */
void protopet_check_hit_target(Moby *object)
{
    ProtopetVars *state = object->pvars;
    u8 *contact;
    u8 saved;
    u64 mode;
    contact = moby_get_hit(object, 0x10000, 1);
    if (contact && *(u8 **)(contact + 0x20) && *(s16 *)(*(u8 **)(contact + 0x20) + 0xAA) == 0xF9E /* moby class 3998 */) {
        if (object->state < 6 || object->state == 19 || object->state == 18) return;
        moby_set_state(object, 18, -1);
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
    if (contact && *(s16 *)(contact + 0xAA) == 0xF59 /* moby class 3929 */) {
        SetDeathBits(object, 0, 1);
        protopet_end_action(object, 0);
        return;
    }
    mode = object->state;
    if (state->move.blocked_frames > 300 && mode != 2) goto stop;
    if ((u8)mode >= 6 && state->configuration != -1 && !point_in_path_xy_by_id((s32)object->position, state->configuration, 0)) {
stop:
        protopet_end_action(object, 0);
        return;
    }
    state->sees_target = weapon_select_aim_target(object, state->aim_target, 0, 0, state->range, 0.0f);
    if (state->linked_pet) protopet_set_ready_flag(state->linked_pet);
    if (g_hero.state.current == HERO_STATE_STAND_STILL && (u32)(object->state - 9) < 4) moby_set_state(object, 6, -1);
}
