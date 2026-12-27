/* level_script_update_pal, the PAL copy of level_script_update: the same C, where each level timer
 * takes the 5/6 scale at its use, 0x37 becomes 0x2E and 0x46 becomes 0x3A. The 0xFA0 test takes
 * USA v2.00's `g_current_map_index != 0x33` and `wanted`. */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/camera.h"
/* Measured level-state prefix; no full allocation size is inferred. */
extern ScenePlaybackState g_scene_playback_state_l20;
extern u32 g_current_map_index;
typedef struct {
    Vec4 origin, point;
    float unknown20, scale;
} YeedilCameraPrefix;
extern YeedilCameraPrefix g_beam_level_params_second_l20;
extern CameraSystem g_camera_l20;
extern int g_level_script_state_limit __attribute__((sda));
extern int g_level_script_lower_a __attribute__((sda));
extern int g_level_script_upper_a __attribute__((sda));
extern int g_level_script_lower_b __attribute__((sda));
extern int g_level_script_upper_b __attribute__((sda));
extern Vec4 g_level_script_offset_vec SDATA(D_L20_001A9420);
extern int g_beam_reset_flag_l20[] __attribute__((sda));
extern void anim_start_startup_animations(void *);
extern void *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
/* Runs the Yeedil level script each frame. It tweaks some objects in the level and moves the camera for the cutscene steps. (PAL: 50 Hz timings) */
void level_script_update_pal(void *incoming)
{
    int lower, upper;
    void *target;
    /* 29FC20 uses the fourth row at output+0x30; 83678 copies only
    * the first three rows. The same workspace later holds one vector. */
    Vec4 matrix[4], work, offset;
    float value;
    anim_start_startup_animations(incoming);
    {
        int i;
        for (i = 0; i < g_scene_playback_state_l20.count; ++i) {
            Moby *object;
            object = (void *)g_scene_playback_state_l20.objects[i];
            if (object && object->oclass == 0xE29 /* moby class 3625 */)
                object->flags |= 0x800;
            if (object->oclass == 0xD54 /* moby class 3412 */)
                UpdateEquipmentPieces(object);
            if (object) {
                int wanted = MOBY_CLASS_TV_SCREENS;
                if (object->oclass == wanted && g_current_map_index != 0x33 && object->pvars)
                    math_store_angle_update_result(object,(float *)(object->pvars+0xC),
                                      0x80AAAAD2,0x80396464,0.07330384f);
            }
        }
    }
    if (g_current_map_index != LEVEL_YEEDIL) return;
    if ((u32)(g_scene_playback_state_l20.selected-4) < 2) {
        {
            Hero *hero = (Hero *)&g_hero;
            int owner = (int)g_scene_playback_state_l20.objects[4];
            *(int *)&hero->lock_moby = owner;
            if (g_scene_playback_state_l20.selected == 4) {
                *(int *)&hero->lock_moby = (int)g_scene_playback_state_l20.objects[10];
                target = (void *)g_scene_playback_state_l20.objects[11];
                lower = PAL_FRAMES(g_level_script_lower_a);
                upper = PAL_FRAMES(g_level_script_upper_a);
            } else {
                /* Same value as the store above. It leaves no instruction of its
                 * own, but it keeps owner live into this arm. */
                *(int *)&hero->lock_moby = owner;
                lower = PAL_FRAMES(g_level_script_lower_b);
                target = (void *)g_scene_playback_state_l20.objects[7];
                upper = PAL_FRAMES(g_level_script_upper_b);
            }
            {
                YeedilCameraPrefix *camera = &g_beam_level_params_second_l20;
                if (g_scene_playback_state_l20.frame == lower) {
                    FastMemSet(camera,0,0x50);
                    g_beam_reset_flag_l20[0] = 1;
                    camera->scale = 0.8f;
                }
                if (lower < g_scene_playback_state_l20.frame && g_scene_playback_state_l20.frame < upper) {
                    moby_transform_joint_point(target,0,matrix);
                    copy_matrix3x4((unsigned char *)g_hero.basis[0],matrix);
                    value = camera->scale;
                    value += (12.0f-value)*PAL_SPEED(0.07f);
                    camera->scale = value;
                    moby_transform_joint_to_world(target,0,camera);
                    vec_scale_to_length(&camera->point,(unsigned char *)g_hero.basis[0],camera->scale);
                    FastVecAdd(&camera->point,camera,&camera->point);
                    InitializeBoltPointChain(target);
                    beam_update_chain_points(target);
                    gfx_add_draw_callback_third(beam_draw_ribbons_level,target);
                    if (g_scene_playback_state_l20.selected == 5 && g_scene_playback_state_l20.frame == upper-1) {
                        offset.q = 0;
                        offset.f[0] = 18.0f; offset.f[1] = -2.5f; offset.f[2] = 1.0f;
                        matrix_mul_vec3(&offset,&offset,(unsigned char *)g_camera_l20.matrix[0]);
                        FastVecAdd(&offset,&offset,(unsigned char *)g_camera_l20.pos);
                        FastVecSub(&work,(unsigned char *)g_camera_l20.pos,&offset);
                        vec_scale_to_length(&work,&work,1.0f);
                        part_spawn_blast_effect_moby((void *)g_hero.lock_moby,&offset,&work,0.0f);
                    }
                } else g_hero.lock_moby = 0;
            }
        }
    }
    {
        int i;
        Moby *object;
        if ((u32)(g_scene_playback_state_l20.selected-2) < 3) {
            for (i = 0; i < g_scene_playback_state_l20.count; ++i) {
                u16 word;
                object = (void *)g_scene_playback_state_l20.objects[i];
                word = object->oclass;
                if ((u32)(word-MOBY_CLASS_MEGACORP_TROOPER_TORSO) < 2) {
                    object->parts_left = word = (s16)word == MOBY_CLASS_MEGACORP_TROOPER_LEGS ? 15 : 0x3FF;
                }
                if (object->oclass == 0xCE0 /* moby class 3296 */) {
                    /* Set ahead of the load: with the division in the loop only its
                     * longer life lets loop.c move it out in the first pass. */
                    int wanted = 3;
                    if (g_scene_playback_state_l20.selected != wanted || g_scene_playback_state_l20.frame < PAL_FRAMES(g_level_script_state_limit))
                        EmitScaledObjectParticles(object);
                }
            }
        }
        if (g_scene_playback_state_l20.selected == 3) {
            /* The second division's result is unused, so flow deletes its div. Its zero-divide
             * guard stays and prints nothing (mips.md div_trap: a guard anti-dependent on an
             * earlier guard). As the last guard before the branch it stops reorg merging this
             * branch's `ld $s0` slot into the slot of the mode test. */
            int divisor = 6;
            int limit = (g_level_script_state_limit * 5 + 2) / divisor;
            int state = g_scene_playback_state_l20.frame;
            int unused = (g_level_script_state_limit * 5 + 2) / divisor;
            if (state == limit) {
                qcopy(matrix,(u8 *)(void *)g_scene_playback_state_l20.objects[3]+0x10);
                FastVecAdd(matrix,matrix,&g_level_script_offset_vec);
                SpawnExplosion(matrix,0,0x19,0x14,0x14,0x14,0x2D,1,1.0f,20.0f,1,1,0,0);
                g_camera_l20.shake[0].amplitude = 0.09f;
                g_camera_l20.shake[0].frames = 0x2E;
                g_camera_l20.shake[2].amplitude = 0.08f;
                g_camera_l20.shake[2].frames = 0x3A;
                g_camera_l20.shake[0].frames_max = 0;
            }
        }
    }
}
