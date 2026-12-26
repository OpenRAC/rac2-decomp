#include "names.h"
/* func_PAL_L00_00418F28, the PAL copy of func_L00_00414020: the same C, where 60 becomes 50,
   0.1f becomes 0.125f, 10 becomes 8 and 20 becomes 17. */
#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Vector128 __attribute__((mode(TI)));
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void gravity_get_up_direction(char *, char *, int);
extern void FastVecCross(void *, void *, void *);
extern int fast_bsphere_check(void *, float);
extern float fast_vec_dist(void *, void *);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern void part_spawn_explosion_burst_with_drift_pal(char *, char *, char *);
extern int moby_transform_point_by_attachment(char *, char *, char *, char *);
extern char g_camera_l00_state[];
typedef struct SpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra;
} SpawnState;
typedef struct ParentedSpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra, extra2;
    char *parent;
} ParentedSpawnState;
typedef struct SpawnObject {
    char pad00[0x10];
    float position[4];
    char status;
    char pad21[0xf];
    unsigned char alpha;
    char pad31;
    short color;
    char pad34[0x34];
    SpawnState *state;
    char pad6c[0x54];
    float forward[4], right[4], up[4];
} SpawnObject;

/* Creates an explosion effect (moby class 5020) that can be attached to a parent. It sets up the sizes and timers and shakes the camera when close (PAL: 50 Hz timings). */
char *parented_explosion_spawn_pal(float size, char *position, int trigger, int kind, int red, int green,
                        int blue, int enabled, int flags, int extra, int control, int extra2,
                        char *parent)
{
    Vector128 direction[1], up[1], attachment[1], sphere[1], difference[1];
    Moby *object = CreateMoby(0x139c /* moby class 5020 */);
    ParentedSpawnState *state;
    SpawnObject *self;
    if (object != 0) {
        self = (SpawnObject *)object;
        object->update_dist = 0xff;
        object->state = 0;
        object->draw_dist = 0xff;
        state = (ParentedSpawnState *)self->state;
        qcopy(object->position, position);
        object->position[3] = 1.0f;
        FastVecSub(direction, g_camera_l00_state + 0x140, object->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(object->position, (char *)up, 1);
        qcopy(object->rot_rows, direction);
        FastVecCross(object->rot_rows[1], object->rot_rows, up);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        self->forward[3] = self->right[3] = self->up[3] = 0.0f;
        state->size = size;
        state->kind = kind;
        state->red = red;
        state->green = green;
        state->blue = blue;
        state->enabled = enabled;
        state->extra = extra;
        state->extra2 = extra2;
        /* Both countdowns start together. */
        state->timer = state->life = 50;
        state->outer = size + size;
        state->inner = size*4.0f;
        state->control = control;
        state->flags = flags;
        state->parent = parent;
        qzero_nc(attachment);
        if (parent)
            moby_transform_point_by_attachment(object, parent, object->position, (char *)attachment);
        qcopy(sphere, object->position);
        ((float *)sphere)[3] = size*3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->delay = 8;
            state->fade = 0.125f;
            if (fast_vec_dist(position, g_camera_l00_state + 0x140) < 48.0f && trigger != 0) {
                char *manager = g_camera_l00_state;
                *(int *)(manager + 0x16c) = 0;
                *(int *)(manager + 0x168) = 17;
                *(float *)(manager + 0x160) = 0.075f;
            }
            if (state->flags != 0) {
                FastVecSub(difference, object->position, g_camera_l00_state + 0x140);
                vec_scale_to_length(difference, difference, 1.0f);
                if (1.5707964f - FastArcSin(FastVecDot(difference, g_camera_l00_state + 0x370)) < 0.45378566f)
                    state->flags = 1;
                else
                    state->flags = 0;
            }
        } else {
            state->delay = 0;
            state->flags = 0;
        }
        part_spawn_explosion_burst_with_drift_pal(object, (char *)up, (char *)attachment);
    }
    return object;
}

