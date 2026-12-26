#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/flight_motion.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornPathMoverStartFollowVars {
    /* 0x00 */ u8 pad_00[0x268];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} GornPathMoverStartFollowVars;

extern int g_path_pointer_table[];

/* Starts the entity the object's record names: places the object at the
   record's pose, builds the entity's matrix from it and sets its timer. */
void gorn_path_mover_start_follow_pal(Moby *moby)
{
    char *moby_pos = moby->position;
    FlightMotion *motion;
    GornPathMoverStartFollowVars *vars;
    char *path_point;
    char *push_vec;

    vars = moby->pvars;
    motion = moby_get_motion_data(moby);
    vars->unk_26C = 0;
    path_point = (char *)g_path_pointer_table[vars->unk_268];
    vars->unk_26C = 1;
    qcopy(moby_pos, path_point + 0x10);
    follower_set_push_vector(moby, path_point + 0x20);
    push_vec = motion->velocity;
    FastVecSub(push_vec, motion->goal, moby_pos);
    vec_scale_to_length(push_vec, push_vec, 0.10000001f);
    motion->state_timer = 1666667;
}
