#include "common.h"
#include "structs/point_light.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern void moby_update_floor_and_ceiling_heights(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void moby_release_attack_slot(void *), moby_trigger_linked_groups(void *), moby_free_glow_light(void *);
extern PointLight g_point_lights_l01[];
extern u8 *CreateAttachedType57Effect(float, void *, unsigned int, int);

/* Per-frame upkeep for the Mutant Firefly: handles hits, its glow light, glow effect and the timers that change its speed (PAL: 50 Hz timings). */
void firefly_update_collision_and_light_pal(Moby *moby)
{
    u8 *state = moby->pvars, *effect;
    PointLight *entry;
    float sphere[4] __attribute__((aligned(16)));
    float effect_position[4] __attribute__((aligned(16)));
    float *object_position;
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
    object_position = moby->position;
    qcopy(sphere, object_position);
    active = moby->in_view;
    sphere[3] = 4.0f;
    if ((active || fast_bsphere_check(sphere, (float)moby->draw_dist) != -1)
        && (unsigned int)(moby->state - 2) < 7) {
        if (((MutantFireflyVars *)state)->glow_slot == -1) {
            qcopy(effect_position, object_position);
            effect_position[2] += 1.0f;
            ((MutantFireflyVars *)state)->glow_level = 0.012f;
            ((MutantFireflyVars *)state)->glow_slot = part_alloc_effect_slot_2_l00(effect_position, 4.0f, 0.0f, 0.012f, 0.010799999f, PAL_SPEED(0.003f));
        } else {
            ((MutantFireflyVars *)state)->glow_level += 0.012f;
            if (((MutantFireflyVars *)state)->glow_level > 1.0f) ((MutantFireflyVars *)state)->glow_level = 1.0f;
            entry = (unsigned char *)&g_point_lights_l01[((MutantFireflyVars *)state)->glow_slot];
            entry->red = ((MutantFireflyVars *)state)->glow_level;
            entry->green = ((MutantFireflyVars *)state)->glow_level * 0.9f;
            entry->blue = ((MutantFireflyVars *)state)->glow_level * 0.3f;
            entry->position[0] = moby->position[0];
            entry->position[1] = moby->position[1];
            entry->position[2] = moby->position[2] + 1.0f;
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
    if (moby->state >= FIREFLY_WANDERS && fast_dec_word_timer((int *)&((MutantFireflyVars *)state)->timer_258)) {
        if (((MutantFireflyVars *)state)->bob_height > 0.5f) ((MutantFireflyVars *)state)->bob_height = math_random_float_range(0.0f, 0.4f);
        else ((MutantFireflyVars *)state)->bob_height = math_random_float_range(0.6f, 1.0f);
        ((MutantFireflyVars *)state)->timer_258 = PAL_FRAMES(math_random_int_range(45, 150));
    }
    if (moby->state == FIREFLY_ATTACKS) ((MutantFireflyVars *)state)->fall_speed = 1.0f;
    else if (moby->state >= FIREFLY_WANDERS && fast_dec_word_timer((int *)&((MutantFireflyVars *)state)->timer_25C)) {
        if (((MutantFireflyVars *)state)->fall_speed > -1.75f) ((MutantFireflyVars *)state)->fall_speed = math_random_float_range(0.5f, 1.1f);
        else ((MutantFireflyVars *)state)->fall_speed = math_random_float_range(PER_SEC(99), 5.0f);
        ((MutantFireflyVars *)state)->timer_25C = PAL_FRAMES(math_random_int_range(110, 60));
    }
}
