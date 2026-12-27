#include "common.h"
#include "structs/ship_flight.h"
extern int g_ship_state __attribute__((sda));
extern int g_ship_transition_timer __attribute__((sda));
extern char g_ship_scene_rotation[] __attribute__((aligned(16))) MACRO_ADDR;
extern char g_ship_scene_position[] __attribute__((aligned(16))) MACRO_ADDR;

/* Starts a timed ship transition. It remembers a position and a direction and sets how long the transition lasts. */
void ship_start_scene(char *position, char *matrix, int frames)
{
    g_ship_state = SHIP_FADES_TO_SCENE;
    g_ship_transition_timer = frames;
    qcopy(g_ship_scene_rotation, matrix);
    qcopy(g_ship_scene_position, position);
}
