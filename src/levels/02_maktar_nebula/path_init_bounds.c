#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarPathInitVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} MaktarPathInitVars;

extern char *g_route_polygons[];
extern void vec_clear_128(void *);
extern float vec_distance_xy(void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern int FloatToInt(float);

/* Prepares the actor's path (built with -g: the line labels pad the two divisions with nops).
   The table entry the state names holds a count and 16-byte points from +0x10: the fourth float
   of each point but the last becomes the distance to the next one, the points are summed and
   scaled by 1/(count - 1) into the centre at +0x20, the largest func_00282E48 distance from the
   centre plus the margin at +4 becomes the radius at +0x2C, and two ratios of the entry's float
   at +0x1C become the words at +0x3C and +0x40. The guarded do-while with a second pointer walked beside
   the point index is the loop shape retail has. */
/* Works out the middle and size of a path of points, plus two timing counts, when the actor is set up. */
void path_init_bounds(Moby *actor) {
    MaktarPathInitVars *state = actor->pvars;
    char *entry = g_route_polygons[*(int *)state];
    float pointSum[4];
    int i;
    int j;

    vec_clear_128(pointSum);
    i = 0;
    if (*(int *)entry - 1 > 0) {
        char *nextPoint = entry + 0x20;

        do {
            char *point = entry + i * 16 + 0x10;

            *(float *)(point + 0xC) = vec_distance_xy(point, nextPoint);
            FastVecAdd(pointSum, pointSum, point);
            nextPoint += 0x10;
            i++;
        } while (i < *(int *)entry - 1);
    }
    FastVecScale(state->unk_20, pointSum, 1.0f / (float)(*(int *)entry - 1));
    state->unk_20[3] = 0.0f;
    for (j = 0; j < *(int *)entry; j++) {
        float distance = fast_vec_dist(entry + j * 16 + 0x10, state->unk_20);

        if (state->unk_20[3] < distance)
            state->unk_20[3] = distance;
    }
    state->unk_20[3] += state->unk_04;
    state->unk_3C = FloatToInt(state->unk_08 / *(float *)(entry + 0x1C));
    state->unk_40 = FloatToInt(state->unk_04 / *(float *)(entry + 0x1C));
}
