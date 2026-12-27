#include "moby_classes.h"
#include "names.h"
/* damosel_update_timed_explosions_pal, the PAL copy of UpdateDamoselTimedExplosions: per-frame update of Damosel's scene.
 * The object scan is the one in feltzin_init_scene_objects, with a level test added to its last case; then,
 * in mode 4, a 13-entry table sets off an explosion, with an optional camera shake, when the scene
 * timer reaches an entry's time, scaled for 50 Hz.
 *
 * Unlike the USA copy this one needs no -fmove-all-movables: the scale makes the spot loop too long
 * for loop.c to hoist everything, and retail stops at 0.08f, leaving 58 and 0.07f in the loop.  That
 * takes the shake stores in channel order, and the scene, table and id locals, whose longer
 * lifetimes let loop.c hoist those values in its first pass. */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "globals/scene_movables_state.h"
#include "globals/moby_table_end.h"
#include "globals/explosion_spots.h"

extern ScenePlaybackState g_scene_playback_state_l18;
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l18 MACRO_ADDR;
extern Moby *g_moby_pool_end_l18 MACRO_ADDR;
extern CameraSystem g_camera_l18;
extern ExplosionSpots g_explosion_spots[];

extern void ship_update_parts_pal(void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

void damosel_update_timed_explosions_pal(void)
{
    float position[4] __attribute__((aligned(16)));
    int i, j, k;
    Moby *object;
    unsigned char *state;
    Moby *moby;
    ExplosionSpots *spot, *table;
    ScenePlaybackState *scene;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l18.count; i++) {
        object = g_scene_playback_state_l18.objects[i];
        if (object && object->oclass == MOBY_CLASS_SCENE_ACTOR) {
            object->flags |= 0x800;
        }
        if (object->oclass == MOBY_CLASS_PLAYER_SHIP) {
            ship_update_parts_pal(object);
        }
        if (object) {
            int type = MOBY_CLASS_TV_SCREENS;

            if (object->oclass == type && g_current_map_index != 51) {
                state = object->pvars;
                if (state) {
                    moby_pulse_glow(object, state + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
                }
            }
        }
    }
    if (g_current_map_index != LEVEL_DAMOSEL || g_scene_playback_state_l18.selected != 4) {
        return;
    }
    if (g_scene_playback_state_l18.frame == 1) {
        for (k = 0; &g_moby_pool_start_l18[k] < g_moby_pool_end_l18; k++) {
            moby = &g_moby_pool_start_l18[k];
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
    }
    for (j = 0; j < 13; j++) {
        scene = &g_scene_playback_state_l18;
        table = g_explosion_spots;
        spot = &table[j];
        if (scene->frame == PAL_FRAMES(spot->time)) {
            qcopy(position, spot->position);
            if (spot->camera_relative) {
                matrix_mul_vec3(position, position, ((float *)g_camera_l18.matrix[0]));
                FastVecAdd(position, position, g_camera_l18.pos);
            }
            SpawnExplosion_pal(position, 0, 25, 20, 20, 20, 45, 1, spot->scale, 20.0f, 1, 1, 0, 0);
            if (spot->shake > 0.0f) {
                g_camera_l18.shake[0].frames = 46;
                g_camera_l18.shake[0].amplitude = spot->shake * 0.08f;
                g_camera_l18.shake[0].frames_max = 0;
                g_camera_l18.shake[2].frames = 58;
                g_camera_l18.shake[2].amplitude = spot->shake * 0.07f;
            }
        }
    }
}
