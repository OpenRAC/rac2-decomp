#include "common.h"
#include "structs/ship_item.h"
#include "structs/space_mission.h"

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

extern void space_set_is_race(int a0);

extern void table_reset_working_values(void);

extern void space_clear_enemy_shots(void);

extern void space_reset_enemy_kinds(void);

extern void space_set_no_enemies(int a0);

extern int ship_is_after_scene(void);

extern void ship_save_transform_state(void);

extern void DeleteMoby(int a0);

extern ShipItem g_ship_items_l05[];
extern int ship_item_get_owned_level(int a0);

void feltzin_challenge_shutdown_jp(void)
{
    SpaceMissionState *p;
    int i;

    space_reset_enemy_kinds();
    space_set_no_enemies(1);
    p = &g_space_mission_state_l05;
    g_feltzin_menu_mode = -2;
    p->enemies = 0;
    p->attackers = 0;
    g_feltzin_needs_reset = 1;
    p->cease_fire = 1;
    p->health = 100;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    p->cease_fire = 1;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_feltzin_menu_started = 0;
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
    table_reset_working_values();
    space_clear_enemy_shots();
    ship_save_transform_state();
    p->ship_speed = 8.0f;
    space_set_is_race(0);
    if (ship_is_after_scene() != 0) {
        p->cease_fire = 0;
        *(unsigned char *)(g_feltzin_controller_moby + 0x20) = 1;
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
