#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/ui.h"
#include "globals/d_l00001b8c806c78.h"
#include "globals/d0018c7506c78.h"
/* cam_check_trigger_hit_pal, the PAL copy of cam_check_trigger_hit: the same C, where the count limit
   7 becomes 6, the timer 30 becomes 25, and the time record is scaled to 50 Hz. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
typedef struct { char *table; } Table_b0898;
extern Table_b0898 g_camera_defs_l00[] __attribute__((section(".sdata")));
extern int g_cam_trigger_skip_once __attribute__((sda));
extern CameraSystem g_camera_l00 __attribute__((section(".data")));
extern unsigned int g_frame_counter[] __attribute__((section(".sdata")));
extern int g_current_map_index[] __attribute__((section(".sdata")));
extern DL00001b8c806c78 D_L00_001B8C80_6C78;
extern D0018c7506c78 D_0018C750_6C78;

typedef struct { char pad[0x20]; short count, active, timer; } TransitionState;
/* Counts the hero hits on a camera trigger: switches the camera when it is hit often enough (PAL: six
   hits, 25 frame timer), records the best time, and steers the camera back while the timer runs. */
int cam_check_trigger_hit_pal(Camera *trigger_obj, Camera *other_obj)
{
    float scratch[4] __attribute__((aligned(16)));
    char dir_a[16] __attribute__((aligned(16)));
    char dir_b[16] __attribute__((aligned(16)));
    TransitionState *transition = *(TransitionState **)(g_camera_defs_l00[0].table + trigger_obj->def_index*32 + 28);
    Camera *owner;
    char *blocker;
    int hero_identity;
    int otherType, ownerType;
    float length_product, dot_value;
    if (g_cam_trigger_skip_once) { g_cam_trigger_skip_once = 0; return 0; }
    hero_identity = g_hero.camera_id;
    { int identity = trigger_obj->id;
    g_cam_trigger_skip_once = 0;
    if (hero_identity == identity || hero_identity == HERO_CAMERA_LOOK_WITH_WEAPON) {
        owner = g_camera_l00.current;
        otherType = other_obj->id;
        if (otherType == 0 || otherType == 10 || otherType == 14 || otherType == 2) {
            ownerType = owner->id;
            if (ownerType == 0 || ownerType == 10 || ownerType == 14 || ownerType == 2) {
                vec_copy(scratch, &g_hero.motion);
                blocker = FindIntersectingGridPrimitive(scratch, 0.25f);
                if (blocker && (*(int *)(blocker + 0x18) & 1)) return 0;
                transition->timer = 0;
                transition->active = 1;
                transition->count++;
                if (transition->count >= 6) {
                    if (owner->id == 0) trigger_obj->priority = 5;
                    return 1;
                }
                scratch[0] = FastCos(g_hero.motion.rot[2]);
                scratch[1] = FastSin(g_hero.motion.rot[2]);
                scratch[2] = 0;
                follow_camera_turn_to_direction_at(scratch, DEG(4), scratch[2]);
                goto timer;
            }
        }
        transition->count = 0;
        transition->active = 0;
        goto timer;
    }
    }
    transition->count = 0;
    if (transition->active != 0) {
        transition->active = 0;
        if (*(short *)(D_L00_001B8C80_6C78.owner + 0x86) == 0) {
            if (D_0018C750_6C78.count < 65535) ++D_0018C750_6C78.count;
            if (PAL_FRAMES(g_frame_counter[0]) > D_0018C750_6C78.time) D_0018C750_6C78.time = PAL_FRAMES(g_frame_counter[0]);
            D_0018C750_6C78.flags = (D_0018C750_6C78.flags | (1 << g_current_map_index[0])) | 0x80000000;
            dot_value = FastVecDot(D_L00_001B8C80_6C78.axis, D_L00_001B8C80_6C78.owner);
            FastVecScale(scratch, D_L00_001B8C80_6C78.axis, dot_value);
            FastVecSub(dir_a, D_L00_001B8C80_6C78.owner, scratch);
            dot_value = FastVecDot(D_L00_001B8C80_6C78.axis, g_hero.moby->rot_rows);
            FastVecScale(scratch, D_L00_001B8C80_6C78.axis, dot_value);
            FastVecSub(dir_b, g_hero.moby->rot_rows, scratch);
            length_product = FastVecLength(dir_b);
            if (length_product != 0.0f) {
                length_product *= FastVecLength(dir_a);
            }
            if (length_product != 0.0f) {
                dot_value = FastArcSin(FastVecDot(dir_b, dir_a) / length_product);
                if (DEG(80) <= (PI / 2) - dot_value) { cam_reset_default(); return 0; }
            }
            transition->timer = 25;
        }
    }
timer:
    if (transition->timer) {
        FastDecTimer(&transition->timer);
        scratch[0] = FastCos(g_hero.motion.rot[2]);
        scratch[1] = FastSin(g_hero.motion.rot[2]);
        scratch[2] = 0;
        follow_camera_turn_to_direction_at(scratch, DEG(8), scratch[2]);
    }
    return 0;
}
