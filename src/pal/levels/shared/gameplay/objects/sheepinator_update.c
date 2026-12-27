/* sheepinator_update_pal, the PAL copy of sheepinator_update: the same C, with the 50 Hz values and the
 * PAL names of the release's own callees. The peak-level store repeats the 50 Hz scale: the second
 * division is CSEd into the first and only its divide-by-zero trap stays. */
#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/point_light.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/animation.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "enums/skill_point.h"

typedef struct {
    Vec4 position;
    Moby *target;
    float health, remaining;
    short timer, active;
    char pad20[0x24];
    int cooldown;
    float yaw, pitch;
    char beam[0x10];
} BeamContext;
extern UsageStat g_statistics_table[];
extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_sheepinator_weapon_index NOT_SDA;
extern int g_sheepinator_sound_l00 MACRO_ADDR;
extern int g_sheepinator_light_l00 MACRO_ADDR;
extern int g_sheepinator_light_timer_l00 MACRO_ADDR;
extern int g_sheepinator_beam_reset_l00 __attribute__((sda));
extern int D_L00_001B2A08_sda __attribute__((sda));
extern int D_L00_001B2A0C_sda __attribute__((sda));
extern int g_sheepinator_frame_counter __attribute__((sda));
extern float g_sheepinator_drain_rate_l00 __attribute__((sda));
extern float g_sheepinator_charge_ratio __attribute__((sda));
extern float g_sheepinator_beam_rates[2];
extern int g_sheepinator_beam_angles[2];
extern int D_L00_001AFFB0_sda __attribute__((sda));
extern int g_sheepinator_shot_counter[] __attribute__((sda));
extern unsigned char g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l00[] MACRO_ADDR;
extern PointLight g_point_lights_l00[];
extern CameraSystem g_camera_l00;
extern void anim_start_blended_pal(void *, int, int, int);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern s32 hero_set_move_state_l00_pal(int, int);
extern char *hero_find_aim_target_any(void *, void *, void *, void *);
extern void value_set_entry_by_index_pal(int, int);
extern void *sheep_spawn_from_object_pal(void *);
extern void lightning_beam_update_l00_pal(void *);
extern int gfx_add_point_light(float, void *, int, float);

void sheepinator_update_pal(Moby *owner)
{
    Vec4 direction;
    union {
        struct { Vec4 matrix[3], inverse[4]; } aim;
        struct { Vec4 offset, point; } light;
    } work;
    BeamContext *context = owner->pvars;
    int special;
    int allowed;
    Moby *target;
    TargetInfo *definition;
    char *weapon;
    int upgraded;
    float rate, scale;

    special = 0;
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) special = 1;
    if (!owner->state) {
        owner->state = 1;
        g_sheepinator_light_l00 = -1;
        g_sheepinator_sound_l00 = -1;
        g_sheepinator_light_timer_l00 = 0;
    }
    FastDecTimer(&context->timer);
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) allowed = 0;
    } else g_hero.weapon_cooldown = 33;

    if ((unsigned int)g_hero.state.control_mode < 2 &&
        (g_pad_state.held & g_hero.items[0].button_mask) && allowed) {
        if (owner->next_seq != 2)
            anim_start_blended_pal(owner, 2, 0, 0);
        if (!g_hero.item_anim_active) start_equipped_item_animation_pal();
        if (!context->active) {
            context->active = 1;
            if (g_statistics_table[16].count < 65535) g_statistics_table[16].count++;
            if (PAL_FRAMES(g_frame_counter) > g_statistics_table[16].last_time) g_statistics_table[16].last_time = PAL_FRAMES(g_frame_counter);
            g_statistics_table[16].level_mask = (g_statistics_table[16].level_mask | (1 << g_current_map_index)) | 0x80000000;
        }
        if (!context->timer) context->timer = 12;
        moby_transform_joint_to_world(owner, 0, context);
        if (g_hero.state.current == HERO_STATE_LOOK) hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
        direction.q = 0;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON &&
            (g_hero.moby->flags & MOBY_HIDDEN)) {
            copy_matrix3x4(work.aim.matrix, ((Vec4 *)&g_camera_l00));
            matrix_from_basis_rows(work.aim.inverse, work.aim.matrix);
            direction.f[2] = 1.0f;
            transform_vector(&direction, &direction, work.aim.inverse);
        } else if (g_hero.item_near_wall == 1) {
            FastVecScale(&direction, owner->rot_rows[1], -1.0f);
        } else {
            direction.f[0] = 1.0f;
            matrix_mul_vec3(&direction, &direction, g_hero.basis);
        }
        context->yaw = fast_arc_tan(direction.f[0], direction.f[1]);
        context->pitch = fast_arc_tan(vec_length_xy(&direction), direction.f[2]);
        work.aim.matrix[0].q = context->position.q;
        target = hero_find_aim_target_any(owner, work.aim.matrix, &context->yaw, &context->pitch);
        fast_dec_word_timer(&context->cooldown);
        if (context->target) {
            unsigned char state = (((Moby *)(context->target))->state);
            if (state == 254) goto clear_target;
            if (state == 253) {
clear_target:
                context->target = 0;
                context->cooldown = 0;
            }
        }
        if (!target) {
            if (!context->cooldown) goto no_target;
        } else {
            definition = moby_get_target_info(target);
            if (target != context->target && !context->cooldown) {
                context->target = target;
                context->health = IntToFloat(definition->max_health);
                context->remaining = definition->health;
                context->cooldown = 25;
                if (context->health <= 1.0f) context->remaining = 0.0f;
            }
        }
        {
            float ticks = 1.0f;
            weapon = (char *)&g_weapon_table_l00[g_sheepinator_weapon_index].is_weapon;
            upgraded = 0;
            if ((*(int *)(weapon))) upgraded = (*(unsigned char *)((char *)weapon + 4)) == 2;
            if (upgraded) g_sheepinator_drain_rate_l00 = 35.0f;
            else g_sheepinator_drain_rate_l00 = 10.0f;
            scale = ticks * PAL_SPEED(PER_SEC(1));
            context->remaining -= g_sheepinator_drain_rate_l00 * scale;
            if (context->remaining < 0.0f) context->remaining = 0.0f;
            g_sheepinator_charge_ratio = context->remaining / context->health;
            goto have_target;
        }
