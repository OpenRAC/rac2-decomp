#include "names.h"
/* func_PAL_003192E0, the PAL copy of func_00317D78: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; rename func_003181E0 becomes func_PAL_00319748. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyerInitCheckDeathVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x48];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x64];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x18];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0x4];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 pad_14C[0x74];
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0x3C];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 pad_214[0x8];
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0x2C];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x8];
    /* 0x268 */ f32 force_268;
    /* 0x26C */ f32 force_26C;
    /* 0x270 */ u8 pad_270[0x2];
    /* 0x272 */ s16 unk_272;
    /* 0x274 */ u8 pad_274[0x18];
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x4];
    /* 0x2B0 */ f32 unk_2B0;
} FlyerInitCheckDeathVars;

/* In its own unit: level 00's copy calls func_L00_003BAAD0 where the boot calls
   func_PAL_00319748, so that callee must stay an external here. */

#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
typedef struct {
    char pad_000[0x140];
    float pos[3];
} State;
#endif

extern State g_active_camera;
extern short *g_moby_group_lists[];
extern u8 *g_moby_pool_start MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern int FloatToInt(float);
extern float math_random_signed_float_range(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_below(int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int moby_count_group_not_in_state(int, int);
extern int weapon_select_aim_target(void *, int, void *, float, float, int);
extern void flyer_alert_group_on_death_pal(void *);
extern void flyer_alert_group(void *);

/* Sets up a flying enemy on its first frame, then checks its health: on death it alerts its group, hands its role to a group mate and returns 1 (PAL: 50 Hz timings). */
int flyer_init_check_death_pal(Moby *self)
{
    FlyerInitCheckDeathVars *data = self->pvars;
    int result, is_dead;
    short *list;
    Moby *other;
    if (self->state == 0) {
        (s8)self->unk_7E |= 1;
        data->unk_18 = &data->unk_110;
        data->unk_28C = self->position[2];
        self->scale *= 0.75f;
        data->unk_2A8 = -1;
        ((char *)data)[0x48] = FloatToInt(10.0f);
        ((char *)data)[0x4A] = FloatToInt(8.0f);
        if (data->unk_290 == -1.0f)
            data->unk_290 = 0.01745329424738884f * math_random_signed_float_range(25.0f, 100.0f);
        else
            data->unk_290 *= 0.01745329424738884f;
        self->update_dist = 48;
        data->unk_1C0 = data->unk_29C * 0.020000001f;
        /* The -1 bytes between 0x9C and 0x110 keep the 0.85..25.13 constants live one
           insn longer than 0.4 before local-alloc, which gives retail's $f3..$f7. */
        ((char *)data)[0x70] = 11;
        data->unk_7C = 0.120000005f;
        data->unk_80 = 0.080000006f;
        data->unk_84 = 0.006f;
        data->unk_88 = 0.012f;
        data->unk_8C = 0.006f;
        data->unk_9C = 0.4f;
        ((char *)data)[0xCC] = -1; ((char *)data)[0xCD] = -1; ((char *)data)[0xCE] = -1; ((char *)data)[0xCF] = -1; ((char *)data)[0xD2] = -1; ((char *)data)[0xD3] = -1;
        data->unk_110 = 0.85f;
        data->unk_118 = 0.75f;
        data->unk_120 = 1.134464144706726f;
        data->unk_140 = 25.13274383544922f;
        data->unk_298 = 1;
        data->unk_A8 = 3;
        ((char *)data)[0x71] = 0; ((char *)data)[0x72] = 0; ((char *)data)[0x76] = 0; ((char *)data)[0x77] = 0;
        data->unk_90 = 0.5f; data->unk_94 = 0.5f;
        ((char *)data)[0xD6] = 1;
        data->unk_114 = 0;
        data->unk_11C = 0.5f;
        data->unk_13C = 0;
        data->unk_148 |= 0x10;
        moby_set_controller_speed_limits(self, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
        qcopy(data->unk_200, self->position);
        ((char *)data)[0x28] = 3; ((char *)data)[0x2E] = 1;
        data->unk_210 = 1.0f;
        data->unk_21C = 5.0f;
        data->unk_220 = 10.0f;
        data->unk_2B0 = (unsigned char)((char *)data)[0x34];
        data->unk_30 -= 0.5f;
        data->unk_272 = math_random_int_below(10);
        moby_set_state(self, 2, 0);
        if (self->next_seq) anim_start_blended_pal(self, 0, 0, 0);
    }
    if (self->in_view && fast_vec_dist(self->position, g_active_camera.pos) < 48.0f) {
        moby_update_ground_check(self); self->shadow_range = 45;
    }
    is_dead = (unsigned char)((char *)data)[0x2E] == 2;
    result = moby_apply_damage_to_object_pal(self, (char *)data + 0x60, 0);
    if (result || is_dead) {
        flyer_alert_group(self);
        if (result == 4 || result == 5 || is_dead) {
            if ((unsigned char)(s8)self->group <= g_moby_group_count && moby_count_group_not_in_state((unsigned char)(s8)self->group, -1) >= 2) {
                list = g_moby_group_lists[(unsigned char)(s8)self->group];
                do {
                    other = g_moby_pool_start + ((*list & 0x7FFF) << 8);
                    if (other->oclass == 0x99C) {
                        char *other_data = other->pvars;
                        if (!*(int *)(other_data + 0x2AC)) {
                            *(int *)(other_data + 0x2AC) = 1;
                            break;
                        }
                    }
                } while (*list++ >= 0);
            }
        }
    }
    if (is_dead) { flyer_alert_group_on_death_pal(self); return 1; }
    data->unk_258 = weapon_select_aim_target(self, data->unk_250, 0, data->force_268, 10.0f, 0);
    data->unk_25C = weapon_select_aim_target(self, data->unk_254, 0, data->force_26C, 10.0f, 0);
    return 0;
}
