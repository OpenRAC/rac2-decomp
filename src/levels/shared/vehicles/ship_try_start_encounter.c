#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"


extern int g_ship_encounter_flag;
extern int g_current_map_index MACRO_ADDR;
extern CameraDef *g_camera_defs_alt MACRO_ADDR;
extern char g_saved_mission_flags[];

/* While the level is idle, checks the object's table bit before starting the encounter. */
/* Starts the ship fight the first time the player reaches it, unless it was already done. Returns 1 if it started. */
int ship_try_start_encounter(Camera *object)
{
    ShipCameraInfo *row;

    row = g_camera_defs_alt[object->def_index].info;
    if (g_ship_encounter_flag != 0 ||
        (*(unsigned char *)((char *)row->fight_group + (g_current_map_index << 4) + (int)g_saved_mission_flags) & 0x80) != 0)
        return 0;
    hero_set_move_state_l00(HERO_STATE_RIDE, 1);
    g_hero.moby->collision = 0;
    hero_set_objects_flag_bit();
    g_hero.hide_hero = 1;
    return 1;
}
