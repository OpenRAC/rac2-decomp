#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmallEnemyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x18];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ u8 pad_84[0x4];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xE4];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0xA4];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ u8 pad_238[0x8];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 pad_244[0x10C];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ f32 unk_358;
} SmallEnemyVars;

extern s32 func_313EA0(s32);
extern void moby_set_state(void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float fast_vec_dist(void *, void *);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern s32 fast_dec_word_timer(void *);
extern u8 *g_path_l16_table[];
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern s32 FloatToInt(float);
extern void moby_update_ground_check(void *);
extern s32 moby_apply_damage_to_object_pal(void *, void *, s32);
extern void group_wake_members(u8 *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern float g_camera_l16_position[];
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));
extern void *moby_get_hit(void *, s32, s32);
extern s32 coll_test_point(void *, s32, void *, float);

/* Object update: on the first frame (+0x20 still zero) sets the state's defaults and
   rates; then, with +0x31 set and the object within 32 units of D_L16_001B9B00, runs
   func_002A93B0 and sets +0x6F to 30; marks the group when func_PAL_002B1A50 reports, and
   runs func_002B3BA8 on the state's two slots, keeping the object's +0x18 across them. */
void small_enemy_part_update_pal(Moby *moby)
{
    SmallEnemyVars *state;

    state = moby->pvars;
    if (moby->state == 0) {
        state->unk_54 = 0;
        state->unk_7C = 0;
        ((u8 *)state)[0x150] = 5;
        state->unk_188 = 3;
        state->unk_17C = 0.15f;
        state->unk_50 = 1.868f;
        state->unk_170 = 0.5f;
        state->unk_174 = 0.5f;
        state->unk_58 = 0.5f;
        state->unk_5C = 0.5f;
        state->unk_60 = 3.141593f;
        state->unk_80 = 0.52359885f;
        moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.00062831864f, 0.04188791f);
        state->unk_88 |= 2;
        if (state->unk_24 == 0) {
            state->unk_24 = 1;
            state->unk_20 = 1.0f;
        }
        moby_set_state(moby, 1, 0);
        if (moby->next_seq)
            anim_start_blended_pal(moby, 0, 0, 0);
        ((u8 *)state)[0x48] = FloatToInt(18.0f);
        ((u8 *)state)[0x4A] = FloatToInt(16.0f);
        state->unk_358 = moby->position[2];
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l16_position) < 32.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 30;
    }
    if (moby_apply_damage_to_object_pal(moby, (u8 *)state + 0x140, 0))
        group_wake_members(moby);
    state->unk_240 = weapon_select_aim_target(moby, state->unk_230, state->unk_234, 0.0f, 0, 0);
    state->unk_354 = weapon_select_aim_target(moby, state->unk_350, 0.0f, 0.0f, 0, 0);
    moby->position[2] = state->unk_358;
}
