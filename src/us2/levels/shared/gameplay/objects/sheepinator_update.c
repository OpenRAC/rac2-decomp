/* func_US2_L00_003C76E0, the USA v2.00 copy of func_L00_003C6298: the same C, where rename func_L00_002C42E0 becomes func_US2_L00_002C4560; rename func_002B0A18 becomes func_US2_002B1880; rename func_L00_00403730 becomes func_US2_L00_00404C18. */
#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef struct {
    Vec4 position;
    char *target;
    float health, remaining;
    short timer, active;
    char pad20[0x24];
    int cooldown;
    float yaw, pitch;
    char beam[0x10];
} BeamContext;
typedef struct { unsigned short count, pad; unsigned int maximum, levels; } Statistics;
typedef struct { char pad[0x10]; Vec4 position; } Light;
extern Statistics g_statistics_table[];
extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern unsigned int g_pad_pressed_flags NOT_SDA;
extern unsigned char g_sheepinator_weapon_index NOT_SDA;
extern WeaponRow g_weapon_l00_table[];
extern int g_sheepinator_l00_sound MACRO_ADDR;
extern int g_sheepinator_l00_light MACRO_ADDR;
extern int g_sheepinator_l00_light_timer MACRO_ADDR;
extern int g_sheepinator_l00_beam_reset __attribute__((sda));
extern int D_L00_001B2A08_sda __attribute__((sda));
extern int D_L00_001B2A0C_sda __attribute__((sda));
extern int g_sheepinator_frame_counter __attribute__((sda));
extern float g_sheepinator_l00_drain_rate __attribute__((sda));
extern float g_sheepinator_charge_ratio __attribute__((sda));
extern float g_sheepinator_beam_rates[2];
extern int g_sheepinator_beam_angles[2];
extern int D_L00_001AFFB0_sda __attribute__((sda));
extern int g_sheepinator_shot_counter[] __attribute__((sda));
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern int g_collection_progress_flag[] MACRO_ADDR;
extern Light g_light_table[];
extern SoundVoices g_sound_state;
extern Vec4 g_camera_l00_state[];
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern void anim_start_blended(void *, int, int, int);
extern void start_equipped_item_animation(void);
extern void cancel_hero_item_animation(void);
extern s32 hero_l00_set_move_state_us2(int, int);
extern void copy_matrix3x4(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern char *ref_L00_003C6298_00(void *, void *, void *, void *);
extern char *moby_get_private_value_0(void *);
extern float IntToFloat(int);
extern float math_lerp_float(float, float, float);
extern int math_update_angle_and_blend(void *, int, int, float);
extern void gauge_popup_show(int, int, int, float);
extern int snd_play_from_global_bank(int, int, void *);
extern void value_set_entry_by_index_us2(int, int);
extern int PlayMobySound(int, int, void *);
extern void *sheep_spawn_from_object_us2(void *);
extern void lightning_l00_beam_update(void *);
extern int gfx_add_point_light(float, void *, int, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void gfx_free_point_light(int);
extern void snd_stop_voice(int);
extern void anim_start_blended_with_flags(void *, int, int, int, int);

/* Updates the Sheepinator: while fired it finds a target in the beam, drains its charge, turns it into a sheep when empty, and runs the beam light and sound (US2 copy of sheepinator_update). */
void sheepinator_update_us2(Moby *gun)
{
    Vec4 direction;
    union {
        struct { Vec4 matrix[3], inverse[4]; } aim;
        struct { Vec4 offset, point; } light;
    } work;
    BeamContext *context = (gun->pvars);
    int special;
    int allowed;
    char *target, *definition;
    char *weapon;
    int upgraded;
    float rate, scale;

    special = 0;
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) special = 1;
    if (!(gun->state)) {
        (gun->state) = 1;
        g_sheepinator_l00_light = -1;
        g_sheepinator_l00_sound = -1;
        g_sheepinator_l00_light_timer = 0;
    }
    FastDecTimer(&context->timer);
    allowed = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) allowed = 0;
    } else g_hero.weapon_cooldown = 40;

    if ((unsigned int)g_hero.state.control_mode < 2 &&
        (g_pad_pressed_flags & g_hero.items[0].button_mask) && allowed) {
        if ((gun->next_seq) != 2)
            anim_start_blended(gun, 2, 0, 0);
        if (!g_hero.item_anim_active) start_equipped_item_animation();
        if (!context->active) {
            context->active = 1;
            if (g_statistics_table[16].count < 65535) g_statistics_table[16].count++;
            if (g_frame_counter > g_statistics_table[16].maximum) g_statistics_table[16].maximum = g_frame_counter;
            g_statistics_table[16].levels = (g_statistics_table[16].levels | (1u << g_current_map_index)) | 0x80000000u;
        }
        if (!context->timer) context->timer = 15;
        moby_transform_joint_to_world(gun, 0, context);
        if (g_hero.state.current == HERO_STATE_LOOK) hero_l00_set_move_state_us2(HERO_STATE_LOOK_WITH_WEAPON, 1);
        direction.q = 0;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON &&
            ((*(unsigned short *)((char *)((char *)g_hero.moby) + 0x34)) & 1)) {
            copy_matrix3x4(work.aim.matrix, g_camera_l00_state);
            matrix_from_basis_rows(work.aim.inverse, work.aim.matrix);
            direction.f[2] = 1.0f;
            transform_vector(&direction, &direction, work.aim.inverse);
        } else if (g_hero.item_near_wall == 1) {
            FastVecScale(&direction, gun->rot_rows[1], -1.0f);
        } else {
            direction.f[0] = 1.0f;
            matrix_mul_vec3(&direction, &direction, ((Vec4 *)g_hero.basis));
        }
        context->yaw = fast_arc_tan(direction.f[0], direction.f[1]);
        context->pitch = fast_arc_tan(vec_length_xy(&direction), direction.f[2]);
        work.aim.matrix[0].q = context->position.q;
        target = ref_L00_003C6298_00(gun, work.aim.matrix, &context->yaw, &context->pitch);
        fast_dec_word_timer(&context->cooldown);
        if (context->target) {
            unsigned char state = (*(unsigned char *)((char *)(context->target) + 0x20));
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
            definition = moby_get_private_value_0(target);
            if (target != context->target && !context->cooldown) {
                context->target = target;
                context->health = IntToFloat((*(short *)((char *)(definition) + 4)));
                context->remaining = (*(float *)((char *)(definition) + 0));
                context->cooldown = 30;
                if (context->health <= 1.0f) context->remaining = 0.0f;
            }
        }
        {
            float ticks = 1.0f;
            weapon = (char *)&g_weapon_l00_table[g_sheepinator_weapon_index].is_weapon;
            upgraded = 0;
            if ((*(int *)((char *)(weapon) + 0))) upgraded = (*(unsigned char *)((char *)(weapon) + 4)) == 2;
            if (upgraded) g_sheepinator_l00_drain_rate = 35.0f;
            else g_sheepinator_l00_drain_rate = 10.0f;
            scale = ticks * 0.0166666675f;
            context->remaining -= g_sheepinator_l00_drain_rate * scale;
            if (context->remaining < 0.0f) context->remaining = 0.0f;
            g_sheepinator_charge_ratio = context->remaining / context->health;
            goto have_target;
        }
