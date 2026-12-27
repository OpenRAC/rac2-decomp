#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/collision.h"

typedef struct { char pad[28]; char *st; } L06TriggerEntry;
extern LevelPath *g_paths_l06[];
extern CameraSystem g_camera_l06;
extern L06TriggerEntry *g_camera_defs_l06[] __attribute__((sda));

/* Tells whether the hero is inside the camera volume of this camera moby. */
int cam_is_hero_in_volume(char *moby) {
    int force = 0;
    Camera *camera_state = g_camera_l06.current;
    int idx = *(s16 *)(moby + 0x84);
    char *volume = g_camera_defs_l06[0][idx].st;
    int disabled = camera_state->id;
    if (disabled) return 0;
    if (*(s16 *)(volume+0x2C)==2 &&g_hero.state.control_mode==HERO_MODE_ZIPLINE && *(s16 *)(volume+0x2E)>0) force=1;
    else if (*(s16 *)(volume+0x2C)==4 &&g_hero.camera_id==HERO_CAMERA_RAIL) force=*(s16 *)(volume+0x2E)>0;
    if (*(int *)(volume+0xC)>=0 && (force || IsPointInCuboid(g_hero.motion.pos,*(int *)(volume+0xC)))) return 1;
    if (*(int *)(volume+0x4C)>=0 && (force || IsPointInCuboid(g_hero.motion.pos,*(int *)(volume+0x4C)))) return 1;
    if (*(int *)(volume+0x10)>=0 && (force || coll_point_inside_record_volume(g_hero.motion.pos,*(int *)(volume+0x10)))) return 1;
    if (*(int *)(volume+8)>=0 && (force || coll_is_point_inside_unit_sphere(g_hero.motion.pos,*(int *)(volume+8)))) return 1;
    if (*(int *)(volume+0x14)>=0) {
        if (force || point_in_path_xy(g_hero.motion.pos,
            (char *)g_paths_l06[*(int *)(volume+0x14)]->points,
            g_paths_l06[*(int *)(volume+0x14)]->count)) return 1;
    }
    return 0;
}
