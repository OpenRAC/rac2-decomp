#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinTargetSpawnerInitVars {
    /* 0x00 */ u8 pad_00[0x230];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0x34];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} FeltzinTargetSpawnerInitVars;

extern s32 func_003062A0(u8 *a0);
extern s32 func_0030CBA8(s32 a0);
extern u8 **func_00379EB8(void);
extern s32 func_00379EC8(void);
extern s32 func_00379860(u8 *a0);
extern s32 func_0037B3A0(u8 *a0);
extern s32 func_00332AF8(s32 a0, s32 a1);
extern u32 *func_00379CA0(u8 *a0);
extern void func_0037AEC0(u8 *a0, s32 a1);
extern void func_00379C68(u8 *a0, s32 a1);
extern u8 *func_0037B440(s32 a0);
extern void feltzin_target_spawner_init(u8 *a0);
extern s32 g_sdata_word_unused_b __attribute__((sda));
extern s32 g_sdata_word_unused_c __attribute__((sda));
extern u8 g_feltzin_challenge_state[];
extern u8 g_feltzin_timer[];
extern s32 g_feltzin_mission_index;
extern u8 *g_spot_record_table;
extern u8 g_feltzin_challenge_param_a[];
extern u8 g_feltzin_challenge_param_b[];
extern u8 g_feltzin_challenge_param_c[];
extern u8 g_level_data_block[];
extern u8 *g_level_byte_ptr_table[];
extern u8 *g_moby_pool_base;
extern s32 g_sdata_word_unused_a __attribute__((sda));

/* Sets up a target spawner: marks it active and resets its timers. */
void feltzin_target_spawner_init_pal(Moby *moby) {
    FeltzinTargetSpawnerInitVars *vars = moby->pvars;

    moby->flags |= MOBY_OWN_MATRIX;
    moby->state = 1;
    *(s32 *)((u8 *)func_00379CA0(moby) + 0x148) = 0xA;
    func_0037AEC0(moby, 1);
    vars->unk_26C = 0;
    vars->unk_268 = 0;
    vars->unk_230 = 10.0f;
    func_00379C68(moby, 0xFFFF);
}

