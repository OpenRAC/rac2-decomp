#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/render.h"
#include "game/ui.h"
#include "globals/ship_trail_state.h"

/* oozla_intro_scene_update_pal, the PAL copy of oozla_intro_scene_update: the same C, where the frame limits take the
   50 Hz scale, the step and angle constants change, and the third actor test also requires g_current_map_index != 0x33. */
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

extern void update_equipment_pieces_pal(char *);
extern void initialize_bolt_point_chain_pal(char *);
extern void beam_update_chain_points_pal(char *);
extern void beam_draw_ribbons_level_pal(void *);
extern void ship_build_trail_mesh(void *);

/* Per-frame update of the Oozla intro scene: sets up the scene objects and moves the ship trail camera (PAL: 50 Hz frame limits). */
void oozla_intro_scene_update_pal(void)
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
            update_equipment_pieces_pal(actor);
        if (actor) {
            int kind = 0xFA0; /* MOBY_CLASS_TV_SCREENS */
            if (actor->oclass == kind && g_current_map_index != 0x33 && actor->pvars)
                math_store_angle_update_result(actor, (float *)(actor->pvars + 0xC),
                                 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }

    if (g_current_map_index == LEVEL_OOZLA) {
        if (g_scene_playback_state_l01.selected == 1) {
            TrailCamera *camera = &g_beam_level_params_first_l01;
            g_hero.lock_moby = (s32 *)g_scene_playback_state_l01.objects[2];
            trail = (s32 *)g_scene_playback_state_l01.objects[3];
            if (g_scene_playback_state_l01.frame == PAL_FRAMES(g_oozla_intro_frame_start)) {
                FastMemSet(camera, 0, sizeof(TrailCamera));
                g_beam_reset_flag_l01 = 1;
                camera->distance = 0.8f;
            }
            if (PAL_FRAMES(g_oozla_intro_frame_start) < g_scene_playback_state_l01.frame &&
                g_scene_playback_state_l01.frame < PAL_FRAMES(g_oozla_intro_frame_end)) {
                angle = 0;
                ((float *)&angle)[2] = -0.13f;
                euler_rotation_basis(g_hero.basis, &angle);
                camera->distance += (12.0f - camera->distance) * PAL_SPEED(0.07f);
                moby_transform_joint_to_world(trail, 0, camera);
                vec_scale_to_length(camera->position, g_hero.basis,
                             camera->distance);
                FastVecAdd(camera->position, camera->target,
                             camera->position);
                initialize_bolt_point_chain_pal(trail);
                beam_update_chain_points_pal(trail);
                gfx_add_draw_callback_third(beam_draw_ribbons_level_pal, trail);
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
