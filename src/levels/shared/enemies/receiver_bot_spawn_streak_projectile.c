#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern char *part_spawn_sized(char *, int, float, unsigned int, float, int);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecLength(void *);
extern int FloatToInt(float);
extern int PlayMobySound(int, int, char *);

/* Creates a streaking projectile that flies along a direction with a trail, and tells the Receiver Bot owner that it fired. */
char *receiver_bot_spawn_streak_projectile(void *position, Moby *owner, float *direction,
                       int kind, int flags, float x, float y, float z)
{
    Moby *object = CreateMoby(0x1263 /* moby class 4707 */);
    char *state;
    float angle;
    int lifetime;

    if (object) {
        struct { unsigned short value; } mark;
        int half;
        mark.value = 255;
        object->flags = MOBY_OWN_MATRIX;
        ((unsigned char *)object)[0x30] = mark.value;
        half = 255;
        object->draw_dist = half;
        state = object->pvars;
        object->state = 0;
        qcopy(state, direction);
        qcopy(object->position, position);
        object->rot[2] = fast_arc_tan(direction[0], direction[1]);
        angle = vec_length_xy(direction);
        object->rot[1] = -fast_arc_tan(angle, direction[2]);
        *(char **)(state + 0x30) = part_spawn_sized(object, -1, 0.1f, 0xf0208080, 0.01f, 0x60);
        *(float *)(state + 0x1c) = y;
        qcopy(object->rot_rows, state);
        FastVecCross(object->rot_rows[1], object->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], -1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        angle = FastVecLength(direction);
        angle = *(float *)(state + 0x1c) / angle;
        lifetime = FloatToInt(angle);
        *(float *)(state + 0x24) = z;
        *(int *)(state + 0x34) = lifetime;
        *(float *)(state + 0x20) = x;
        *(int *)(state + 0x28) = kind;
        *(int *)(state + 0x2c) = flags;
        *(char **)(state + 0x10) = owner;
        if (owner->oclass == MOBY_CLASS_RECEIVER_BOT)
            PlayMobySound(5, 0, owner);
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
    }
    return object;
}
