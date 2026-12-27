#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/text.h"
#include "game/moby.h"
#include "structs/space_mission.h"
#include "structs/moby.h"

extern SpaceMissionState g_space_mission_state_l05;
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
extern void table_reset_working_values_pal(void);
extern void ship_save_transform_state_pal(void);
extern ShipItem g_ship_items_l05[];

/* Same reset, plus the shutdown of the two cached records. */
void feltzin_challenge_reset_free_records_pal(void)
{
    SpaceMissionState *p;

    space_reset_enemy_kinds();
    space_set_no_enemies(1);
    p = &g_space_mission_state_l05;
    p->health = 100;
    p->ship_speed = 8.0f;
    p->enemies = 0;
    *(int *)((u8 *)p + 0xC) = 0;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    p->cease_fire = 1;
    g_feltzin_menu_started = 0;
    space_set_is_race(0);
    if (ship_is_after_scene() != 0) {
        p->cease_fire = 0;
        ((Moby *)g_feltzin_controller_moby)->state = 1;
    }
    table_reset_working_values_pal();
    space_clear_enemy_shots();
    ship_save_transform_state_pal();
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

/* feltzin_challenge_shutdown_pal, the PAL copy of feltzin_challenge_shutdown, with the shutdown test of feltzin_challenge_reset_free_records_pal. */
void feltzin_challenge_shutdown_pal(void)
{
    SpaceMissionState *p;
    int i;
    int one = 1;

    space_reset_enemy_kinds();
    space_set_no_enemies(1);
    p = &g_space_mission_state_l05;
    g_feltzin_menu_mode = -2;
    p->enemies = 0;
    *(int *)((u8 *)p + 0xC) = 0;
    g_feltzin_needs_reset = 1;
    p->cease_fire = 1;
    p->health = 100;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    p->cease_fire = one;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_feltzin_menu_started = 0;
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
    table_reset_working_values_pal();
    space_clear_enemy_shots();
    ship_save_transform_state_pal();
    p->ship_speed = 8.0f;
    space_set_is_race(0);
    if (ship_is_after_scene() != 0) {
        p->cease_fire = 0;
        *(unsigned char *)(g_feltzin_controller_moby + 0x20) = one;
    }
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
