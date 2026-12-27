#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/camera.h"

extern void part_spawn_explosion_burst_l16_pal(char *, char *);
extern CameraSystem g_camera_l00;
typedef struct SpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra;
} SpawnState;

/* Spawns a flash effect facing the camera, sets its colors and timers, and starts the explosion burst when on screen (PAL timings). */
char *part_create_flash_pal(float size, char *position, int trigger, int puff_count, int puff_count_2, int puff_count_3, int glow_count, int trail_count, int has_flash, int has_shockwave, int unk_1C)
{
    VecQuad direction[1], view[1], sphere[1], difference[1];
    Moby *object = CreateMoby(MOBY_CLASS_TIMED_EFFECT);
    SpawnState *vars;
    Moby *moby;
    char *camera;
    float angle;
    if (object != 0) {
        moby = (Moby *)object;
        vars = moby->pvars;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->state = 0;
        qcopy(object->position, position);
        object->position[3] = 1.0f;
        camera = g_camera_l00.pos;
        FastVecSub(direction, camera, object->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(moby->position, view, 1);
        qcopy(moby->rot_rows[0], direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], view);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        /* Both countdowns start together. */
        vars->timer = vars->life = 50;
        vars->outer = size + size;
        vars->inner = size*4.0f;
        vars->kind = puff_count;
        vars->red = puff_count_2;
        vars->green = puff_count_3;
        vars->blue = glow_count;
        vars->enabled = trail_count;
        vars->extra = has_shockwave;
        vars->control = unk_1C;
        vars->flags = has_flash;
        vars->size = size;
        qcopy(sphere, object->position);
        ((float *)sphere)[3] = size*3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            vars->delay = 8;
            vars->fade = 0.125f;
            if (fast_vec_dist(position, camera) < 48.0f && trigger != 0) {
                CameraSystem *manager = camera - 0x140;
                manager->shake[0].frames_max = 0;
                *(volatile float *)((u8 *)manager + 0x160) = 0.075f;
                *(volatile int *)((u8 *)manager + 0x168) = 33;
            }
            if (vars->flags != 0) {
                FastVecSub(difference, object->position, g_camera_l00.pos);
                vec_scale_to_length(difference, difference, 1.0f);
                angle = FastArcSin(FastVecDot(difference, g_camera_l00.matrix[0]));
                if ((PI / 2) - angle < DEG(26))
                    vars->flags = 1;
                else
                    vars->flags = 0;
            }
        } else {
            vars->delay = 0;
            vars->flags = 0;
        }
        part_spawn_explosion_burst_l16_pal(object, (char *)view);
    }
    return object;
}
