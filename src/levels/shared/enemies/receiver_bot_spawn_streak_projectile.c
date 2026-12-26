#include "common.h"
#include "pvars/spark_shot4707.h"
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
    SparkShot4707Vars *state;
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
        state->child = part_spawn_sized(object, -1, 0.1f, 0xf0208080, 0.01f, 0x60);
        state->unk_1C = y;
        qcopy(object->rot_rows, state);
        FastVecCross(object->rot_rows[1], object->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], -1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        angle = FastVecLength(direction);
        angle = state->unk_1C / angle;
        lifetime = FloatToInt(angle);
        state->unk_24 = z;
        state->lifetime = lifetime;
        state->unk_20 = x;
        state->unk_28 = kind;
        state->unk_2C = flags;
        state->owner = owner;
        if (owner->oclass == MOBY_CLASS_RECEIVER_BOT)
            PlayMobySound(5, 0, owner);
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
    }
    return object;
}
