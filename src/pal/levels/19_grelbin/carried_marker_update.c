#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "enums/game_mode.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/save.h"

#include "pvars/carried_marker.h"
#include "pvars/warp_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern char *g_carried_marker_cam_slot __attribute__((sda));
extern float g_carried_marker_radius __attribute__((sda));
extern float g_carried_marker_override_x __attribute__((sda));
extern float g_carried_marker_override_x_alt __attribute__((sda));
extern float g_carried_marker_override_w __attribute__((sda));
extern float g_carried_marker_override_z __attribute__((sda));
extern int g_occl_fallback_mode_l19;
extern CameraSystem g_camera_l19;
extern char *cam_alloc_override_slot_pal(int);

/* Per-frame update of the carried-object marker: arms it, tracks a linked flag, and while the hero is in state 0x31 places and sizes the marker from the grabbed object's bounds. */
void carried_marker_update_pal(Moby *obj) {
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
            if (IsPointInCuboid((char *)g_camera_l19.pos, vars->cuboid_index) != 0) {
                g_occl_fallback_mode_l19 = 2;
            } else if (g_occl_fallback_mode_l19 == 2) {
                g_occl_fallback_mode_l19 = 0;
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
            g_carried_marker_cam_slot = cam_alloc_override_slot_pal(5);
            if (g_carried_marker_cam_slot == 0) {
                return;
            }
        }
        if (g_hero.ship_moby->oclass == MOBY_CLASS_GLIDER) {
            FLD(g_carried_marker_cam_slot, float, 0) = g_carried_marker_override_x;
            FLD(g_carried_marker_cam_slot, float, 0xC) = -1.0f;
            FLD(g_carried_marker_cam_slot, float, 8) = -1.0f;
        } else {
            FLD(g_carried_marker_cam_slot, float, 0) = g_carried_marker_override_x_alt;
            FLD(g_carried_marker_cam_slot, float, 0xC) = g_carried_marker_override_w;
            FLD(g_carried_marker_cam_slot, float, 8) = g_carried_marker_override_z;
        }
        FLD(g_carried_marker_cam_slot, u8, 0x1F) = 1;
        FastVecSub(g_carried_marker_cam_slot + 0x20, marker_pos, g_camera_l19.pos);
        return;
    }
    if (g_carried_marker_cam_slot != 0) {
        cam_end_override(g_carried_marker_cam_slot);
        g_carried_marker_cam_slot = 0;
    }
}

extern int g_current_game_mode_l19 __attribute__((sda));
extern u8 g_warp_trigger_flags[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l19[4] __attribute__((sda));
extern Cuboid *g_cuboids_l19[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern RequestQueue g_request_queue_l19;
extern void snd_play_indexed_pal(s32 a0);
extern void hero_reset_position_and_direction_pal(char *a0, char *a1, s32 a2, s32 a3);

/* Per-frame update for a warp trigger (class 4711). When triggered it fades the screen and moves the hero to a linked spot. (PAL version) */
void warp_trigger_update_pal(Moby *moby)
{
    WarpTriggerVars *vars = moby->pvars;
    u8 id;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        if (g_warp_trigger_flags[0] != 0) {
            DeleteMoby(moby);
        } else {
            moby_set_state(moby, 1, -1);
            moby_reset_vars_defaults(moby);
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            if (req_push_queue(&g_request_queue_l19, 0x96) != 0) {
                req_push_queue(&g_request_queue_l19, 0x14);
                req_push_queue(&g_request_queue_l19, 0x97);
                level_apply_index_for_key(moby);
                req_launch_queued(&g_request_queue_l19);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l19[1] = 1;
        if (g_current_game_mode_l19 == GAME_MODE_CUTSCENE) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (game_is_either_mode_two() == 0) {
            g_weapon_wheel_slot_seven_l19[1] = 0;
            moby_mark_flag_and_append_to_list(0x14);
            snd_play_indexed_pal(0x14);
            hero_reset_position_and_direction_pal(g_cuboids_l19[0][vars->cuboid_index].position,
                        g_cuboids_l19[0][vars->cuboid_index].rotation, 0, 1);
            moby->flags &= 0xFFFE;
            moby->in_view = 1;
            if (moby->mission != 0xFF) {
                id = moby->mission;
                if ((g_moby_group_flags[id + (g_current_map_index[0] << 4)] & 0x80) == 0)
                    moby_mark_table_entry_flagged(id);
                level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
                MemcardSave(0, -1);
            } else {
                MemcardSave(0, -1);
            }
            DeleteMoby(moby);
        }
        break;
    }
}
