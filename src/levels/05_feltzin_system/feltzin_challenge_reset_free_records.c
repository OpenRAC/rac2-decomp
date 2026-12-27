#include "common.h"
#include "moby_classes.h"
#include "structs/ship_item.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/particles.h"
#include "globals/feltzin_challenge_state.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinTargetDamageVars {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ void *attached;
} FeltzinTargetDamageVars;

/* Built with -G8: the three small-data globals are reached through $gp in retail,
   the rest of the file's symbols are addressed absolutely. */

extern FeltzinChallengeState g_level_challenge_state_l05;

extern unsigned char g_fog_color_red_l05;

extern unsigned char g_fog_color_green_l05;

extern unsigned char g_fog_color_blue_l05;

extern float g_fog_near_l05;

extern float g_fog_far_l05;

extern float g_fog_near_intensity_l05;

extern float g_fog_far_intensity_l05;

extern int g_ship_settings_word;

extern unsigned char g_feltzin_record_flag_a;

extern unsigned char g_feltzin_record_flag_b;

extern unsigned char g_feltzin_record_flag_c;

extern float g_feltzin_record_float_a;

extern float g_feltzin_record_float_b;

extern float g_feltzin_record_float_c;

extern float g_feltzin_record_float_d;

extern int g_feltzin_record_word;

extern int g_feltzin_menu_mode __attribute__((sda));

extern int g_feltzin_challenge_active __attribute__((sda));

extern int g_feltzin_needs_reset __attribute__((sda));

extern int g_feltzin_controller_moby __attribute__((sda));

extern int g_feltzin_record_a __attribute__((sda));

extern int g_feltzin_record_b __attribute__((sda));

extern int g_feltzin_menu_started __attribute__((sda));

extern int g_feltzin_challenge_data __attribute__((sda));

extern char *space_explosion_emit_burst(void *a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                              float f8);

/* Same reset, plus the shutdown of the two cached records. */
void feltzin_challenge_reset_free_records(void)
{
    FeltzinChallengeState *p;

    entry_init_all_registered();
    hero_set_state_value_a(1);
    p = &g_level_challenge_state_l05;
    p->health = 100;
    p->radius = 8.0f;
    p->objectives = 0;
    *(int *)((u8 *)p + 0xC) = 0;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    p->pending = 1;
    g_feltzin_menu_started = 0;
    hero_set_state_value_b(0);
    if (cam_is_mode_active() != 0) {
        p->pending = 0;
        ((Moby *)g_feltzin_controller_moby)->state = 1;
    }
    table_reset_working_values();
    level_clear_object_records();
    ship_save_transform_state();
    if (g_feltzin_record_a != 0) {
        DeleteMoby(g_feltzin_record_a);
        g_feltzin_record_a = 0;
    }
    if (g_feltzin_record_b != 0) {
        DeleteMoby(g_feltzin_record_b);
        g_feltzin_record_b = 0;
    }
    g_fog_color_red_l05 = g_feltzin_record_flag_a;
    g_fog_color_green_l05 = g_feltzin_record_flag_b;
    g_fog_color_blue_l05 = g_feltzin_record_flag_c;
    g_fog_far_l05 = g_feltzin_record_float_b;
    g_fog_far_intensity_l05 = g_feltzin_record_float_d;
    g_fog_near_l05 = g_feltzin_record_float_a;
    g_fog_near_intensity_l05 = g_feltzin_record_float_c;
    g_ship_settings_word = g_feltzin_record_word;
}

/* The moby's death timer: it ticks the stored time down and, once it reaches zero,
   fires the object's effect and takes the moby down, which it reports. */
