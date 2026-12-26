#include "common.h"
#include "structs/moby.h"
#include "pvars/flamethrower_robot.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlamethrowerRobotKnockOutVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x1F4];
    /* 0x2D4 */ u32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0xA];
    /* 0x2E2 */ u16 unk_2E2;
} FlamethrowerRobotKnockOutVars;

extern void moby_set_state();
extern void set_moby_color(void *, void *, void *, void *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_message_sequence_flags[];
extern u8 g_message_queue[];
extern u8 g_moby_group_flags[];
extern u16 g_beam_emitter_id;
extern u8 g_moby_nibble_table[];

/* brings the actor into its armed state */
void flamethrower_robot_wake_pal(Moby *moby, int wait_threshold) {
    FlamethrowerRobotVars *vars = moby->pvars;
    int one = 1;
    u32 flags;

    vars->unk_20 = (float)vars->unk_24;
    vars->unk_2E2 = one;
    moby_set_controller_speed_limits(moby, 0.0064000003f, 0.16000001f,
                  0.0016755164f, 0.12566373f);
    moby_set_state(moby, 3, 1);
    if (moby->next_seq != 2)
        anim_start_blended_pal(moby, 2, 0, 0);
    moby->collision = *(u32 *)((u32)((u8 *)moby->pclass) + 0x10);
    vars->unk_6A = 0;
    vars->unk_2E = one;
    moby->in_view = one;
    flags = moby->flags;
    moby->unk_7F = 0;
    moby->flags = (flags | 0x1000) & 0xFFB8;
    vars->alert_delay = wait_threshold;
    vars->unk_88 = 0;
    if (vars->unk_50 != 0) {
        vars->unk_50 = 0;
        set_moby_color(moby, vars->unk_54, vars->unk_55, vars->unk_56);
        vars->unk_52 = one;
    }
}


extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float,
                          int, int, int, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void vec_random_direction(void *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern void func_PAL_002A0F68(void *);
extern void flamethrower_robot_knock_out(u8 *);

/* arms the actor: its two effect tracks, then the shared state resets */
void flamethrower_robot_knock_out_pal(Moby *moby) {
    FlamethrowerRobotKnockOutVars *vars = moby->pvars;
    float direction[3];

    vars->unk_2E2 = 0;
    vars->unk_2D4 = 0;
    if (moby->in_view) {
        SpawnExplosion_pal(moby->position, 0, 5, 5, 0x19, 0x14, 0xA, 1, 0.5f, 0.0f,
                      1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, moby, 0xC3E);
        vec_random_direction(direction, 0.10000001f, 0.14000002f);
        FastVecAdd(direction, direction, vars->unk_D0);
        part_spawn_masked_debris_pal(moby, 0xFF, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    anim_start_blended_pal(moby, 0, 0, 3);
    func_PAL_002A0F68(moby);
    moby_set_state(moby, 1, 0);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

