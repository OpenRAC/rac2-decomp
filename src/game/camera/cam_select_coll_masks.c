#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
extern char g_camera_follow_state[];
extern int g_cam_collision_mask_alt __attribute__((section(".sdata")));
extern int g_cam_collision_mask_saved __attribute__((section(".sdata")));
extern int g_cam_collision_mask __attribute__((sda));
extern int g_current_map_index __attribute__((section(".sdata")));
extern float g_camera_eye_z[];
/* Chooses which things the camera collides with, based on what the hero is doing. */
void cam_select_coll_masks(void) {
    CameraFollow *camState = g_camera_follow_state;
    g_cam_collision_mask_alt = 20;
    if ((unsigned)(g_hero.state.control_mode-17)<2 || g_hero.state.current==HERO_STATE_WADE) g_cam_collision_mask_alt = 52;
    if (g_hero.state.control_mode!=HERO_MODE_SWIM && g_hero.water_surface_z<g_camera_eye_z[0]) g_cam_collision_mask_alt = 20;
    if (g_current_map_index==LEVEL_NOTAK) {
        if (g_hero.motion.pos[0]>485.7f && g_hero.motion.pos[0]<570.7f && g_hero.motion.pos[1]>250.0f && g_hero.motion.pos[1]<334.5f) g_cam_collision_mask_alt = 52;
    }
    g_cam_collision_mask_saved = g_cam_collision_mask_alt;
    g_cam_collision_mask_alt = g_cam_collision_mask_alt|128;
    g_cam_collision_mask = 180;
    if (g_hero.on_burning_ground) {
        camState->coll_bits = 0x100;
        g_cam_collision_mask = 0x1b4;
    }
    else if (g_hero.on_deadly_ground) {
        camState->coll_bits = 0xb00;
        g_cam_collision_mask = 0xbb4;
    }
    else if (g_hero.on_quicksand) {
        camState->coll_bits = 0x300;
        g_cam_collision_mask = 0x3b4;
    }
    else if (g_hero.on_ice_water) {
        camState->coll_bits = 0xd00;
        g_cam_collision_mask = 0xdb4;
    }
    else if (g_hero.in_water) {
        camState->coll_bits = 0;
        g_cam_collision_mask = 180;
    }
    else g_cam_collision_mask = camState->coll_bits|180;
}
