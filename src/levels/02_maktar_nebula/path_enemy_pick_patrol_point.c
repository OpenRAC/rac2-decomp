#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarPathEnemyVars {
    /* 0x00 */ u8 pad_00[0x39C];
    /* 0x39C */ s32 group;
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 pad_3AC[0x18];
    /* 0x3C4 */ s32 unk_3C4;
} MaktarPathEnemyVars;

/* func_L02_003CAE68 is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. */

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 *g_route_polygons[];
extern u16 *g_entity_group_lists[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_group_max_index __attribute__((sda));

extern void lerp_vector(Vec4 *, Vec4 *, Vec4 *, float);
extern float fast_vec_dist(Vec4 *, Vec4 *);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(char *, char *, Vec4 *);
extern void path_clamp_move_to_area(Vec4 *, char *, char *, int, float);
extern float math_closest_point_on_segment(Vec4 *, char *, char *, u8 *);
extern float vec_distance_xy(void *, u8 *);

/* Builds the actor's target point: the path's middle point plus an offset of `len` (the distance
   from that middle point to the path's first point) at a random angle (func_002A7940), adjusted by
   func_L02_0032EF10.  For path step 0 it then walks the group's id list, and when the way from
   the actor to the point passes within 3.0 of an entity that the actor is not itself within 3.0
   of, the point becomes the actor's own position (the 16-byte copy).
   Spelling: the walk is the matched id-list walk (a `for` loop with the redundant `p != 0 &&`
   in its test, which keeps jump.c from duplicating the test), and `p` is looked up from the raw
   group word before `g` takes it; that order gives retail's registers for the entry block. */
/* The update caller also supplies an output pointer; this body derives it from self. */
/* Picks a new spot for the enemy to walk to, near the middle of its path, and avoids spots where it would run into something. */
void path_enemy_pick_patrol_point(Moby *self, char *unused_output) {
    MaktarPathEnemyVars *state = self->pvars;
    char *rec;
    Vec4 *path;
    Vec4 midPoint, toPoint;
    u16 *idPtr;
    u8 *entity;
    float len, ang;
    int group;

    rec = (char *)state + (state->unk_3C4 << 5);
    path = g_route_polygons[*(int *)(rec + 0x290)];
    lerp_vector(&midPoint, path + 1, path + 1 + (*(int *)path >> 1), 0.5f);
    len = fast_vec_dist(&midPoint, path + 1);
    ang = math_random_angle();
    state->unk_3A0 = FastCos(ang) * len;
    state->unk_3A4 = FastSin(ang) * len;
    state->unk_3A8 = 0;
    FastVecAdd(&state->unk_3A0, &state->unk_3A0, &midPoint);
    path_clamp_move_to_area(&midPoint, &state->unk_3A0, &state->unk_3A0, *(int *)(rec + 0x290), 2.0f);
    if (state->unk_3C4 != 0)
        return;
    for (idPtr = g_entity_group_lists[state->group], group = state->group;
         (u8)group != 0xFF && group <= g_group_max_index && idPtr != 0 &&
         ((idPtr != 0 && (s16)idPtr[-1] >= 0) || idPtr == g_entity_group_lists[group]);
         idPtr++) {
        entity = D_L02_001B359C_1[0] + ((*idPtr & 0x7FFF) << 8);
        if (entity == 0)
            return;
        math_closest_point_on_segment(&toPoint, self->position, &state->unk_3A0, entity + 0x10);
        if (vec_distance_xy(&toPoint, entity + 0x10) < 3.0f && vec_distance_xy(self->position, entity + 0x10) > 3.0f)
            *(TI128 *)&state->unk_3A0 = *(TI128 *)self->position;
        group = state->group;
    }
}
