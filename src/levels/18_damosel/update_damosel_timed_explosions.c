#include "names.h"
/* UpdateDamoselTimedExplosions: per-frame update of Damosel's scene.  The object scan is the one in
 * feltzin_init_scene_objects; then, in mode 4, a 13-entry table sets off an explosion, with an optional
 * camera shake, when the scene timer reaches an entry's time.  Its own file for
 * -fmove-all-movables (config/cflags.txt): the spot loop has 62 insns against loop.c's movable
 * threshold of 61, and retail hoists all of its constants, the table address included.
 *
 * Reading the moby bounds inside their loop, as RAC1's initialize_hero does, leaves its index
 * unreduced; locals holding the bounds are strength-reduced.  The scene timer is read before the
 * table address so that the hoisted state address comes first. */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "globals/scene_movables_state.h"
#include "globals/moby_table_end.h"
#include "globals/explosion_spots.h"

extern ScenePlaybackState g_scene_playback_state_l18;
extern int g_current_map_index __attribute__((sda));
extern MobyTableEnd *g_moby_pool_start_l18 MACRO_ADDR;
extern MobyTableEnd *g_moby_pool_end_l18 MACRO_ADDR;
extern CameraSystem g_camera_l18;
extern ExplosionSpots g_explosion_spots[];

extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

/* Per-frame update of the Damosel scene: tweaks a few kinds of objects, then in the final sequence sets off timed explosions with optional camera shake. */
void UpdateDamoselTimedExplosions(void)
{
    float position[4] __attribute__((aligned(16)));
    int i, j, k, timer;
    Moby *object;
    unsigned char *state;
    MobyTableEnd *moby;
    ExplosionSpots *spot;

    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l18.count; i++) {
        object = (u8 *)g_scene_playback_state_l18.objects[i];
        if (object && object->oclass == 0xE29 /* moby class 3625 */) {
            object->flags |= 0x800;
        }
        if (object->oclass == 0xD54 /* moby class 3412 */) {
            UpdateEquipmentPieces(object);
        }
        if (object && object->oclass == MOBY_CLASS_TV_SCREENS) {
            state = object->pvars;
            if (state) {
                math_store_angle_update_result(object, state + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    if (g_current_map_index != LEVEL_DAMOSEL || g_scene_playback_state_l18.selected != 4) {
        return;
    }
    if (g_scene_playback_state_l18.frame == 1) {
        for (k = 0; &g_moby_pool_start_l18[k] < g_moby_pool_end_l18; k++) {
            moby = &g_moby_pool_start_l18[k];
            moby->flags |= 0x41;
        }
    }
    for (j = 0; j < 13; j++) {
        timer = g_scene_playback_state_l18.frame;
        spot = &g_explosion_spots[j];
        if (timer == spot->time) {
            qcopy(position, spot->position);
            if (spot->camera_relative) {
                matrix_mul_vec3(position, position, ((float *)g_camera_l18.matrix[0]));
                FastVecAdd(position, position, g_camera_l18.pos);
            }
            SpawnExplosion(position, spot->scale, 0, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            if (spot->shake > 0.0f) {
                g_camera_l18.shake[0].frames = 55;
                g_camera_l18.shake[2].frames = 70;
                g_camera_l18.shake[0].frames_max = 0;
                g_camera_l18.shake[0].amplitude = spot->shake * 0.08f;
                g_camera_l18.shake[2].amplitude = spot->shake * 0.07f;
            }
        }
    }
}
