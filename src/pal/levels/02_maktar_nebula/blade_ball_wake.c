#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BladeBallPalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x9];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u16 unk_3C;
    /* 0x3E */ u8 pad_3E[0x12];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ u16 unk_52;
    /* 0x54 */ u8 pad_54[0x138];
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ u8 pad_190[0x10];
    /* 0x1A0 */ u32 unk_1A0;
    /* 0x1A4 */ u32 unk_1A4;
    /* 0x1A8 */ u32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0xC];
    /* 0x1B8 */ u16 unk_1B8;
    /* 0x1BA */ u16 wait_threshold;
} BladeBallPalVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BladeBall3Vars {
    /* 0x00 */ u8 pad_00[0x184];
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ u8 pad_188[0x14];
    /* 0x19C */ s32 slot;
    /* 0x1A0 */ u8 pad_1A0[0x18];
    /* 0x1B8 */ u16 unk_1B8;
} BladeBall3Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct MessageSequenceVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 cuboid_index;
} MessageSequenceVars;

extern void moby_set_state();
extern void set_moby_color(void *, void *, void *, void *);
extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern void anim_start_blended(void *, int, int, int);
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];

/* resets the actor's aim: three records and the two shared limits */
void blade_ball_wake_pal(Moby *moby, int wait_threshold) {
    BladeBallPalVars *vars = moby->pvars;

    vars->unk_1B8 = 0;
    vars->unk_20 = (float)vars->unk_24;
    moby_set_state(moby, 3, 1);
    if (moby->next_seq != 0)
        anim_start_blended(moby, 0, 0, 8);
    moby->collision = *(u32 *)((u32)((u8 *)moby->pclass) + 0x10);
    vars->unk_2E = 1;
    moby->unk_7F = 0;
    moby->in_view = 1;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    vars->unk_18C = math_random_float_range(0.0f, 90.0f) * 0.01745329424738884f;
    vars->wait_threshold = wait_threshold;
    vars->unk_3C = 0;
    vars->unk_38 = 0;
    if (vars->unk_50 != 0) {
        vars->unk_50 = 0;
        set_moby_color(moby, vars->unk_1A0, vars->unk_1A4,
                      vars->unk_1A8);
        vars->unk_52 = 1;
    }
}

extern char g_sound_l02_record_table[];
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float,
                          int, int, int, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void func_002A05A8(void *);
extern void snd_stop_voice(int);
extern void IncrementMaktarTypeCounter(void *, int);
extern s32 req_push_queue(u8 *, s32);
extern s32 req_launch_queued(u8 *);

/* Lets go of the slot the actor holds (+0x19C) when that slot's record still names it and is live,
   ends the state at +0x1B8 when it is 1 (func_L02_003FC1B0), starts the effect pair when the actor
   is shown (+0x31), then clears the state and the shared fields as func_L02_0040B980 does. */
void blade_ball_explode_pal(Moby *moby) {
    BladeBall3Vars *vars = moby->pvars;
    s32 slot = vars->slot;

    if (slot != -1) {
        u8 *sound_record = (u8 *)g_sound_l02_record_table + slot * 0x70;

        if (*(u8 **)(sound_record + 0x88) == moby && sound_record[0x74] != 0)
            snd_stop_voice(slot);
    }
    vars->slot = -1;
    if ((s16)vars->unk_1B8 == 1) {
        vars->unk_1B8 = 0;
        IncrementMaktarTypeCounter(moby->parent, moby->oclass);
    }
    if (moby->in_view != 0) {
        SpawnExplosion(moby->position, 0, 0xA, 0x1E, 0, 0xA, 0x2D, 1, 0.3f, 0.0f, 0, 0, 0, 0);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
    }
    vars->unk_1B8 = 0;
    vars->unk_184 = 0;
    anim_start_blended(moby, 0, 0, 3);
    func_002A05A8(moby);
    moby_set_state(moby, 1, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

extern int IsPointInCuboid(void *, int);
extern int game_is_either_mode_two(void);
extern void moby_mark_flag_and_append_to_list(int);
extern void snd_play_indexed(int);
extern void DeleteMoby(u8 *);

/* Steps the actor by its kind byte (+0x20). Kind 0 hands it to func_0029F338 when it holds no
   record at +0x68 and calls func_002A7750 with 1 otherwise. Kind 1 waits for D_001A7BCB and the
   byte D_L02_001395B8[4] to be clear and func_002ACBC8 to accept the index at +0xC of the
   record, then queues the messages 0x2D, 3 and 0x2E on D_L02_001C0700, sets the byte and calls
   func_002A7750 with 2. Kind 2 runs func_002AD7B8 and func_002AF0A8 with 3 and calls
   func_002A7750 with 3, unless func_002F5D10 answers yes. */
void message_sequence_update_pal(Moby *moby) {
    MessageSequenceVars *state = moby->pvars;

    switch (moby->state) {
    case 0:
        if (state == 0)
            DeleteMoby(moby);
        else
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (g_unlock_flag_c == 0 && g_message_sequence_flags[4] == 0 &&
            IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0 &&
            req_push_queue(g_message_queue, 0x2D) != 0) {
            req_push_queue(g_message_queue, 3);
            req_push_queue(g_message_queue, 0x2E);
            req_launch_queued(g_message_queue);
            g_message_sequence_flags[4] = 1;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (game_is_either_mode_two() == 0) {
            moby_mark_flag_and_append_to_list(3);
            snd_play_indexed(3);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}

