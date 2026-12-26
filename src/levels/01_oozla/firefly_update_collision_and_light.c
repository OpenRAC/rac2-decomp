#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FireflyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xA8];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 pad_D0[0x132];
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ u8 pad_208[0x24];
    /* 0x22C */ f32 range;
    /* 0x230 */ u8 pad_230[0x1C];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ u8 pad_250[0x8];
    /* 0x258 */ s32 timer_258;
    /* 0x25C */ s32 timer_25C;
    /* 0x260 */ u8 pad_260[0x2C];
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ void *unk_290;
    /* 0x294 */ u8 pad_294[0x8];
    /* 0x29C */ s32 unk_29C;
} FireflyVars;

extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern void moby_update_floor_and_ceiling_heights(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_release_attack_slot(void *), moby_trigger_linked_groups(void *), moby_free_glow_light(void *);
extern int fast_bsphere_check(void *, float);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern u8 g_dynamic_light_table[];
/* Integer and FP arguments retain their independent EE register order. */
extern u8 *CreateAttachedType57Effect(float, void *, unsigned int, int);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);

/* Per-frame upkeep for the Mutant Firefly: handles hits, its glow light, glow effect and the timers that change its speed. */
void firefly_update_collision_and_light(Moby *moby)
{
    FireflyVars *vars = moby->pvars;
    u8 *effect, *entry;
    float sphere[4] __attribute__((aligned(16)));
    float effect_position[4] __attribute__((aligned(16)));
    float *object_position;
    int contact, active;
    weapon_select_aim_target(moby, vars->unk_29C, 0, 0, vars->range, 0.0f);
    moby_update_floor_and_ceiling_heights(moby);
    moby->scale = moby->pclass->scale * 1.25f;
    contact = moby_apply_damage_to_object(moby, (u8 *)vars + 0x50, 0);
    if (contact) {
        if (vars->unk_20 <= 0.0f) vars->unk_CC = -1;
        moby_release_attack_slot(moby);
        moby_trigger_linked_groups(moby);
        effect = vars->unk_290;
        if (effect && effect + 0x20 && effect[0] == 0x57) {
            *(int *)(effect + 0x20) = 0;
            vars->unk_290 = 0;
        }
    }
    object_position = moby->position;
    qcopy(sphere, object_position);
    active = moby->in_view;
    sphere[3] = 4.0f;
    if ((active || fast_bsphere_check(sphere, (float)moby->draw_dist) != -1)
        && (unsigned int)(moby->state - 2) < 7) {
        if (vars->unk_202 == -1) {
            qcopy(effect_position, object_position);
            effect_position[2] += 1.0f;
            vars->unk_204 = 0.01f;
            vars->unk_202 = part_l00_alloc_effect_slot_2(effect_position, 4.0f, 0.0f, 0.01f, 0.008999999612569809f, 0.003000000026077032f);
        } else {
            vars->unk_204 += 0.01f;
            if (vars->unk_204 > 1.0f) vars->unk_204 = 1.0f;
            entry = g_dynamic_light_table + vars->unk_202 * 32;
            *(float *)(entry + 0) = vars->unk_204;
            *(float *)(entry + 4) = vars->unk_204 * 0.9f;
            *(float *)(entry + 8) = vars->unk_204 * 0.3f;
            *(float *)(entry + 0x10) = moby->position[0];
            *(float *)(entry + 0x14) = moby->position[1];
            *(float *)(entry + 0x18) = moby->position[2] + 1.0f;
        }
        if (vars->unk_290 == 0)
            vars->unk_290 = CreateAttachedType57Effect(210000.0f, moby, 0x40105070, -1);
    } else {
        effect = vars->unk_290;
        if (effect && effect[0] == 0x57 && effect + 0x20) {
            *(int *)(effect + 0x20) = 0;
            vars->unk_290 = 0;
        }
        if (vars->unk_202 != -1) moby_free_glow_light(moby);
    }
    if (moby->state >= 6 && fast_dec_word_timer((int *)&vars->timer_258)) {
        if (vars->unk_24C > 0.5f) vars->unk_24C = math_random_float_range(0.0f, 0.4f);
        else vars->unk_24C = math_random_float_range(0.6f, 1.0f);
        vars->timer_258 = math_random_int_range(45, 150);
    }
    if (moby->state == 8) vars->unk_28C = 1.0f;
    else if (moby->state >= 6 && fast_dec_word_timer((int *)&vars->timer_25C)) {
        if (vars->unk_28C > -1.75f) vars->unk_28C = math_random_float_range(0.5f, 1.1f);
        else vars->unk_28C = math_random_float_range(1.6500000953674316f, 5.0f);
        vars->timer_25C = math_random_int_range(110, 60);
    }
}
