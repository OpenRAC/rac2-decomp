#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarPathFollowerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x24];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0xC];
    /* 0x44 */ f32 unk_44;
} MaktarPathFollowerVars;

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    unsigned char pad[0x100];
    float f100;
    float f104;
} Pad;
extern void DeleteMoby(char *);
extern void path_init_bounds(char *);
extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern int path_is_hero_near_point(char *);
extern float path_update_progress(char *);
extern void path_update_hero_heading_pal(char *);
extern float ApproachValue(float *, float, float);
extern int g_frame_l02_counter __attribute__((sda));
extern Pad g_pad_state;

/* The actor's state machine (byte at +0x20): 0 prepares it, 1 waits for the target to come within
   range on its own frame of eight, 2 follows the pad until the state asks to restart. */
void path_l02_follower_update_pal(Moby *moby) {
    MaktarPathFollowerVars *state = moby->pvars;
    int alpha;

    switch (moby->state) {
    case 0:
        if (*(int *)state == -1) {
            DeleteMoby(moby);
            return;
        }
        path_init_bounds(moby);
        *(TI128 *)moby->position = *(TI128 *)((char *)state + 0x20);
        alpha = FloatToInt(state->unk_2C * 1.5f);
        if (alpha >= 256)
            alpha = 255;
        moby->update_dist = alpha;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if ((g_frame_l02_counter & 7) == (((int)moby >> 8) & 7)) {
            if (path_is_hero_near_point(moby)) {
                moby_set_state(moby, 2, -1);
                state->unk_34 = 0;
            }
        }
        return;
    case 2:
        state->unk_44 = path_update_progress(moby);
        path_update_hero_heading_pal(moby);
        if (0.2f < g_pad_state.f100 + g_pad_state.f104)
            ApproachValue(&state->unk_34, 0.0f, 0.40000004f);
        if (state->unk_04 + 1.0f < state->unk_44)
            moby_set_state(moby, 1, -1);
        return;
    }
}
