#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/camera.h"

extern u8 *arena_get_center_point(u8 *);
extern const f32 g_joba_arena_cam_a_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_a_height __attribute__((sda));
extern const f32 g_joba_arena_cam_a_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_b_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_b_height __attribute__((sda));
extern const f32 g_joba_arena_cam_b_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_c_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_c_height __attribute__((sda));
extern const f32 g_joba_arena_cam_c_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_d_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_d_height __attribute__((sda));
extern const f32 g_joba_arena_cam_d_z_ofs __attribute__((sda));
extern const f32 g_joba_arena_cam_e_dist __attribute__((sda));
extern const f32 g_joba_arena_cam_e_height __attribute__((sda));
extern const f32 g_joba_arena_cam_e_z_ofs __attribute__((sda));
extern void *cam_alloc_override_slot_pal(s32);

/* Keeps the arena camera guide point: allocated while the object is in state 8 or 9 and moved to a
   point that depends on the fighter being shown, released otherwise. */
void arena_update_camera_guide_pal(Moby *obj) {
    JobaArenaVars *s = obj->pvars;

    if (obj->state == 8 || obj->state == 9) {
        if (s->camera_guide == 0) {
            s->camera_guide = cam_alloc_override_slot_pal(5);
        } else if ((void *)s->boss != 0) {
            if (s->watched_enemy == 0) {
                (s->camera_guide->dist = g_joba_arena_cam_a_dist, s->camera_guide->height = g_joba_arena_cam_a_height, s->camera_guide->z_ofs = g_joba_arena_cam_a_z_ofs);
                return;
            }
            if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_ROTOR_GROUP_STATE)
                (s->camera_guide->dist = g_joba_arena_cam_c_dist, s->camera_guide->height = g_joba_arena_cam_c_height, s->camera_guide->z_ofs = g_joba_arena_cam_c_z_ofs);
            if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_TUMBLE_AND_FIRE_STATES)
                (s->camera_guide->dist = g_joba_arena_cam_e_dist, s->camera_guide->height = g_joba_arena_cam_e_height, s->camera_guide->z_ofs = g_joba_arena_cam_e_z_ofs);
            else if (((Moby *)(s->watched_enemy))->oclass == MOBY_CLASS_ARACHNOID)
                (s->camera_guide->dist = g_joba_arena_cam_d_dist, s->camera_guide->height = g_joba_arena_cam_d_height, s->camera_guide->z_ofs = g_joba_arena_cam_d_z_ofs);
        } else if (obj->state == 9) {
            (s->camera_guide->dist = g_joba_arena_cam_b_dist, s->camera_guide->height = g_joba_arena_cam_b_height, s->camera_guide->z_ofs = g_joba_arena_cam_b_z_ofs);
            if (g_hero.motion.pos[2] > ((f32 *)arena_get_center_point(obj))[2] + 16.0f) {
                if (obj->state_time < 417)
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG(10), 0.0f);
                else
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG_PER_SEC(30), 0.0f);
            }
        } else {
            (s->camera_guide->dist = g_joba_arena_cam_a_dist, s->camera_guide->height = g_joba_arena_cam_a_height, s->camera_guide->z_ofs = g_joba_arena_cam_a_z_ofs);
        }
    } else {
        cam_end_override(((f32 *)s->camera_guide));
        s->camera_guide = 0;
    }
}
