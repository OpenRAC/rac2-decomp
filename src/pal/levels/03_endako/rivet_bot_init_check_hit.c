#include "names.h"
/* func_PAL_L03_00422F18, the PAL copy of func_L03_0041DAD0: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_L03_0041E240 becomes func_PAL_L03_00423688. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RivetBotInitCheckHitVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x64];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ f32 unk_124;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ u8 pad_12C[0x4];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0x9C];
    /* 0x1D8 */ s32 unk_1D8;
    /* 0x1DC */ u8 pad_1DC[0x34];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ u8 pad_218[0x138];
    /* 0x350 */ s32 unk_350;
} RivetBotInitCheckHitVars;

extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern float g_rivet_bot_rate_c __attribute__((sda));
extern float g_rivet_bot_rate_a __attribute__((sda));
extern float g_rivet_bot_rate_b __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern void DeleteMoby(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void rivet_bot_mark_stream_pal(u8 *);


/* Rivet bot init and hit check: sets it up on its first frame, then marks the stream when it is hit (PAL). */
void rivet_bot_init_check_hit_pal(Moby *moby) {
    RivetBotInitCheckHitVars *state = moby->pvars;

    if (moby->state == 0) {
        ((u8 *)state)[0x48] = FloatToInt(20.0f);
        ((u8 *)state)[0x4A] = FloatToInt(14.399999618530273f);
        ((u8 *)state)[0x60] = 7;
        state->unk_8C = 0.4000000059604645f;
        state->unk_98 = 3;
        state->unk_80 = 0.5f;
        state->unk_84 = 0.5f;
        state->unk_90 = moby->position[2] - 2.0f;
        state->unk_138 |= 0x15;
        state->unk_134 = 0.05000000074505806f;
        state->unk_104 = 0.25f;
        state->unk_100 = 0.5f;
        state->unk_108 = 0.75f;
        state->unk_10C = 0.75f;
        state->unk_110 = 0.7853982448577881f;
        state->unk_130 = 0.523598849773407f;
        ((u8 *)state)[0x28] = 3;
        state->unk_1D8 = -1;
        state->unk_350 = -1;
        if (state->unk_210 == -1) {
            DeleteMoby(moby);
            return;
        }
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 0)
            anim_start_blended_pal(moby, 0, 0, 0);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_pose_buffer) < 48.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x2D;
        }
    }
    state->unk_128 = g_rivet_bot_rate_c * 0.020000001f;
    state->unk_120 = g_rivet_bot_rate_a * 0.00040000002f;
    state->unk_124 = g_rivet_bot_rate_b * 0.00040000002f;
    if (moby_apply_damage_to_object_pal(moby, (u8 *)state + 0x50, 0))
        rivet_bot_mark_stream_pal(moby);
    weapon_select_aim_target(moby, state->unk_214, 0, 0, 16.0f, 0.0f);
}