int feltzin_target_damage(Moby *obj, int flag)
{
    ColorFade *attached;
    float *health;
    Impact *hit_source;
    FeltzinTargetDamageVars *vars;
    float burst_pos[3];
    int ret = 0;

    hit_source = moby_get_hit(obj, 0x230000, 0);
    obj->hit_slot = MOBY_NO_HIT;
    vars = obj->pvars;
    attached = vars->attached;
    health = vars->health;
    if (attached != 0) {
        gfx_update_color_fade(obj, attached);
    }
    if (hit_source != 0) {
        if (attached != 0) {
            attached->color[0] = 0xFF;
            gfx_start_color_fade(obj, attached);
        }
        *health = *health - hit_source->damage;
        if (obj->oclass != MOBY_CLASS_JOBA_SLIDING_DOOR_2) {
            snd_play_from_class_bank(0xD, 0, obj, 0xFBF);
            if (math_random_int_below(3) == 0) {
                if (obj->oclass == MOBY_CLASS_FELTZIN_ENEMY_C) {
                    snd_play_from_class_bank(1, 0, obj, 0x10F5);
                } else {
                    snd_play_from_class_bank(0xB, 0, obj, 0xFBF);
                }
            }
        }
        if (*health <= 0.0f) {
            *health = 0.0f;
            if (obj->oclass == MOBY_CLASS_FELTZIN_ENEMY_C) {
                space_explosion_emit_burst(obj->position, 0, 0x19, 0, 0, 0x1E, 0, 1, 0.8f);
            } else if (obj->oclass == MOBY_CLASS_FELTZIN_TARGET_SPAWNER) {
                space_explosion_emit_burst(obj->position, 0, 0xF, 0, 0, 0x1E, 0, 0, 2.0f);
                burst_pos[0] = obj->position[0] + math_random_float_range(1.5f, -1.5f);
                burst_pos[1] = obj->position[1] + math_random_float_range(1.5f, -1.5f);
                burst_pos[2] = obj->position[2] + math_random_float_range(1.5f, -1.5f);
                space_explosion_emit_burst(burst_pos, 0, 0xF, 0, 0, 0x1E, 0, 0, 2.0f);
                burst_pos[0] = obj->position[0] + math_random_float_range(1.5f, -1.5f);
                burst_pos[1] = obj->position[1] + math_random_float_range(1.5f, -1.5f);
                burst_pos[2] = obj->position[2] + math_random_float_range(1.5f, -1.5f);
                space_explosion_emit_burst(burst_pos, 0, 0xF, 0, 0, 0x1E, 0, 0, 2.0f);
            } else {
                part_spawn_shockwave_burst(obj->position, 0, 0x32, 0x1E, 0x1E, 0x1E, 0x28, 1, 1, 0, 0, 0.75f);
            }
            if (g_feltzin_challenge_data == 0) {
                space_drop_random_bonus(obj, 1, 5);
            } else {
                space_drop_random_bonus(obj, 0, 5);
            }
            if (moby_is_in_use(obj)) {
                moby_release_from_group(obj);
            }
            if (flag == 0) {
                moby_reset_action_state(obj);
            }
            ret = 1;
        }
    }
    return ret;
}

/* Resets the shared spawn table and copies the mode record into the live one. */
void feltzin_challenge_reset(void)
{
    FeltzinChallengeState *p = &g_level_challenge_state_l05;

    g_feltzin_challenge_active = 0;
    g_feltzin_menu_mode = -2;
    g_feltzin_needs_reset = 1;
    p->pending = 1;
    p->health = 100;
    p->wave = 0;
    p->radius = 8.0f;
    hero_set_state_value_b(0);
    table_reset_working_values();
    level_clear_object_records();
    g_fog_color_red_l05 = g_feltzin_record_flag_a;
    g_fog_color_green_l05 = g_feltzin_record_flag_b;
    g_fog_color_blue_l05 = g_feltzin_record_flag_c;
    g_fog_far_l05 = g_feltzin_record_float_b;
    g_fog_far_intensity_l05 = g_feltzin_record_float_d;
    g_fog_near_l05 = g_feltzin_record_float_a;
    g_fog_near_intensity_l05 = g_feltzin_record_float_c;
    g_ship_settings_word = g_feltzin_record_word;
}

extern ShipItem g_ship_items_l05[];

/* Resets the shared spawn table, frees the two cached records and copies the mode record into the live one. */
void feltzin_challenge_shutdown(void)
{
    FeltzinChallengeState *p;
    int i;

    entry_init_all_registered();
    hero_set_state_value_a(1);
    p = &g_level_challenge_state_l05;
    g_feltzin_menu_mode = -2;
    p->objectives = 0;
    *(int *)((u8 *)p + 0xC) = 0;
    g_feltzin_needs_reset = 1;
    p->pending = 1;
    p->health = 100;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_feltzin_menu_started = 0;
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
    table_reset_working_values();
    level_clear_object_records();
    ship_save_transform_state();
    p->radius = 8.0f;
    hero_set_state_value_b(0);
    if (g_feltzin_record_a != 0) {
        DeleteMoby(g_feltzin_record_a);
        g_feltzin_record_a = 0;
    }
    if (g_feltzin_record_b != 0) {
        DeleteMoby(g_feltzin_record_b);
        g_feltzin_record_b = 0;
    }
    g_fog_color_red_l05 = g_feltzin_record_flag_a;
    g_fog_color_green_l05 = g_feltzin_record_flag_b;
    g_fog_color_blue_l05 = g_feltzin_record_flag_c;
    g_fog_far_l05 = g_feltzin_record_float_b;
    g_fog_far_intensity_l05 = g_feltzin_record_float_d;
    g_fog_near_l05 = g_feltzin_record_float_a;
    g_fog_near_intensity_l05 = g_feltzin_record_float_c;
    g_ship_settings_word = g_feltzin_record_word;
}
