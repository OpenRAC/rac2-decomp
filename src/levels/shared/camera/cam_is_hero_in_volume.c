#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/collision.h"

extern LevelPath *g_paths_l06[];
extern CameraSystem g_camera_l06;
extern CameraDef *g_camera_defs_l06[] __attribute__((sda));

/* Tells whether the hero is inside the camera volume of this camera moby. */
int cam_is_hero_in_volume(Camera *moby) {
    int force = 0;
    Camera *camera_state = g_camera_l06.current;
    int idx = moby->def_index;
    ZoneCameraInfo *volume = g_camera_defs_l06[0][idx].info;
    int disabled = camera_state->id;
    if (disabled) return 0;
    if (volume->kind==2 &&g_hero.state.control_mode==HERO_MODE_ZIPLINE && volume->anywhere>0) force=1;
    else if (volume->kind==4 &&g_hero.camera_id==HERO_CAMERA_RAIL) force=volume->anywhere>0;
    if (volume->clip_volume>=0 && (force || IsPointInCuboid(g_hero.motion.pos,volume->clip_volume))) return 1;
    if (volume->second_cuboid>=0 && (force || IsPointInCuboid(g_hero.motion.pos,volume->second_cuboid))) return 1;
    if (volume->cylinder>=0 && (force || coll_point_inside_record_volume(g_hero.motion.pos,volume->cylinder))) return 1;
    if (volume->sphere>=0 && (force || coll_is_point_inside_unit_sphere(g_hero.motion.pos,volume->sphere))) return 1;
    if (volume->area_path>=0) {
        if (force || point_in_path_xy(g_hero.motion.pos,
            (char *)g_paths_l06[volume->area_path]->points,
            g_paths_l06[volume->area_path]->count)) return 1;
    }
    return 0;
}
