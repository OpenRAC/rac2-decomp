#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/protopet.h"
extern s32 FloatToInt(float);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void moby_set_state(u8 *, s32, s32);
extern void protopet_reset_to_idle(u8 *);
extern s32 moby_set_table_entry_byte(u8 *, s32, s32);
extern u8 *g_moby_l18_table MACRO_ADDR;
typedef struct {
    u8 reserved00[0x20];
    float animation;
    s16 mode;
    u8 reserved26[2];
    u8 kind, ready;
    u8 reserved2A[6];
    float blend;
    u8 reserved34[0x14];
    u8 duration;
    u8 reserved49;
    u8 speed;
    u8 reserved4B[0x15];
    u8 type;
    u8 reserved61[0x1F];
    float strength, secondary;
    u8 reserved88[4];
    float decay;
    u8 reserved90[8];
    s32 count;
    u8 reserved9C[0x30];
    s32 configuration;
} InitializationFields;

/* Sets up a new Protopet: its timings, speeds, sizes and starting animation. */
void protopet_init_pal(Moby *object)
{
    ProtopetVars *state = object->pvars;
    s16 mode;
    s32 configuration;
    InitializationFields *settings = (InitializationFields *)state;
    settings->duration = FloatToInt(15.0f);
    settings->speed = FloatToInt(6.0f);
    configuration = state->configuration;
    settings->type = 17;
    settings->ready = 1;
    settings->count = 3;
    settings->strength = 0.49000000953674316f;
    settings->secondary = 0.49000000953674316f;
    settings->configuration = configuration;
    settings->decay = 0.4f;
    if (settings->mode == 0) {
        settings->mode = 16;
        settings->animation = 16.0f;
    }
    settings->kind = 3;
    settings->blend = 0.5f;
    state->info.morph = 1;
    state->move.arrive_distance = 1.4f;
    state->move.clearance = 0.2f;
    state->move.radius = 0.4f;
    state->move.gravity = 0.008f;
    state->move.max_step_up = 2.0f;
    state->move.max_step_down = 5.0f;
    state->move.max_slope = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.005026549f, 0.25132746f);
    if (state->configuration != -1) state->move.area_path = state->configuration;
    state->full_scale = object->scale;
    if (state->linked_moby != -1) state->linked_pet = g_moby_l18_table + (state->linked_moby << 8);
    object->collision = object->pclass->collision;
    moby_set_state(object, 6, 2);
    mode = state->mode;
    if (mode == 14) {
        if (state->route_26C != -1) moby_set_state(object, 14, 2);
    } else if (mode == 1) protopet_reset_to_idle(object);
    else if (mode == 2) moby_set_state(object, 2, 0);
    qcopy(state->home, object->position);
    qcopy(state->home_rotation, object->rot);
    moby_set_table_entry_byte(object, 0, 3);
}


extern void *moby_get_hit(void *, u32, s32);
extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void group_update_members(u8 *);
extern void protopet_end_action(u8 *, s32);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern s32 point_in_path_xy_by_id(s32, s32, s32);
extern s32 weapon_select_aim_target(u8 *, s32, void *, s32, float, float);
extern void protopet_set_ready_flag(u8 *);

/* Checks if the Protopet was hit or lost its target, and switches its state when needed. */
void protopet_check_hit_target_pal(Moby *object)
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
    if (contact && *(s16 *)(contact + 0xAA) == 0xF59 /* moby class 3929 */) {
        SetDeathBits_pal(object, 0, 1);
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



