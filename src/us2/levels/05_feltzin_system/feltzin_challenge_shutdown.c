#include "common.h"
#include "structs/ship_item.h"
#include "structs/space_mission.h"

/* feltzin_challenge_shutdown_us2, the v2.00 copy of feltzin_challenge_shutdown: the same C, where the store of 1 to
   +0x2C comes after the store of 0 to +0x14, and a test of func_442860 before the two cached
   records are freed clears +0x2C and sets the byte at +0x20 of g_feltzin_controller_moby. */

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

extern void func_379F28(int a0);

extern void func_37D6E8(void);

extern void func_379F68(void);

extern void func_37B210(void);

extern void func_379F18(int a0);

extern int func_442860(void);

extern void func_445A98(void);

extern void func_328870(int a0);

extern ShipItem g_ship_items_l05[];
extern int func_37AAC8(int a0);

void feltzin_challenge_shutdown_us2(void)
{
    SpaceMissionState *p;
    int i;

    func_37B210();
    func_379F18(1);
    p = &g_space_mission_state_l05;
    g_feltzin_menu_mode = -2;
    p->enemies = 0;
    *(int *)((u8 *)p + 0xC) = 0;
    g_feltzin_needs_reset = 1;
    p->cease_fire = 1;
    p->health = 100;
    g_feltzin_challenge_active = 0;
    p->wave = 0;
    p->cease_fire = 1;
    i = func_37AAC8(SHIP_ITEM_SHIELD);
    g_feltzin_menu_started = 0;
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
    func_37D6E8();
    func_379F68();
    func_445A98();
    p->ship_speed = 8.0f;
    func_379F28(0);
    if (func_442860() != 0) {
        p->cease_fire = 0;
        *(unsigned char *)(g_feltzin_controller_moby + 0x20) = 1;
    }
    if (g_feltzin_record_a != 0) {
        func_328870(g_feltzin_record_a);
        g_feltzin_record_a = 0;
    }
    if (g_feltzin_record_b != 0) {
        func_328870(g_feltzin_record_b);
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
