#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/trail_slice_state.h"
#include "structs/camera.h"
/* todano_scene_update_events_pal, the PAL copy of todano_scene_update_events: the same C, with a level test of 0x33
   around the 0xFA0 objects' update, 1/60 becoming 0.02, the emitters' spawn counts and the
   event timers scaled to 50 Hz and the 0xFA0 update's float going to 0.07330384f (x 6/5).
   The object is read as base + i * 4 + 0x18C rather than objects[i]: without a separate
   base + 0x18C in the loop, loop.c's first pass still hoists 0xFA0 ahead of the pointer's giv
   and leaves 0x33 to the second. The emitter loop counts up, so dbra sets its counter after
   the hoisted 6. */
#include "structs/vector.h"
#include "globals/scene_playback_state.h"
#include "structs/moby.h"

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
extern int g_current_map_index[] __attribute__((sda));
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

extern void ship_update_parts_pal(void *);
extern void todano_refresh_scene_tuning(void);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern char *part_spawn_blast_effect_moby_pal(void *, void *, void *, float);
extern unsigned char *part_spawn_spinning_l00_pal(void *, void *, int);

void todano_scene_update_events_pal(void)
{
    Vec4 pos_a, pos_b, vel_buf, zero_vec;
    Vec4 *vel_ptr;
    int obj_index, emitter_index, spark_index;
    char *obj;
    char **emitter_list;

    anim_start_startup_animations();
    for (obj_index = 0; obj_index < g_scene_playback_state_l12.count; obj_index++) {
        obj = ((TrailSliceState *)((char *)&g_scene_playback_state_l12 + obj_index * 4))->objects[0];
        if (obj && ((Moby *)obj)->oclass == MOBY_CLASS_SCENE_ACTOR) {
            ((Moby *)obj)->flags |= 0x800;
        }
        if (((Moby *)obj)->oclass == MOBY_CLASS_PLAYER_SHIP) {
            ship_update_parts_pal(obj);
        }
        if (obj && ((Moby *)obj)->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index[0] != 0x33) {
            char *anim_state = ((Moby *)obj)->pvars;
            if (anim_state) {
                moby_pulse_glow(obj, anim_state + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
            }
        }
    }
    gfx_add_draw_callback_first(todano_refresh_scene_tuning, 0);

    if (g_scene_playback_state_l12.selected != 5) {
        return;
    }
    emitter_list = (char * *)&g_scene_playback_state_l12.objects[5];
    vel_ptr = &vel_buf;
    for (emitter_index = 0; emitter_index < 2; emitter_index++) {
        char *emitter = *emitter_list;

        moby_transform_joint_to_world(emitter, 3, &pos_a);
        moby_transform_joint_to_world(emitter, 5, &pos_b);
        lerp_vector(&pos_a, &pos_a, &pos_b, 0.5f);
        zero_vec.q = 0;
        zero_vec.f[2] = -(math_random_float_range(g_scene_random_min, g_scene_random_max[0]) * PAL_SPEED(PER_SEC(1)));
        vel_buf.q = zero_vec.q;
        if (g_level_frame_count_l12[0] & 1) {
            part_spawn_scaling(&pos_a, vel_ptr, g_scene_spawn_param_a, g_scene_spawn_param_b[0], PAL_FRAMES(math_random_int_range(18, 22)),
                          g_scene_spawn_param_g, -10, 1);
        } else {
            part_spawn_scaling(&pos_a, vel_ptr, g_scene_spawn_param_c[0], g_scene_spawn_param_d[0], PAL_FRAMES(math_random_int_range(20, 24)),
                          g_scene_spawn_param_h[0], -10, 1);
        }
        emitter_list++;
        part_spawn_scaling(&pos_a, vel_ptr, g_scene_spawn_param_e[0], g_scene_spawn_param_f[0], PAL_FRAMES(math_random_int_range(10, 15)),
                      g_scene_spawn_param_i[0], -10, 1);
    }

    switch (g_scene_playback_state_l12.frame) {
    case 2:
        for (obj = g_moby_pool_start_l12[0]; obj < g_moby_pool_last_l12[0]; obj += 0x100) {
            int cls = ((Moby *)obj)->oclass;
            if (cls == MOBY_CLASS_HOPPING_ENEMY || cls == MOBY_CLASS_NANOTECH_CRATE || cls == MOBY_CLASS_NANOTECH_BALL) {
                DeleteMoby(obj);
            }
        }
        break;
    case 0x603:
        g_camera_l12.shake[2].amplitude = 0.5f;
        g_camera_l12.shake[2].frames = 37;
        g_camera_l12.shake[0].frames_max = 0;
        moby_transform_joint_to_world(g_scene_playback_state_l12.objects[4], 0, &pos_a);
        SpawnExplosion_pal(&pos_a, 1, 25, 20, 20, 20, 45, 1, 0.666f, 20.0f, 1, 1, 0, 0);
        break;
    case 0x6F5:
        g_camera_l12.shake[2].amplitude = 0.5f;
        g_camera_l12.shake[2].frames = 50;
        g_camera_l12.shake[0].frames_max = 0;
        vec_scale_to_length(&pos_a, g_camera_l12.matrix[0], 4.0f);
        FastVecAdd(&pos_a, &pos_a, g_camera_l12.pos);
        vec_scale_to_length(&pos_b, g_camera_l12.matrix[0], -1.0f);
        part_spawn_blast_effect_moby_pal(g_scene_playback_state_l12.objects[2], &pos_a, &pos_b, 0.0f);
        break;
    case 0x8D2:
        g_camera_l12.shake[2].amplitude = 0.5f;
        pos_a.q = 0;
        pos_a.f[0] = 4.0f;
        pos_a.f[1] = -1.0f;
        pos_a.f[2] = 1.0f;
        g_camera_l12.shake[2].frames = 37;
        g_camera_l12.shake[0].frames_max = 0;
        matrix_mul_vec3(&pos_a, &pos_a, g_camera_l12.matrix[0]);
        FastVecAdd(&pos_a, &pos_a, g_camera_l12.pos);
        SpawnExplosion_pal(&pos_a, 1, 25, 20, 20, 20, 45, 1, 0.666f, 20.0f, 1, 1, 0, 0);
        for (spark_index = 24; spark_index >= 0; spark_index--) {
            qcopy(&pos_b, &pos_a);
            vec_add_random_offset(&pos_b, 0.3f);
            FastVecSub(vel_ptr, &pos_b, &pos_a);
            vec_scale_to_length(vel_ptr, vel_ptr, math_random_float_range(0.0f, 1.0f) * PAL_SPEED(PER_SEC(1)));
            part_spawn_spinning_l00_pal(&pos_b, vel_ptr, 250);
        }
        break;
    }
}
