#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/trooper.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathIsVars {
    /* 0x00 */ u8 pad_00[0x134];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x92];
    /* 0x1CA */ s16 unk_1CA;
} PathIsVars;

extern LevelPath *g_paths_l09[];

/* Reports whether the index still names a reachable entry, or whether the frame moved close enough */
int path_is_entry_reachable_pal(Moby *object, int index) {
    TrooperVars *frame = object->pvars;
    int entry = path_check_entry_for_moby(object, index);

    if (entry == 0 && index != -1) {
        int off = (frame->move.path_goal << 4) + 0x10;

        if (vec_distance_xy(object->position, (unsigned int)((u8 *)g_paths_l09[index] + off)) <
            frame->move.arrive_distance)
            entry = 1;
    }
    return entry;
}
