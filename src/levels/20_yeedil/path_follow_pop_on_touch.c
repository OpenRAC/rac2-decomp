#include "names.h"
/* Updates the path-constrained position only inside the measured distance gate.
 * The two-dimensional limiter consumes the threshold in the floating argument bank. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilPathFollowVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ u8 pad_70[0x30];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ void *unk_A4;
    /* 0xA8 */ u8 pad_A8[0x4];
    /* 0xAC */ s32 unk_AC;
} YeedilPathFollowVars;

typedef int TI128 __attribute__((mode(TI)));

extern int g_frame_l20_counter __attribute__((sda));
extern float g_pop_touch_radius __attribute__((sda));
extern char *g_special_moby_table[] __attribute__((nosda));

extern int coll_process_hit(float f, char *a, int b, char *c, int d);
extern void moby_vanish_with_effect(char *);
extern void moby_local_to_world_point(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern float vec_length_xy(void *vec);
extern void vec_set_length_xy(void *out, void *in, float magnitude);
extern void FastVecAdd(void *, void *, void *);
extern int path_push_point_away(int index, void *point, void *out, float radius);

/* Pulls the object along its path, and pops it if an object of moby class 4576 is touching it. */
void path_follow_pop_on_touch(Moby *moby) {
    YeedilPathFollowVars *state = moby->pvars;
    int count;
    int i;

    if (state->unk_AC != 0) {
        if ((g_frame_l20_counter & 7) == (((int)moby >> 8) & 7)) {
            count = coll_process_hit(1.5f, moby->position, 0, moby, 0);
            for (i = 0; i < count; i++) {
                if (*(short *)(g_special_moby_table[i] + 0xAA) == 0x11E0 /* moby class 4576 */) {
                    moby_vanish_with_effect(moby);
                    return;
                }
            }
        }
    }
    {
        TI128 path_point;
        TI128 offset;
        char *pos = moby->position;

        moby_local_to_world_point(state->unk_A4, (char *)&path_point);
        FastVecSub(&offset, pos, (char *)&path_point);
        if (vec_length_xy(&offset) < g_pop_touch_radius) {
            vec_set_length_xy(&offset, &offset, g_pop_touch_radius);
            FastVecAdd(pos, &offset, &path_point);
            qcopy(state->unk_60, pos);
            path_push_point_away(state->unk_A0, pos, pos, 0.5f);
        }
    }
}
