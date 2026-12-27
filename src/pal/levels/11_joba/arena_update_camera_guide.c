#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/camera.h"

extern u8 *arena_get_center_point(u8 *);
extern const f32 g_arena_camera_guide_a_x __attribute__((sda));
extern const f32 g_arena_camera_guide_a_y __attribute__((sda));
extern const f32 g_arena_camera_guide_a_z __attribute__((sda));
extern const f32 g_arena_camera_guide_b_x __attribute__((sda));
extern const f32 g_arena_camera_guide_b_y __attribute__((sda));
extern const f32 g_arena_camera_guide_b_z __attribute__((sda));
extern const f32 g_arena_camera_guide_c_x __attribute__((sda));
extern const f32 g_arena_camera_guide_c_y __attribute__((sda));
extern const f32 g_arena_camera_guide_c_z __attribute__((sda));
extern const f32 g_arena_camera_guide_d_x __attribute__((sda));
extern const f32 g_arena_camera_guide_d_y __attribute__((sda));
extern const f32 g_arena_camera_guide_d_z __attribute__((sda));
extern const f32 g_arena_camera_guide_e_x __attribute__((sda));
extern const f32 g_arena_camera_guide_e_y __attribute__((sda));
extern const f32 g_arena_camera_guide_e_z __attribute__((sda));
extern void *cam_alloc_override_slot_pal(s32);

/* Keeps the arena camera guide point: allocated while the object is in state 8 or 9 and moved to a
   point that depends on the fighter being shown, released otherwise. */
void arena_update_camera_guide_pal(Moby *obj) {
    JobaArenaVars *s = obj->pvars;

    if (obj->state == 8 || obj->state == 9) {
        if (((f32 *)s->camera_guide) == 0) {
            ((f32 *)s->camera_guide) = cam_alloc_override_slot_pal(5);
        } else if ((void *)s->target != 0) {
            if (s->watched_enemy == 0) {
                (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_a_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_a_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_a_z);
                return;
            }
            if (*(s16 *)((s->watched_enemy) + 0xAA) == 0xD4A)
                (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_c_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_c_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_c_z);
            if (*(s16 *)((s->watched_enemy) + 0xAA) == 0xD4B)
                (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_e_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_e_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_e_z);
            else if (*(s16 *)((s->watched_enemy) + 0xAA) == 0xB3A)
                (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_d_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_d_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_d_z);
        } else if (obj->state == 9) {
            (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_b_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_b_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_b_z);
            if (g_hero.motion.pos[2] > ((f32 *)arena_get_center_point(obj))[2] + 16.0f) {
                if (obj->state_time < 417)
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG(10), 0.0f);
                else
                    follow_camera_turn_to_point_at(arena_get_center_point(obj), DEG_PER_SEC(30), 0.0f);
            }
        } else {
            (((f32 *)s->camera_guide)[0] = g_arena_camera_guide_a_x, ((f32 *)s->camera_guide)[1] = g_arena_camera_guide_a_y, ((f32 *)s->camera_guide)[2] = g_arena_camera_guide_a_z);
        }
    } else {
        cam_end_override(((f32 *)s->camera_guide));
        ((f32 *)s->camera_guide) = 0;
    }
}
