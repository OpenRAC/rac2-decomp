#include "include_asm.h"

#include "common.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern void moby_update_floor_and_ceiling_heights(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void moby_release_attack_slot(void *), moby_trigger_linked_groups(void *), moby_free_glow_light(void *);
extern int fast_bsphere_check(void *, float);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern u8 g_dynamic_light_table[];
extern u8 *CreateAttachedType57Effect(float, void *, unsigned int, int);
extern int fast_dec_word_timer(int *);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);

/* Per-frame upkeep for the Mutant Firefly: handles hits, its glow light, glow effect and the timers that change its speed (PAL: 50 Hz timings). */
void firefly_update_collision_and_light_pal(Moby *moby)
{
    u8 *state = moby->pvars, *effect, *entry;
    float sphere[4] __attribute__((aligned(16)));
    float effect_position[4] __attribute__((aligned(16)));
    float *moby_position;
    int contact, active;
    weapon_select_aim_target(moby, ((MutantFireflyVars *)state)->aim_target, 0, 0, ((MutantFireflyVars *)state)->range, 0.0f);
    moby_update_floor_and_ceiling_heights(moby);
    moby->scale = moby->pclass->scale * 1.25f;
    contact = moby_apply_damage_to_object_pal(moby, &((MutantFireflyVars *)state)->reaction.fade.timer, 0);
    if (contact) {
        if (((MutantFireflyVars *)state)->info.health <= 0.0f) ((MutantFireflyVars *)state)->reaction.area_path = -1;
        moby_release_attack_slot(moby);
        moby_trigger_linked_groups(moby);
        effect = ((MutantFireflyVars *)state)->spark_effect;
        if (effect && effect + 0x20 && effect[0] == 0x57) {
            *(int *)(effect + 0x20) = 0;
            ((MutantFireflyVars *)state)->spark_effect = 0;
        }
    }
    moby_position = (float *)moby->position;
    qcopy(sphere, moby_position);
    active = moby->in_view;
    sphere[3] = 4.0f;
    if ((active || fast_bsphere_check(sphere, (float)moby->draw_dist) != -1)
        && (unsigned int)(moby->state - 2) < 7) {
        if (((MutantFireflyVars *)state)->glow_slot == -1) {
            qcopy(effect_position, moby_position);
            effect_position[2] += 1.0f;
            ((MutantFireflyVars *)state)->glow_level = 0.012f;
            ((MutantFireflyVars *)state)->glow_slot = part_l00_alloc_effect_slot_2(effect_position, 4.0f, 0.0f, 0.012f, 0.010799999f, 0.0036000002f);
        } else {
            ((MutantFireflyVars *)state)->glow_level += 0.012f;
            if (((MutantFireflyVars *)state)->glow_level > 1.0f) ((MutantFireflyVars *)state)->glow_level = 1.0f;
            entry = g_dynamic_light_table + ((MutantFireflyVars *)state)->glow_slot * 32;
            *(float *)(entry + 0) = ((MutantFireflyVars *)state)->glow_level;
            *(float *)(entry + 4) = ((MutantFireflyVars *)state)->glow_level * 0.9f;
            *(float *)(entry + 8) = ((MutantFireflyVars *)state)->glow_level * 0.3f;
            *(float *)(entry + 0x10) = moby->position[0];
            *(float *)(entry + 0x14) = moby->position[1];
            *(float *)(entry + 0x18) = moby->position[2] + 1.0f;
        }
        if (((MutantFireflyVars *)state)->spark_effect == 0)
            ((MutantFireflyVars *)state)->spark_effect = CreateAttachedType57Effect(210000.0f, moby, 0x40105070, -1);
    } else {
        effect = ((MutantFireflyVars *)state)->spark_effect;
        if (effect && effect[0] == 0x57 && effect + 0x20) {
            *(int *)(effect + 0x20) = 0;
            ((MutantFireflyVars *)state)->spark_effect = 0;
        }
        if (((MutantFireflyVars *)state)->glow_slot != -1) moby_free_glow_light(moby);
    }
    if (moby->state >= 6 && fast_dec_word_timer((int *)&((MutantFireflyVars *)state)->timer_258)) {
        if (((MutantFireflyVars *)state)->bob_height > 0.5f) ((MutantFireflyVars *)state)->bob_height = math_random_float_range(0.0f, 0.4f);
        else ((MutantFireflyVars *)state)->bob_height = math_random_float_range(0.6f, 1.0f);
        ((MutantFireflyVars *)state)->timer_258 = ((s32)(math_random_int_range(45, 150)) * 5 + 2) / 6;
    }
    if (moby->state == 8) ((MutantFireflyVars *)state)->fall_speed = 1.0f;
    else if (moby->state >= 6 && fast_dec_word_timer((int *)&((MutantFireflyVars *)state)->timer_25C)) {
        if (((MutantFireflyVars *)state)->fall_speed > -1.75f) ((MutantFireflyVars *)state)->fall_speed = math_random_float_range(0.5f, 1.1f);
        else ((MutantFireflyVars *)state)->fall_speed = math_random_float_range(1.6500000953674316f, 5.0f);
        ((MutantFireflyVars *)state)->timer_25C = ((s32)(math_random_int_range(110, 60)) * 5 + 2) / 6;
    }
}
