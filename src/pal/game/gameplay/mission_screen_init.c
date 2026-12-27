#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"


/* mission_screen_init_pal, the PAL copy of mission_screen_init: the same C, where the four labels from object + 0x138
   step 0x58 instead of 0x48, the fields after them move up by 0x40, and both label texts are looked up. */
extern float *ui_use_cell(int, int);
extern void label_init_pal(void *, void *, void *);
extern void label_set_alignment(void *, int);
extern unsigned int *widget_get_colors(void *);
extern void label_set_text(void *, void *);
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
void mission_screen_init_pal(UiMissionScreen *screen, UiPool *parent)
{
    UiSprite *title;
    UiSprite *city;
    UiSprite *planet;
    UiSprite *mission;
    UiLabel *name;
    UiLabel *description;
    UiLabel *details;
    float *position;
    screen->pool = parent;
    screen->enabled = 1;
    if (parent) {
        position = ui_use_cell(16, pool_alloc_cell(parent));
        screen->position = position;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[3] = 0.0f;
        position[0] = 0.0f;
    }
    screen->position[0] = 256.0f;
    screen->position[1] = 198.0f;
    name = screen->labels;
    title = screen->sprites;
    city = &screen->sprites[1];
    planet = &screen->sprites[2];
    mission = &screen->sprites[3];
    description = &screen->labels[1];
    details = &screen->labels[2];
    sprite_init(title, g_mission_screen_widget_name_0, parent);
    sprite_init(city, g_mission_screen_widget_name_1, parent);
    sprite_init(planet, g_mission_screen_widget_name_2, parent);
    sprite_init(mission, g_mission_screen_widget_name_3, parent);
    label_init_pal(name, g_mission_screen_title_widget_name, parent);
    label_init_pal(description, g_mission_screen_help_widget_name, parent);
    label_init_pal(details, g_mission_screen_planet_name_widget_name, parent);
    label_init_pal(&screen->labels[3], g_mission_screen_city_name_widget_name, parent);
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
    label_set_text(name, GetLocalizedString(TEXT_MISSIONS));
    label_set_text(description, GetLocalizedString(TEXT_EXIT));
    label_set_text(details, screen->name);
    mission_screen_place_parts_pal(screen, 0);
}
