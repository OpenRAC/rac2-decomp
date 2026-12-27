#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/ui.h"
#include "globals/ship_trail_state.h"

/* oozla_intro_scene_update_us2, the USA v2.00 copy of oozla_intro_scene_update: the same C, where the 0xFA0
 * test also requires g_current_map_index != 0x33. kind holds 0xFA0 ahead of its compare: its longer life
 * lets loop.c hoist it in the first pass, past the threshold the new test's insns would miss. */
/* The clear proves an 80-byte state span; this view covers that span. */
typedef struct TrailCamera {
    float target[4];
    float position[4];
    float unused20;
    float distance;
    unsigned char tail[0x28];
} TrailCamera;

extern int g_current_map_index;
extern int g_oozla_intro_frame_start __attribute__((sda));
extern int g_oozla_intro_frame_end __attribute__((sda));
extern int g_beam_reset_flag_l01;
extern ScenePlaybackState g_scene_playback_state_l01;
extern TrailCamera g_beam_level_params_first_l01;

extern void ship_update_parts_us2(char *);
extern void ship_build_trail_mesh(void *);

/* Updates the Oozla intro scene objects and the trail camera each frame. */
void oozla_intro_scene_update_us2(void)
{
    int i;
    Moby *actor;
    char *trail;
    VecQuad angle;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l01.count; ++i) {
        actor = (s32 *)g_scene_playback_state_l01.objects[i];
        if (actor && actor->oclass == 0xE29) {
            actor->flags |= 0x800;
        }
        if (actor->oclass == MOBY_CLASS_PLAYER_SHIP)
            ship_update_parts_us2(actor);
        if (actor) {
            int kind = 0xFA0;

            if (actor->oclass == kind && g_current_map_index != 0x33 &&
                actor->pvars)
                math_store_angle_update_result(actor, (float *)(actor->pvars + 0xC),
                                 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
        }
    }

    if (g_current_map_index == LEVEL_OOZLA) {
        if (g_scene_playback_state_l01.selected == 1) {
            TrailCamera *camera = &g_beam_level_params_first_l01;
            g_hero.lock_moby = (s32 *)g_scene_playback_state_l01.objects[2];
            trail = (s32 *)g_scene_playback_state_l01.objects[3];
            if (g_scene_playback_state_l01.frame == g_oozla_intro_frame_start) {
                FastMemSet(camera, 0, sizeof(TrailCamera));
                g_beam_reset_flag_l01 = 1;
                camera->distance = 0.8f;
            }
            if (g_oozla_intro_frame_start < g_scene_playback_state_l01.frame &&
                g_scene_playback_state_l01.frame < g_oozla_intro_frame_end) {
                angle = 0;
                ((float *)&angle)[2] = -0.13f;
                euler_rotation_basis(g_hero.basis, &angle);
                camera->distance += (12.0f - camera->distance) * 0.07f;
                moby_transform_joint_to_world(trail, 0, camera);
                vec_scale_to_length(camera->position, g_hero.basis,
                             camera->distance);
                FastVecAdd(camera->position, camera->target,
                             camera->position);
                InitializeBoltPointChain(trail);
                beam_update_chain_points(trail);
                gfx_add_draw_callback_third(beam_draw_ribbons_level, trail);
            } else {
                g_hero.lock_moby = 0;
            }
        }
        if (g_scene_playback_state_l01.selected == 3) {
            trail = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
            gfx_add_draw_callback_first(ship_build_trail_mesh, trail);
        }
    }
}
