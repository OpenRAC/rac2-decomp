#include "common.h"

extern unsigned char g_fog_color_red_l05;
extern unsigned char g_fog_color_green_l05;
extern unsigned char g_fog_color_blue_l05;
extern float g_fog_near_l05 __attribute__((sda));
extern float g_fog_far_l05 __attribute__((sda));
extern float g_fog_near_intensity_l05 __attribute__((sda));
extern float g_fog_far_intensity_l05 __attribute__((sda));
extern int g_ship_settings_word __attribute__((sda));
extern unsigned char g_ship_saved_byte_a;
extern unsigned char g_ship_saved_byte_b;
extern unsigned char g_ship_saved_byte_c;
extern float g_ship_saved_float_c __attribute__((sda));
extern float g_ship_saved_float_a __attribute__((sda));
extern float g_ship_saved_float_d __attribute__((sda));
extern float g_ship_saved_float_b __attribute__((sda));
extern int g_ship_saved_word;

/* The reverse copy of ship_save_settings. */
/* Puts the ship's saved settings back as the current settings. */
void ship_restore_settings(void)
{
    unsigned int byte0 = g_ship_saved_byte_a;
    unsigned int byte1 = g_ship_saved_byte_b;
    unsigned int byte2 = g_ship_saved_byte_c;
    float float0 = g_ship_saved_float_a;
    float float1 = g_ship_saved_float_b;
    float float2 = g_ship_saved_float_c;
    float float3 = g_ship_saved_float_d;
    unsigned int word = g_ship_saved_word;

    g_fog_color_red_l05 = byte0;
    g_fog_color_green_l05 = byte1;
    g_fog_color_blue_l05 = byte2;
    g_fog_far_l05 = float0;
    g_fog_far_intensity_l05 = float1;
    g_fog_near_l05 = float2;
    g_fog_near_intensity_l05 = float3;
    g_ship_settings_word = word;
}
