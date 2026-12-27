#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/flight_motion.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornPathStartVars {
    /* 0x00 */ u8 pad_00[0x268];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} GornPathStartVars;

extern LevelPath *g_paths_alt3[];

/* Starts the entity the object's record names: places the object at the
   record's pose, builds the entity's matrix from it and sets its timer. */
void path_start_following(Moby *moby)
{
    char *pos = moby->position;
    FlightMotion *ent;
    GornPathStartVars *rec;
    LevelPath *src;
    char *mat;

    rec = moby->pvars;
    ent = moby_get_flight_motion(moby);
    rec->unk_26C = 0;
    src = g_paths_alt3[rec->unk_268];
    rec->unk_26C = 1;
    qcopy(pos, src->points);
    follower_set_push_vector(moby, &src->points[1]);
    mat = ent->velocity;
    FastVecSub(mat, ent->goal, pos);
    vec_scale_to_length(mat, mat, PER_SEC(5));
    ent->state_timer = 2000000;
}