no_target:
        g_sheepinator_charge_ratio = 1.0f;
have_target:
        rate = math_lerp_float(g_sheepinator_beam_rates[0], g_sheepinator_beam_rates[1], g_sheepinator_charge_ratio);
        gauge_popup_show(1, math_update_angle_and_blend(context->beam, D_L00_001AFFB0_sda, g_sheepinator_beam_angles[1], rate * 0.0002908882452175021f), 0, g_sheepinator_charge_ratio);
        if (context->target && context->remaining <= 0.0f) {
            int target_class = (*(short *)((char *)(context->target) + 0xAA));
            if (g_current_map_index == 12 && target_class == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
                g_sheepinator_shot_counter[0] = g_sheepinator_shot_counter[0] + 1;
                if (g_sheepinator_shot_counter[0] >= 16 && !g_item_enabled_flags[ITEM_CHOPPER]) {
                    g_item_enabled_flags[ITEM_CHOPPER] = 1;
                    snd_play_from_global_bank(1, 0, 0);
                    value_set_entry_by_index_us2(0x1233, -1);
                    g_collection_progress_flag[0] = 1;
                }
            }
            PlayMobySound(3, 0, gun);
            sheep_spawn_from_object_us2(context->target);
            g_sheepinator_frame_counter++;
            context->target = 0;
        }
        lightning_l00_beam_update(gun);
        if (g_sheepinator_l00_light == -1)
            g_sheepinator_l00_light = gfx_add_point_light(7.5f, gun->position, 0x207F7F, 0.0f);
        if (g_sheepinator_l00_light >= 0) {
            float light_x, light_y, light_z;
            Light *light;
            g_sheepinator_l00_light_timer = 20;
            vec_scale_to_length(&work.light.offset, gun->rot_rows[1], -0.5f);
            FastVecAdd(&work.light.point, context, &work.light.offset);
            light_x = work.light.point.f[0];
            light_y = work.light.point.f[1];
            light_z = work.light.point.f[2];
            light = &g_light_table[g_sheepinator_l00_light];
            light->position.f[3] = 7.5f;
            light->position.f[1] = light_y;
            light->position.f[2] = light_z;
            light->position.f[0] = light_x;
        }
        if (!snd_is_voice_playing_for_owner(gun, g_sheepinator_l00_sound))
            D_L00_001B2A0C_sda = PlayMobySound(1, 4, gun);
    } else {
        context->target = 0;
        context->active = 0;
        context->cooldown = 0;
        g_sheepinator_l00_beam_reset = 1;
        if (g_sheepinator_l00_light >= 0) {
            float light_x2, light_y2, light_z2;
            Light *light;
            vec_scale_to_length(&direction, gun->rot_rows[1], -0.5f);
            FastVecAdd(&work.light.offset, context, &direction);
            light_x2 = work.light.offset.f[0];
            light_y2 = work.light.offset.f[1];
            light_z2 = work.light.offset.f[2];
            light = &g_light_table[g_sheepinator_l00_light];
            light->position.f[2] = light_z2;
            light->position.f[3] = 7.5f;
            light->position.f[0] = light_x2;
            light->position.f[1] = light_y2;
            rate = IntToFloat(g_sheepinator_l00_light_timer) * 0.05f;
            {
                Light *color = &g_light_table[g_sheepinator_l00_light];
                (*(float *)((char *)(color) + 0)) = rate;
                (*(float *)((char *)(color) + 4)) = rate;
                (*(float *)((char *)(color) + 8)) = rate * 0.25f;
            }
            if (fast_dec_word_timer(&g_sheepinator_l00_light_timer)) {
                gfx_free_point_light(g_sheepinator_l00_light);
                g_sheepinator_l00_light = -1;
            }
        }
        if (g_sheepinator_l00_light >= 0) {
            if (D_L00_001B2A08_sda) goto sound_cleanup;
            gfx_free_point_light(g_sheepinator_l00_light);
            g_sheepinator_l00_light = -1;
        }
sound_cleanup:
        if (g_sheepinator_l00_sound >= 0) {
            int sound = g_sheepinator_l00_sound;
            if (sound != -1) {
                VoicePoolRow *entry = VOICE_ROW(sound);
                if ((char *)entry->voice.moby == gun && entry->voice.state) snd_stop_voice(sound);
            }
            g_sheepinator_l00_sound = -1;
        }
        if ((gun->anim_flags) & 2) anim_start_blended_with_flags(gun, 1, 0, 1, 0);
        cancel_hero_item_animation();
    }
    if (special && g_sheepinator_l00_light >= 0) {
        gfx_free_point_light(g_sheepinator_l00_light);
        g_sheepinator_l00_light = -1;
    }
}
