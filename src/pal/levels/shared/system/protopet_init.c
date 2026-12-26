#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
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
    u8 *state = object->pvars;
    s16 mode;
    s32 configuration;
    InitializationFields *settings = (InitializationFields *)state;
    settings->duration = FloatToInt(15.0f);
    settings->speed = FloatToInt(6.0f);
    configuration = *(s32 *)(state + 0x260);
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
    state[0x2E] = 1;
    *(float *)(state + 0x134) = 1.4f;
    *(float *)(state + 0x104) = 0.2f;
    *(float *)(state + 0x100) = 0.4f;
    *(float *)(state + 0x12C) = 0.008f;
    *(float *)(state + 0x108) = 2.0f;
    *(float *)(state + 0x10C) = 5.0f;
    *(float *)(state + 0x110) = 1.5707964897155762f;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.005026549f, 0.25132746f);
    if (*(s32 *)(state + 0x260) != -1) *(s32 *)(state + 0x13C) = *(s32 *)(state + 0x260);
    *(float *)(state + 0x268) = object->scale;
    if (*(s32 *)(state + 0x280) != -1) *(u8 **)(state + 0x258) = g_moby_l18_table + (*(s32 *)(state + 0x280) << 8);
    object->collision = *(s32 *)(object->pclass + 0x10);
    moby_set_state(object, 6, 2);
    mode = *(s16 *)(state + 0x296);
    if (mode == 14) {
        if (*(s32 *)(state + 0x26C) != -1) moby_set_state(object, 14, 2);
    } else if (mode == 1) protopet_reset_to_idle(object);
    else if (mode == 2) moby_set_state(object, 2, 0);
    qcopy((state + 0x210), object->position);
    qcopy((state + 0x220), object->rot);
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
extern s32 g_hero_current_state;

/* Checks if the Protopet was hit or lost its target, and switches its state when needed. */
void protopet_check_hit_target_pal(Moby *object)
{
    u8 *state = object->pvars;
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
    if (moby_apply_damage_to_object_pal(object, state + 0x50, 0)) {
        if (object->prev_state == 17 || object->prev_state == 8 || object->prev_state == 9 || object->prev_state == 16 || object->prev_state == 10 || object->prev_state == 7) object->prev_state = saved;
        if (object->prev_state != 14) group_update_members(object);
    }
    object->hit_slot = 255;
    if (object->position[2] < 90.0f || (*(float *)(state + 0x2A0) != -1.0f && object->position[2] < *(float *)(state + 0x2A0))) protopet_end_action(object, 0);
    if (state[0x2E] == 2) {
        protopet_end_action(object, 1);
        return;
    }
    contact = *(u8 **)(state + 0x188);
    if (contact && *(s16 *)(contact + 0xAA) == 0xF59 /* moby class 3929 */) {
        SetDeathBits_pal(object, 0, 1);
        goto stop;
    }
    mode = object->state;
    if (*(s32 *)(state + 0x180) > 300 && mode != 2) goto stop;
    if ((u8)mode >= 6 && *(s32 *)(state + 0x260) != -1 && !point_in_path_xy_by_id((s32)object->position, *(s32 *)(state + 0x260), 0)) {
stop:
        protopet_end_action(object, 0);
        return;
    }
    *(s32 *)(state + 0x248) = weapon_select_aim_target(object, *(s32 *)(state + 0x240), 0, 0, *(float *)(state + 0x244), 0.0f);
    if (*(u8 **)(state + 0x258)) protopet_set_ready_flag(*(u8 **)(state + 0x258));
    if (g_hero_current_state == 0x6F && (u32)(object->state - 9) < 4) moby_set_state(object, 6, -1);
}



