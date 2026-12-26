#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RisingL13PlatformUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} RisingL13PlatformUpdateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RisingPlatformSoundUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} RisingPlatformSoundUpdateVars;

extern f32 func_2F9748(f32, f32);
extern s32 func_32A4D0(u8 *, s32);
extern void func_31A718(u8 *);
extern void func_3248E0(u8 *, s32, s32);
extern s32 func_2AF870(u8 *);
extern f32 g_hero_l13_height_limit __attribute__((sda));
extern u32 g_object_table_base[] __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern u8 g_moby_group_flags[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_moby_slot_table __attribute__((sda));
extern u8 *D_L13_001B291C_2;
extern int g_current_map_index __attribute__((sda));
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern SoundVoices g_sound_state;
extern u8 g_str_linked_door_msg_a[];
extern u8 g_str_linked_door_msg_b[];
extern u16 *g_door_list_table[];
extern s32 g_level_l13_progress_stage __attribute__((sda));
extern s32 IsPointInCuboid(u8 *, s32);
extern s32 flag_set_first_pending(u8 *);
extern s32 snd_start_in_slot(s32, s32, u8 *);
extern s32 fast_dec_word_timer(u8 *);
extern s32 IsPointInCuboid(u8 *, s32);
extern u8 g_game_flag_table[];
extern int PlayMobySound(s32, s32, u8 *);
extern float math_step_value_toward_target(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_2AF870(u8 *);
extern u8 g_str_rising_platform_sound[];

/* Platform that sinks 6 units once its trigger moby reaches state 2, with a sound. */
void rising_l13_platform_update_pal(Moby *moby) {
    RisingL13PlatformUpdateVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->unk_08 = moby->position[2];
        vars->unk_04 = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 state_value = *((u8 *)g_object_table_base[0] + (*(u32 *)vars << 8) + 0x20);
        if (state_value == 2) {
            PlayMobySound(0, 0, moby);
            moby->state = state_value;
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)((u8 *)vars + 0xC), vars->unk_04,
                      0.0024f, 0.0024f, 0.24000001f);
    }
}


extern void STUB_printf(u8 *);
extern void STUB_printf(u8 *);

/* Platform that sinks 6 units once its trigger moby reaches state 2 (silent variant that only prints). */
void rising_platform_sound_update_pal(Moby *moby) {
    RisingPlatformSoundUpdateVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->unk_08 = moby->position[2];
        vars->unk_04 = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 state_value = *((u8 *)g_object_table_base[0] + (*(u32 *)vars << 8) + 0x20);
        if (state_value == 2) {
            moby->state = state_value;
            STUB_printf(g_str_rising_platform_sound);
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)((u8 *)vars + 0xC), vars->unk_04,
                    0.0024f, 0.0024f, 0.24000001f);
    }
}

