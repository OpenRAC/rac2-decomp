#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
extern void protopet_reset_to_idle(u8 *);
extern Moby *g_moby_pool_start_l18 MACRO_ADDR;

/* Sets up a new Protopet: its timings, speeds, sizes and starting animation. */
void protopet_init_pal(Moby *object)
{
    ProtopetVars *state = object->pvars;
    s16 mode;
    s32 configuration;
    ProtopetVars *settings = state;
    settings->info.look_range = FloatToInt(15.0f);
    settings->info.look_height = FloatToInt(6.0f);
    configuration = state->configuration;
    settings->reaction.state = 17;
    settings->info.is_living = 1;
    settings->reaction.behavior = 3;
    settings->reaction.radius = 0.49f;
    settings->reaction.height = 0.49f;
    settings->reaction.area_path = configuration;
    settings->reaction.bounce = 0.4f;
    if (settings->info.max_health == 0) {
        settings->info.max_health = 16;
        settings->info.health = 16.0f;
    }
    settings->info.weight = 3;
    settings->info.aim_height = 0.5f;
    state->info.morph = 1;
    state->move.arrive_distance = 1.4f;
    state->move.clearance = 0.2f;
    state->move.radius = 0.4f;
    state->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
    state->move.max_step_up = 2.0f;
    state->move.max_step_down = 5.0f;
    state->move.max_slope = DEG(90);
    moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
    if (state->configuration != -1) state->move.area_path = state->configuration;
    state->full_scale = object->scale;
    if (state->linked_moby != -1) state->linked_pet = &g_moby_pool_start_l18[state->linked_moby];
    object->collision = object->pclass->collision;
    moby_set_state(object, PROTOPET_STANDS, 2);
    mode = state->mode;
    if (mode == 14) {
        if (state->route_26C != -1) moby_set_state(object, PROTOPET_FOLLOWS_PATH, 2);
    } else if (mode == 1) protopet_reset_to_idle(object);
    else if (mode == 2) moby_set_state(object, PROTOPET_WAITS_FOR_LAUNCH, 0);
    qcopy(state->home, object->position);
    qcopy(state->home_rotation, object->rot);
    moby_set_table_entry_byte(object, 0, 3);
}


extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern s32 weapon_select_aim_target(u8 *, s32, void *, s32, float, float);

/* Checks if the Protopet was hit or lost its target, and switches its state when needed. */
void protopet_check_hit_target_pal(Moby *object)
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
    if (moby_apply_damage_to_object_pal(object, &state->reaction.fade.timer, 0)) {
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
        SetDeathBits_pal(object, 0, 1);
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
    state->sees_target = weapon_select_aim_target(object, state->aim_target, 0, 0, state->range, 0.0f);
    if (state->linked_pet) protopet_set_ready_flag(state->linked_pet);
    if (g_hero.state.current == HERO_STATE_STAND_STILL && (u32)(object->state - 9) < 4) moby_set_state(object, PROTOPET_STANDS, -1);
}
