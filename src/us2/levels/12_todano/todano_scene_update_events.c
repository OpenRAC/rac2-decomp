#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/trail_slice_state.h"
#include "structs/camera.h"

/* todano_scene_update_events_us2, the USA v2.00 copy of todano_scene_update_events: the same C, with the event
   gate g_current_map_index != 0x33 added to the class 0xFA0 test (as the PAL copies have it). The element
   address computed before the 0x18C offset spares loop.c one hoist, so 0xFA0 still moves in its
   first pass, ahead of the strength-reduced pointer, while 0x33 waits for the second. */

/* Per-frame Todano scene update: flag, refresh or rotate the tracked objects, register the
   tuning callback, then, in mode 5, emit effects at the two emitters and run the current event.
   The state pointer is a local set after the callback registration; it crosses no call, so
   sched1 keeps its set after the call (its anti-dependence persists into sched2), and the
   block-local emitter object in the loop gives it a preference for $s0. */

extern ScenePlaybackState g_scene_playback_state_l12;

extern CameraSystem g_camera_l12;

extern char *g_moby_pool_start_l12[] __attribute__((sda));
extern char *g_moby_pool_last_l12[] __attribute__((sda));
extern int g_level_frame_count_l12[] __attribute__((sda));
extern int g_current_map_index;
extern float g_scene_random_min __attribute__((sda));
extern float g_scene_random_max[] __attribute__((sda));
extern int g_scene_spawn_param_a __attribute__((sda));
extern int g_scene_spawn_param_g __attribute__((sda));
extern int g_scene_spawn_param_b[] __attribute__((sda));
extern int g_scene_spawn_param_c[] __attribute__((sda));
extern int g_scene_spawn_param_d[] __attribute__((sda));
extern int g_scene_spawn_param_e[] __attribute__((sda));
extern int g_scene_spawn_param_f[] __attribute__((sda));
extern int g_scene_spawn_param_i[] __attribute__((sda));
extern int g_scene_spawn_param_h[] __attribute__((sda));

extern void UpdateEquipmentPieces_us2(void *);
extern void todano_refresh_scene_tuning(void);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern unsigned char *part_l00_spawn_spinning(void *, void *, int);

/* Todano cutscene scene update (runs every frame). It marks and refreshes the scene objects, and in mode 5 it sprays effects from the two emitters and runs the current story event. (USA v2.00) */
void todano_scene_update_events_us2(void)
{
    Vec4 a, b, c, d;
    Vec4 *velocity;
    int i, j, k;
    char *obj;
    char **entries;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l12.count; i++) {
        char *slot = (char *)((u8 *)&g_scene_playback_state_l12 + (i) * 4);

        obj = *(char **)(slot + 0x18C);
        if (obj && *(short *)(obj + 0xAA) == 0xE29) {
            *(unsigned short *)(obj + 0x34) |= 0x800;
        }
        if (*(short *)(obj + 0xAA) == 0xD54) {
            UpdateEquipmentPieces_us2(obj);
        }
        if (obj && *(short *)(obj + 0xAA) == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            char *p = *(char **)(obj + 0x68);
            if (p) {
                math_store_angle_update_result(obj, p + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    gfx_add_draw_callback_first(todano_refresh_scene_tuning, 0);

    if (g_scene_playback_state_l12.selected != 5) {
        return;
    }
    entries = (char * *)&g_scene_playback_state_l12.objects[5];
    velocity = &c;
    for (j = 1; j >= 0; j--) {
        char *emitter = *entries;

        moby_transform_joint_to_world(emitter, 3, &a);
        moby_transform_joint_to_world(emitter, 5, &b);
        lerp_vector(&a, &a, &b, 0.5f);
        d.q = 0;
        d.f[2] = -(math_random_float_range(g_scene_random_min, g_scene_random_max[0]) * PER_SEC(1));
        c.q = d.q;
        if (g_level_frame_count_l12[0] & 1) {
            part_spawn_scaling(&a, velocity, g_scene_spawn_param_a, g_scene_spawn_param_b[0], math_random_int_range(18, 22),
                          g_scene_spawn_param_g, -10, 1);
        } else {
            part_spawn_scaling(&a, velocity, g_scene_spawn_param_c[0], g_scene_spawn_param_d[0], math_random_int_range(20, 24),
                          g_scene_spawn_param_h[0], -10, 1);
        }
        entries++;
        part_spawn_scaling(&a, velocity, g_scene_spawn_param_e[0], g_scene_spawn_param_f[0], math_random_int_range(10, 15),
                      g_scene_spawn_param_i[0], -10, 1);
    }

    switch (g_scene_playback_state_l12.frame) {
    case 2:
        for (obj = g_moby_pool_start_l12[0]; obj < g_moby_pool_last_l12[0]; obj += 0x100) {
            int cls = *(short *)(obj + 0xAA);
            if (cls == 0x11EB || cls == 0x1F5 || cls == 0x326) {
                DeleteMoby(obj);
            }
        }
        break;
    case 0x603:
        g_camera_l12.shake[2].amplitude = 0.5f;
        g_camera_l12.shake[2].frames = 45;
        g_camera_l12.shake[0].frames_max = 0;
        moby_transform_joint_to_world(g_scene_playback_state_l12.objects[4], 0, &a);
        SpawnExplosion(&a, 1, 25, 20, 20, 20, 45, 1, 0.666f, 20.0f, 1, 1, 0, 0);
        break;
    case 0x6F5:
        g_camera_l12.shake[2].amplitude = 0.5f;
        g_camera_l12.shake[2].frames = 60;
        g_camera_l12.shake[0].frames_max = 0;
        vec_scale_to_length(&a, g_camera_l12.matrix[0], 4.0f);
        FastVecAdd(&a, &a, g_camera_l12.pos);
        vec_scale_to_length(&b, g_camera_l12.matrix[0], -1.0f);
        part_spawn_blast_effect_moby(g_scene_playback_state_l12.objects[2], &a, &b, 0.0f);
        break;
    case 0x8D2:
        g_camera_l12.shake[2].amplitude = 0.5f;
        a.q = 0;
        a.f[0] = 4.0f;
        a.f[1] = -1.0f;
        a.f[2] = 1.0f;
        g_camera_l12.shake[2].frames = 45;
        g_camera_l12.shake[0].frames_max = 0;
        matrix_mul_vec3(&a, &a, g_camera_l12.matrix[0]);
        FastVecAdd(&a, &a, g_camera_l12.pos);
        SpawnExplosion(&a, 1, 25, 20, 20, 20, 45, 1, 0.666f, 20.0f, 1, 1, 0, 0);
        for (k = 24; k >= 0; k--) {
            qcopy(&b, &a);
            vec_add_random_offset(&b, 0.3f);
            FastVecSub(velocity, &b, &a);
            vec_scale_to_length(velocity, velocity, math_random_float_range(0.0f, 1.0f) * PER_SEC(1));
            part_l00_spawn_spinning(&b, velocity, 300);
        }
        break;
    }
}
