#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "enums/level.h"
#include "globals/scene_movables_state.h"
#include "globals/moby_table_end.h"
#include "globals/explosion_spots.h"

#include "structs/moby.h"
#include "structs/camera.h"

extern void ship_update_parts_jp(struct Moby *object);

extern ScenePlaybackState g_scene_playback_state_l18;
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l18 MACRO_ADDR;
extern Moby *g_moby_pool_end_l18 MACRO_ADDR;
extern CameraSystem g_camera_l18;
extern ExplosionSpots g_explosion_spots[];

extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Per-frame update of the Damosel scene: tweaks a few kinds of objects, then in the final sequence sets off timed explosions with optional camera shake. */
void UpdateDamoselTimedExplosions_jp(void)
{
    float position[4] __attribute__((aligned(16)));
    int i, j, k, timer;
    Moby *object;
    unsigned char *state;
    Moby *moby;
    ExplosionSpots *spot, *spots;
    ScenePlaybackState *scene;
    ScenePlaybackState *timing;
    int shake_time, secondary_shake_time;

    anim_start_startup_animations();
    i = 0;
    if (i < g_scene_playback_state_l18.count) do {
        scene = &g_scene_playback_state_l18;
        object = scene->objects[i];
        if (object && object->oclass == MOBY_CLASS_SCENE_ACTOR) {
            object->flags |= 0x800;
        }
        if (object->oclass == MOBY_CLASS_PLAYER_SHIP) {
            ship_update_parts_jp(object);
        }
        if (object && object->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            state = object->pvars;
            if (state) {
                moby_pulse_glow(object, state + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
        i++;
    } while (i < scene->count);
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
        timing = &g_scene_playback_state_l18;
        spots = g_explosion_spots;
        timer = timing->frame;
        spot = &spots[j];
        if (timer == spot->time) {
            qcopy(position, spot->position);
            if (spot->camera_relative) {
                matrix_mul_vec3(position, position, ((float *)g_camera_l18.matrix[0]));
                FastVecAdd(position, position, g_camera_l18.pos);
            }
            SpawnExplosion(position, 0, 25, 20, 20, 20, 45, 1, spot->scale, 20.0f, 1, 1, 0, 0);
            if (spot->shake > 0.0f) {
                shake_time = 55;
                secondary_shake_time = 70;
                g_camera_l18.shake[0].frames = shake_time;
                g_camera_l18.shake[2].frames = secondary_shake_time;
                g_camera_l18.shake[0].frames_max = 0;
                g_camera_l18.shake[0].amplitude = spot->shake * 0.08f;
                g_camera_l18.shake[2].amplitude = spot->shake * 0.07f;
            }
        }
    }
}
