#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HrugisInitFlyingPieceVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0xE4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
} HrugisInitFlyingPieceVars;

extern u8 *moby_get_motion_data(u8 *);
extern f32 FastSin(f32);
extern f32 FastCos(f32);
extern void FastVecAdd(void *, void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 FastVecDot(void *, void *);
extern f32 FastArcSin(f32);
extern f32 FastVecLength(void *);
extern u8 g_view_origin_vec[];
extern u32 *func_0037BA88(u8 *arg0);
extern s32 func_003351C0(s32 mode);
extern s32 func_003737B8(s32 a, s32 b, u8 *c, s32 d);
extern void func_0037CCB0(u8 *arg0, s32 a1);
extern f32 func_00335320(void);
extern u8 *func_0037B670();
extern s32 func_003062A0(u8 *a0);
extern s32 func_0037D390(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 func_00335200(s32 a0, s32 a1);
extern f32 func_00309138(f32 f12);
extern f32 func_00309120(f32 f12);
extern void hrugis_init_flying_piece(u8 *arg0);
extern s32 moby_process_collision_hit(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 snd_play_from_class_bank(s32 index, s32 value, u8 *object, s32 kind);
extern s32 func_0037D6E0(u8 *a0);
extern u8 *g_unused_pointer_table[];
extern u8 *g_moby_pool_base;
extern u8 g_group_state_buffer[];
extern u8 g_effect_l10_record_table[];
extern u8 g_mission_state[];
extern SoundVoices g_sound_state;
extern s32 g_unused_sda_word_a __attribute__((sda));
extern s32 g_unused_sda_word_b __attribute__((sda));
extern f32 math_random_float_range(f32, f32);
extern f32 math_random_angle(void);
extern void vec_build_spherical_offset(void *, f32, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern u8 *g_spot_record_table __attribute__((sda));
extern s32 level_get_pending_value(void);
extern u8 *moby_get_motion_data(u8 *arg0);
extern f32 math_random_angle(void);
extern f32 FastCos(f32 f12);
extern s32 FastTweenColor(s32 a0, s32 a1, f32 f12);
extern f32 func_00309B38(f32 f12, f32 f13);
extern u8 func_L10_00423780(void);
extern s32 FastTweenColor(s32 a0, s32 a1, f32 f12);
extern s32 g_current_map_index[] __attribute__((sda));

/* Sets a flying piece up and places it at a random point around the current spot record (PAL copy of hrugis_init_flying_piece). */
void hrugis_init_flying_piece_pal(Moby *moby) {
    HrugisInitFlyingPieceVars *vars = moby->pvars;
    u8 *table;
    f32 radius, yaw, pitch;

    moby->state = 1;
    moby->flags |= MOBY_OWN_MATRIX;
    *(s32 *)((u8 *)func_0037BA88(moby) + 0x148) = 10;
    func_0037CCB0(moby, 1);
    table = g_spot_record_table + *(s32 *)g_mission_state * 128;
    vars->unk_26C = -1;
    vars->unk_180 = 10.0f;
    vars->unk_268 = 0;
    moby->scale = 0.04f;
    radius = math_random_float_range(0.0f, *(f32 *)table);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(moby->position, radius, yaw, pitch);
    FastVecAdd(moby->position, table + 0x30, moby->position);
}
