#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/camera.h"
#include "globals/cutscene_state.h"

extern ScenePlaybackState g_scene_playback_state_l19;
extern CameraSystem g_camera_l19;
/* Separate scalars: only a plain symbol operand is one instruction to cc1, so
 * only these reach the delay slots where retail has their $gp forms. */
extern int g_current_map_index MACRO_ADDR;
extern char *g_cutscene_actor_ptr MACRO_ADDR;
extern Vec4 g_cutscene_offset_vec MACRO_ADDR;
extern float g_cutscene_offset_y MACRO_ADDR;
extern float g_cutscene_accum_rate_a MACRO_ADDR;
extern float g_cutscene_accum_rate_b MACRO_ADDR;
extern float g_cutscene_accum_a MACRO_ADDR;
extern float g_cutscene_accum_b MACRO_ADDR;
extern int g_cutscene_frame MACRO_ADDR;
extern Vec4 g_zero_vector_l19 MACRO_ADDR;
extern int FastTweenColor(float, int, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern u8 *part_spawn_fading_drift(void *, void *, int, int, int, int, int, float, float, float, int);
extern u8 *part_spawn_size_changing(void *, void *, int, int, int, int, int, float, float, float, int);
extern void part_spawn_growing_puff(void *, void *, int, int, float, int);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(char *, char *, char *);

/* UpdateCutsceneEffects_us2, the USA v2.00 copy of UpdateCutsceneEffects: the same C,
 * with the actor 4000 effect left out in level 51. */
/* Runs the cutscene effects: marks some actors and spawns sparks and bursts at set frames of the scene (USA v2.00 copy). */
void UpdateCutsceneEffects_us2(void)
{
    Vec4 position, direction, axis;
    Moby *actor;
    int i;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l19.count; i++) {
        actor = g_scene_playback_state_l19.objects[i];
        if (actor && actor->oclass == MOBY_CLASS_SCENE_ACTOR)
            actor->flags |= 0x800;
        /* Retail makes this test without a null check: it also reads an
         * empty slot. */
        if (actor->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts(actor);
        if (actor) {
            /* Held in a local: its longer life makes the first loop pass hoist
             * it, ahead of the items pointer. The level's 51 waits for the
             * second pass and lands after that pointer, as in retail. */
            int id = 4000;
            if (actor->oclass == id && g_current_map_index != 51 && actor->pvars)
                moby_pulse_glow(actor, (float *)(actor->pvars + 0xc), 0x80aaaad2, 0x80396464, PER_SEC(DEG(210)));
        }
    }
    if (g_current_map_index == LEVEL_GRELBIN) {
        if (g_scene_playback_state_l19.selected == 4) {
            int frame = g_scene_playback_state_l19.frame;
            if (frame == 1) {
                g_cutscene_actor_ptr = g_scene_playback_state_l19.objects[3];
                g_cutscene_offset_y = 3.5f;
                g_cutscene_accum_rate_a = 11.0f;
                g_cutscene_accum_rate_b = 10.7f;
                g_cutscene_accum_a = 0.0f;
                g_cutscene_accum_b = 0.0f;
                g_cutscene_frame = frame;
            }
            g_cutscene_offset_vec.q = *(VecQuad *)(g_cutscene_actor_ptr + 0x10);
            if (frame == 750) {
                g_camera_l19.shake[0].amplitude = 1.0f;
                g_camera_l19.shake[0].frames = 15;
                g_camera_l19.shake[0].frames_max = 0;
            }
            if (g_scene_playback_state_l19.frame >= 750 && g_scene_playback_state_l19.frame <= 770) {
                g_cutscene_accum_b += g_cutscene_accum_rate_b;
                if (g_cutscene_accum_b >= 1.0f) {
                    do {
                        int color;
                        float angle;
                        direction.q = 0;
                        direction.f[0] = 0.72f;
                        direction.f[1] = -0.72f;
                        direction.f[3] = 1.0f;
                        color = ((u32)math_random_int_range(96, 128) << 16) | 0x1e00;
                        position.f[0] = 0.0f;
                        position.f[1] = g_cutscene_offset_y * math_random_float_range(0.9f, 1.1f);
                        position.f[2] = 0.0f;
                        position.f[3] = 1.0f;
                        angle = math_random_float_range(0.0f, 2 * PI);
                        math_apply_axis_rotation_to_quat(&position, &position, &direction, angle);
                        FastVecAdd((char *)&position, (char *)&position, (char *)&g_cutscene_offset_vec);
                        vec_scale_to_length(&direction, &direction, math_random_float_range(1.5f, 2.5f));
                        FastVecAdd((char *)&position, (char *)&position, (char *)&direction);
                        FastVecAdd((char *)&position, (char *)&position, (char *)&direction);
                        g_cutscene_accum_b -= 1.0f;
                        {
                            int life = math_random_int_range(4, 8);
                            float speed = math_random_float_range(0.6f, 0.8f) * 210000.0f;
                            part_spawn_fading_drift(&position, &g_zero_vector_l19, 24, color, life, 128, 32, speed, 21000.0f, 0.0f, 0);
                        }
                        {
                            int life = math_random_int_range(4, 8);
                            float speed = math_random_float_range(0.6f, 0.8f) * 210000.0f;
                            int style = math_random_int_range(1, 7);
                            part_spawn_fading_drift(&position, &g_zero_vector_l19, 24, color, life, 128, 32, speed, 21000.0f, 0.0f, style);
                        }
                    } while (g_cutscene_accum_b >= 1.0f);
                }
            }
            if (g_scene_playback_state_l19.frame >= 761 && g_scene_playback_state_l19.frame <= 839) {
                g_cutscene_accum_a += g_cutscene_accum_rate_a;
                if (g_cutscene_accum_a >= 1.0f) {
                    do {
                        int color, life, style;
                        float speed, other, angle;
                        color = FastTweenColor(math_random_float_range(0.0f, 1.0f), 0x803c14, 0x400000);
                        position.f[0] = 0.0f;
                        position.f[1] = 0.0f;
                        position.f[2] = g_cutscene_offset_y * -0.8f;
                        position.f[3] = 1.0f;
                        direction.f[0] = 1.0f;
                        direction.f[1] = 0.0f;
                        direction.f[2] = 0.0f;
                        direction.f[3] = 1.0f;
                        /* Retail never writes axis.f[0] before this rotation. */
                        axis.f[1] = 0.0f;
                        axis.f[2] = 1.0f;
                        axis.f[3] = 1.0f;
                        math_apply_axis_rotation_to_quat(&direction, &direction, &axis, math_random_float_range(0.0f, 2 * PI));
                        angle = math_random_float_range(0.0f, PI / 2);
                        math_apply_axis_rotation_to_quat(&position, &position, &direction, angle);
                        FastVecAdd((char *)&position, (char *)&position, (char *)&g_cutscene_offset_vec);
                        life = math_random_int_range(22, 55);
                        style = math_random_int_range(0, 10);
                        speed = math_random_float_range(0.5f, 1.0f) * 21000.0f;
                        other = math_random_float_range(0.7f, 1.0f) * 21000.0f;
                        part_spawn_size_changing(&position, &g_zero_vector_l19, life, color, style, 128, 0, speed, other, 0.0033333334f, 3);
                        g_cutscene_accum_a -= 1.0f;
                    } while (g_cutscene_accum_a >= 1.0f);
                }
            }
        }
        if (g_current_map_index == LEVEL_GRELBIN && g_scene_playback_state_l19.selected == 5 && g_scene_playback_state_l19.frame == 1375) {
            char *burstActor = g_scene_playback_state_l19.objects[4];
            int n;
            for (n = 0; n < 47; n++) {
                int color, style, life, red, gray, high;
                float speed, angle, pitch, radius;
                radius = math_random_float_range(0.0f, 0.37f);
                angle = math_random_angle();
                pitch = math_random_angle();
                vec_build_spherical_offset(direction.f, radius, angle, pitch);
                FastVecAdd((char *)&direction, (char *)&direction, burstActor + 0x10);
                radius = math_random_float_range(PER_SEC(0.37f), PER_SEC_SQ(84));
                angle = math_random_angle();
                pitch = math_random_angle();
                vec_build_spherical_offset(position.f, radius, angle, pitch);
                red = math_random_int_range(47, 87);
                gray = math_random_int_range(100, 220);
                speed = math_random_float_range(70000.0f, 150000.0f);
                /* Built in two steps: as one expression cc1 regroups the four
                 * terms and shares an OR with style, unlike retail. */
                high = (red << 24) | (gray << 16) | (gray << 8);
                color = high | gray;
                style = (gray << 16) | (gray << 8) | gray;
                life = math_random_int_range(13, 42);
                part_spawn_growing_puff(&direction, &position, color, style, speed, life);
            }
        }
    }
}
