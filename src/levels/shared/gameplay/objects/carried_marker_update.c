#include "common.h"
#include "pvars/carried_marker.h"
#include "structs/moby.h"
#include "structs/hero.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

extern char *g_carried_marker_cam_slot __attribute__((sda));
extern float g_carried_marker_radius __attribute__((sda));
extern float g_carried_marker_override_x __attribute__((sda));
extern float g_carried_marker_override_x_alt __attribute__((sda));
extern float g_carried_marker_override_w __attribute__((sda));
extern float g_carried_marker_override_z __attribute__((sda));
extern int g_carried_marker_state;
extern char g_hero_origin_vec[];

extern int IsPointInCuboid(char *, int);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void FastVecAdd(float *, float *, char *);
extern char *cam_alloc_override_slot(int);
extern void cam_end_override(char *);
extern void FastVecSub(char *, float *, char *);

/* Per-frame update of the carried-object marker: arms it, tracks markerOffset linked flag, and while the hero is in state 0x31 places and sizes the marker from the grabbed object's bounds. */
void carried_marker_update(Moby *obj) {
    float marker_offset[4];
    float marker_pos[4];
    Moby *held_object;

    CarriedMarkerVars *vars = obj->pvars;

    switch (obj->state) {
    case 0:
        g_carried_marker_cam_slot = 0;
        obj->state = 1;
        obj->update_dist = 0xFF;
        return;
    case 1:
        if (vars->cuboid_index != -1) {
            if (IsPointInCuboid(g_hero_origin_vec, vars->cuboid_index) != 0) {
                g_carried_marker_state = 2;
            } else if (g_carried_marker_state == 2) {
                g_carried_marker_state = 0;
            }
        }
        break;
    default:
        return;
    }
    if (g_hero.state.current == HERO_STATE_RIDE && (held_object = g_hero.ship_moby) != 0) {
        vec_build_spherical_offset(marker_offset, g_carried_marker_radius, held_object->rot[2], -held_object->rot[1] * 0.5f);
        FastVecAdd(marker_pos, marker_offset, g_hero.ship_moby->position);
        if (g_carried_marker_cam_slot == 0) {
            g_carried_marker_cam_slot = cam_alloc_override_slot(5);
            if (g_carried_marker_cam_slot == 0) {
                return;
            }
        }
        if (FLD((char *)g_hero.ship_moby, s16, 0xAA) == MOBY_CLASS_GLIDER) {
            FLD(g_carried_marker_cam_slot, float, 0) = g_carried_marker_override_x;
            FLD(g_carried_marker_cam_slot, float, 0xC) = -1.0f;
            FLD(g_carried_marker_cam_slot, float, 8) = -1.0f;
        } else {
            FLD(g_carried_marker_cam_slot, float, 0) = g_carried_marker_override_x_alt;
            FLD(g_carried_marker_cam_slot, float, 0xC) = g_carried_marker_override_w;
            FLD(g_carried_marker_cam_slot, float, 8) = g_carried_marker_override_z;
        }
        FLD(g_carried_marker_cam_slot, u8, 0x1F) = 1;
        FastVecSub(g_carried_marker_cam_slot + 0x20, marker_pos, g_hero_origin_vec);
        return;
    }
    if (g_carried_marker_cam_slot != 0) {
        cam_end_override(g_carried_marker_cam_slot);
        g_carried_marker_cam_slot = 0;
    }
}
