#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornPathStartVars {
    /* 0x00 */ u8 pad_00[0x268];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} GornPathStartVars;

extern char *moby_get_motion_data(char *);
extern void follower_set_push_vector(char *, char *);
extern void FastVecSub(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int g_path_pointer_table[];

/* Starts the entity the object's record names: places the object at the
   record's pose, builds the entity's matrix from it and sets its timer. */
void path_start_following(Moby *moby)
{
    char *pos = moby->position;
    char *ent;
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
    mat = ent + 0x90;
    FastVecSub(mat, ent + 0x60, pos);
    vec_scale_to_length(mat, mat, 0.083333336f);
    *(int *)(ent + 0x130) = 2000000;
}
