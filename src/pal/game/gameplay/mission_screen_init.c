#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_0033AF68, the PAL copy of func_00339078: the same C, where the four labels from object + 0x138
   step 0x58 instead of 0x48, the fields after them move up by 0x40, and both label texts are looked up. */
extern void *pool_alloc_cell(void *);
extern float *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init_pal(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void sprite_set_image(void *, void *, int);
extern void label_set_text(void *, void *);
extern char *GetLocalizedString(int);
extern int mission_screen_place_parts_pal(void *, int);
extern char *g_mission_screen_resource_table;
extern char g_mission_screen_widget_name_0[];
extern char g_mission_screen_widget_name_1[];
extern char g_mission_screen_widget_name_2[];
extern char g_mission_screen_widget_name_3[];
extern char g_mission_screen_title_widget_name[];
extern char g_mission_screen_help_widget_name[];
extern char g_mission_screen_planet_name_widget_name[];
extern char g_mission_screen_city_name_widget_name[];

/* Creates the mission screen's panels and labels, then applies its layout. */
void mission_screen_init_pal(UiMissionScreen *object, UiPool *parent)
{
    UiSprite *title;
    UiSprite *city;
    UiSprite *planet;
    UiSprite *mission;
    UiLabel *name;
    UiLabel *description;
    UiLabel *details;
    float *position;
    object->pool = parent;
    object->enabled = 1;
    if (parent) {
        position = ui_use_cell(16, pool_alloc_cell(parent));
        object->position = position;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[3] = 0.0f;
        position[0] = 0.0f;
    }
    (object->position)[0] = 256.0f;
    (object->position)[1] = 198.0f;
    name = object->labels;
    title = object->sprites;
    city = &object->sprites[1];
    planet = &object->sprites[2];
    mission = &object->sprites[3];
    description = &object->labels[1];
    details = &object->labels[2];
    sprite_init(title, g_mission_screen_widget_name_0, parent);
    sprite_init(city, g_mission_screen_widget_name_1, parent);
    sprite_init(planet, g_mission_screen_widget_name_2, parent);
    sprite_init(mission, g_mission_screen_widget_name_3, parent);
    label_init_pal(name, g_mission_screen_title_widget_name, parent);
    label_init_pal(description, g_mission_screen_help_widget_name, parent);
    label_init_pal(details, g_mission_screen_planet_name_widget_name, parent);
    label_init_pal(&object->labels[3], g_mission_screen_city_name_widget_name, parent);
    label_set_alignment(details, 1);
    *widget_get_colors(title) = 0x60442d00;
    *widget_get_colors(city) = 0x60241700;
    *widget_get_colors(planet) = 0x55f0c070;
    *widget_get_colors(mission) = 0x55f0c070;
    *widget_get_colors(name) = 0x80f0f0f0;
    *widget_get_colors(description) = 0x80f0f0f0;
    *widget_get_colors(details) = 0x80f0f0f0;
    sprite_set_image(title, g_mission_screen_resource_table + 0x8710, 0x6b);
    sprite_set_image(city, g_mission_screen_resource_table + 0x8710, 0x6c);
    sprite_set_image(planet, g_mission_screen_resource_table + 0x8710, 0x6d);
    sprite_set_image(mission, g_mission_screen_resource_table + 0x8710, 0x6e);
    label_set_text(name, GetLocalizedString(0xbd6));
    label_set_text(description, GetLocalizedString(0xb60));
    label_set_text(details, object->name);
    mission_screen_place_parts_pal(object, 0);
}