no_target:
        g_sheepinator_charge_ratio = 1.0f;
have_target:
        rate = math_lerp_float(g_sheepinator_beam_rates[0], g_sheepinator_beam_rates[1], g_sheepinator_charge_ratio);
        gauge_popup_show(1, math_update_angle_and_blend(context->beam, D_L00_001AFFB0_sda, g_sheepinator_beam_angles[1], rate * PAL_SPEED(DEG_PER_SEC(1))), 0, g_sheepinator_charge_ratio);
        if (context->target && context->remaining <= 0.0f) {
            int target_class = (((Moby *)(context->target))->oclass);
            if (g_current_map_index == LEVEL_TODANO && target_class == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
                g_sheepinator_shot_counter[0] = g_sheepinator_shot_counter[0] + 1;
                if (g_sheepinator_shot_counter[0] >= 16 && !g_skill_points[SKILL_POINT_TRY_TO_SLEEP]) {
                    g_skill_points[SKILL_POINT_TRY_TO_SLEEP] = 1;
                    snd_play_from_global_bank(1, 0, 0);
                    value_set_entry_by_index_pal(0x1233, -1);
                    g_scene_trigger_flag_l00[0] = 1;
                }
            }
            PlayMobySound(3, 0, owner);
            sheep_spawn_from_object_pal(context->target);
            g_sheepinator_frame_counter++;
            context->target = 0;
        }
        lightning_beam_update_l00_pal(owner);
        if (g_sheepinator_light_l00 == -1)
            g_sheepinator_light_l00 = gfx_add_point_light(7.5f, owner->position, 0x207F7F, 0.0f);
        if (g_sheepinator_light_l00 >= 0) {
            float light_x, light_y, light_z;
            PointLight *light;
            g_sheepinator_light_timer_l00 = 17;
            vec_scale_to_length(&work.light.offset, owner->rot_rows[1], -0.5f);
            FastVecAdd(&work.light.point, context, &work.light.offset);
            light_x = work.light.point.f[0];
            light_y = work.light.point.f[1];
            light_z = work.light.point.f[2];
            light = &g_point_lights_l00[g_sheepinator_light_l00];
            light->radius = 7.5f;
            light->position[1] = light_y;
            light->position[2] = light_z;
            light->position[0] = light_x;
        }
        if (!snd_is_voice_playing_for_owner(owner, g_sheepinator_sound_l00))
            D_L00_001B2A0C_sda = PlayMobySound(1, 4, owner);
    } else {
        context->target = 0;
        context->active = 0;
        context->cooldown = 0;
        g_sheepinator_beam_reset_l00 = 1;
        if (g_sheepinator_light_l00 >= 0) {
            float light_x2, light_y2, light_z2;
            PointLight *light;
            vec_scale_to_length(&direction, owner->rot_rows[1], -0.5f);
            FastVecAdd(&work.light.offset, context, &direction);
            light_x2 = work.light.offset.f[0];
            light_y2 = work.light.offset.f[1];
            light_z2 = work.light.offset.f[2];
            light = &g_point_lights_l00[g_sheepinator_light_l00];
            light->position[2] = light_z2;
            light->radius = 7.5f;
            light->position[0] = light_x2;
            light->position[1] = light_y2;
            rate = IntToFloat(g_sheepinator_light_timer_l00) * 0.05f;
            {
                PointLight *color = &g_point_lights_l00[g_sheepinator_light_l00];
                (color->red) = rate;
                (color->green) = rate;
                (color->blue) = rate * 0.25f;
            }
            if (fast_dec_word_timer(&g_sheepinator_light_timer_l00)) {
                gfx_free_point_light(g_sheepinator_light_l00);
                g_sheepinator_light_l00 = -1;
            }
        }
        if (g_sheepinator_light_l00 >= 0) {
            if (!D_L00_001B2A08_sda) {
                gfx_free_point_light(g_sheepinator_light_l00);
                g_sheepinator_light_l00 = -1;
            }
        }
        if (g_sheepinator_sound_l00 >= 0) {
            int sound = g_sheepinator_sound_l00;
            if (sound != -1) {
                VoicePoolRow *entry = VOICE_ROW(sound);
                if ((char *)entry->voice.moby == owner && entry->voice.state) snd_stop_voice(sound);
            }
            g_sheepinator_sound_l00 = -1;
        }
        if (owner->anim_flags & MOBY_ANIM_ENDED) anim_start_blended_with_flags(owner, 1, 0, 1, 0);
        cancel_hero_item_animation_pal();
    }
    if (special && g_sheepinator_light_l00 >= 0) {
        gfx_free_point_light(g_sheepinator_light_l00);
        g_sheepinator_light_l00 = -1;
    }
}
