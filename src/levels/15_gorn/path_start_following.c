#include "common.h"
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

extern int g_path_pointer_table[];

/* Starts the entity the object's record names: places the object at the
   record's pose, builds the entity's matrix from it and sets its timer. */
void path_start_following(Moby *moby)
{
    char *pos = moby->position;
    FlightMotion *ent;
    GornPathStartVars *rec;
    char *src;
    char *mat;

    rec = moby->pvars;
    ent = moby_get_motion_data(moby);
    rec->unk_26C = 0;
    src = (char *)g_path_pointer_table[rec->unk_268];
    rec->unk_26C = 1;
    qcopy(pos, src + 0x10);
    follower_set_push_vector(moby, src + 0x20);
    mat = ent->velocity;
    FastVecSub(mat, ent->goal, pos);
    vec_scale_to_length(mat, mat, PER_SEC(5));
    ent->state_timer = 2000000;
}
