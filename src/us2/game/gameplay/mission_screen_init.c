#include "names.h"
extern void *pool_alloc_cell(void *);
extern float *ui_return_second_arg(int, int);
extern void object_init_derived_arrays(void *, void *, void *);
extern void hud_init_widget_defaults_us2(void *, void *, void *);
extern void hud_set_widget_field_a(void *, int);
extern unsigned int *object_get_fourth_field(void *);
extern void object_set_helper_result(void *, void *, int);
extern void hud_set_widget_field_b(void *, void *);
extern char *GetLocalizedString(int);
extern int mission_screen_place_parts_us2(void *, int);
extern char *g_mission_screen_resource_table;
extern char g_mission_screen_widget_name_0[];
extern char g_mission_screen_widget_name_1[];
extern char g_mission_screen_widget_name_2[];
extern char g_mission_screen_widget_name_3[];
extern char g_mission_screen_title_widget_name[];
extern char g_mission_screen_help_widget_name[];
extern char g_mission_screen_planet_name_widget_name[];
extern char g_mission_screen_city_name_widget_name[];

/* Initialises a mission screen: places its labels and text widgets and sets their colours (v2.00 version of mission_screen_init; the name label now comes from GetLocalizedString). */
void mission_screen_init_us2(char *object, void *parent)
{
    char *title;
    char *city;
    char *planet;
    char *mission;
    char *name;
    char *description;
    char *details;
    float *position;
    *(void **)object = parent;
    *(int *)(object + 0x2d8) = 1;
    if (parent) {
        position = ui_return_second_arg(16, pool_alloc_cell(parent));
        *(float **)(object + 4) = position;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[3] = 0.0f;
        position[0] = 0.0f;
    }
    (*(float **)(object + 4))[0] = 256.0f;
    (*(float **)(object + 4))[1] = 198.0f;
    name = object + 0x138;
    title = object + 8;
    city = object + 0x54;
    planet = object + 0xa0;
    mission = object + 0xec;
    description = object + 0x190;
    details = object + 0x1e8;
    object_init_derived_arrays(title, g_mission_screen_widget_name_0, parent);
    object_init_derived_arrays(city, g_mission_screen_widget_name_1, parent);
    object_init_derived_arrays(planet, g_mission_screen_widget_name_2, parent);
    object_init_derived_arrays(mission, g_mission_screen_widget_name_3, parent);
    hud_init_widget_defaults_us2(name, g_mission_screen_title_widget_name, parent);
    hud_init_widget_defaults_us2(description, g_mission_screen_help_widget_name, parent);
    hud_init_widget_defaults_us2(details, g_mission_screen_planet_name_widget_name, parent);
    hud_init_widget_defaults_us2(object + 0x240, g_mission_screen_city_name_widget_name, parent);
    hud_set_widget_field_a(details, 1);
    *object_get_fourth_field(title) = 0x60442d00;
    *object_get_fourth_field(city) = 0x60241700;
    *object_get_fourth_field(planet) = 0x55f0c070;
    *object_get_fourth_field(mission) = 0x55f0c070;
    *object_get_fourth_field(name) = 0x80f0f0f0;
    *object_get_fourth_field(description) = 0x80f0f0f0;
    *object_get_fourth_field(details) = 0x80f0f0f0;
    object_set_helper_result(title, g_mission_screen_resource_table + 0x8710, 0x6b);
    object_set_helper_result(city, g_mission_screen_resource_table + 0x8710, 0x6c);
    object_set_helper_result(planet, g_mission_screen_resource_table + 0x8710, 0x6d);
    object_set_helper_result(mission, g_mission_screen_resource_table + 0x8710, 0x6e);
    hud_set_widget_field_b(name, GetLocalizedString(0x2c5b));
    hud_set_widget_field_b(description, GetLocalizedString(0x2be5));
    hud_set_widget_field_b(details, object + 0x298);
    mission_screen_place_parts_us2(object, 0);
}
