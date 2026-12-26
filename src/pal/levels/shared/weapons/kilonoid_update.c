#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct KilonoidVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x8];
    /* 0x2C */ s32 kilonoid_state;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0x2];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
} KilonoidVars;

/* func_PAL_L00_003D8AB8, the PAL copy of func_L00_003D4A20: the same C, with
 * two 50 Hz scales, the 10 > 8 and 20 > 17 frame counts, and the two floats
 * rescaled. The two stores above the first scale are indexed, so the global
 * read can move above them and ahead of the division guard, as in retail.
 * Kilonoid update. The four active slots require -G16. This unit also uses
 * the qualified copy, expression-order and unsplit-GCSE profiles. */
typedef unsigned int KilonoidQuad __attribute__((mode(TI)));

extern int g_game_l00_mode __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_active_tether_object __attribute__((sda));
extern int g_kilonoid_state_value __attribute__((sda)), g_kilonoid_fade_frames __attribute__((sda)), g_kilonoid_random_min __attribute__((sda)), g_kilonoid_random_max __attribute__((sda)), g_kilonoid_color_alpha __attribute__((sda));
extern float g_kilonoid_vector_scale __attribute__((sda)), g_kilonoid_float_min __attribute__((sda)), g_kilonoid_float_max __attribute__((sda)), g_kilonoid_effect_size __attribute__((sda));
/* The creator scans four pointer slots (003D3E54: index < 4). */
extern unsigned char *g_kilonoid_slots[4] __attribute__((sda));
extern unsigned char g_sound_state[] __attribute__((nosda));
extern void anim_start_blended_pal(char *, int, int, int);
extern int ref_L00_003D4A20_01(int, int, char *);
extern float ref_L00_003D4A20_02(void);
extern float ref_L00_003D4A20_03(void *, void *);
extern void ref_L00_003D4A20_04(void *, void *, void *);
extern void ref_L00_003D4A20_05(void *, void *, void *);
extern void ref_L00_003D4A20_06(int);
extern int ref_L00_003D4A20_07(int, int);
extern float ref_L00_003D4A20_08(float, float);
extern void ref_L00_003D4A20_09(char *, char *);
extern void synthenoid_l00_update_movement_pal(char *, char *);
extern void kilonoid_fire_shot_pal(char *, char *);
extern int ref_L00_003D4A20_12(void *);
extern void ref_L00_003D4A20_13(char *);
extern void ref_L00_003D4A20_14(void *, float);
extern int func_001163B0(void);
extern void ref_L00_003D4A20_15(void *, int, int, int, int, void *, int, float, float, float);
extern float ref_L00_003D4A20_16(float, float);
extern void ref_L00_003D4A20_17(void *, void *, void *, float);
extern void ref_L00_003D4A20_18(void *, void *, void *, float);
extern void ref_L00_003D4A20_19(void *, void *);
extern void ref_L00_003D4A20_20(char *, float);
extern void part_emit_drifting_from_moby_pal(char *, char *);
extern void ref_L00_003D4A20_22(void *, void *, float);
extern float ref_L00_003D4A20_23(float);
extern void ref_L00_003D4A20_24(void *, void *, float);
extern void ref_L00_003D4A20_25(void *, void *, void *);

static __inline__ void ReleaseSound(int index, unsigned char *object)
{
    unsigned char *entry;
    if (index != -1) {
        entry = g_sound_state + index * 0x70;
        if (*(unsigned char **)(entry + 0x88) == object && entry[0x74])
            ref_L00_003D4A20_06(index);
    }
}

typedef struct {
    unsigned char pad000[0x34];
    unsigned short flags;
    unsigned char pad036[0x96];
    float w0;
    unsigned char pad0d0[0xc];
    float w1;
    unsigned char pad0e0[0xc];
    float w2;
} KilonoidObjectView;

void kilonoid_update_pal(Moby *object)
{
    float temp[4];
    KilonoidQuad zero;
    KilonoidVars *state;
    char *hero_moby;
    int displaced, r, g, b, color, flip, n;
    float f;
    if (!object)
        return;
    state = object->pvars;
    if (!state)
        return;
    if (g_game_l00_mode) {
        state->unk_46 = 1;
        ((KilonoidObjectView *)object)->flags |= 0x41;
        return;
    }
    if (state->unk_46 == 1) ((KilonoidObjectView *)object)->flags &= 0xffbe;
    object->scale += (object->pclass->scale-object->scale)*0.1f;
    switch (object->state) {
    case 0:
        qzero_nc(state);
        qzero_nc((char *)state+0x10);
        ((char *)state)[0x26] = 0;
        state->unk_20 = 0;
        state->unk_46 = 0;
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 8);
        object->update_dist = 255;
        ((short *)object)[0x32/2] = 255;
        ((char *)state)[0x25] = 0;
        ((int *)state)[0x30/4] = 0;
        state->kilonoid_state = ((s32)(g_kilonoid_state_value) * 5 + 2) / 6;
        *(KilonoidQuad *)((char *)state + 0x60) = *(KilonoidQuad *)(&g_hero.motion);
        {
            unsigned char *current = g_sound_state + (signed char)((char *)state)[0x27] * 0x70;
            if (*(unsigned char **)(current+0x88) != object || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                ((char *)state)[0x27] = -1;
                if (*(unsigned char **)(fallback+0x88) != object || !fallback[0x74])
                    ((char *)state)[0x27] = ref_L00_003D4A20_01(1, 4, object);
            }
        }
        qzero_nc((char *)state+0x10);
        state->unk_48 = ref_L00_003D4A20_02();
        state->unk_4C = ref_L00_003D4A20_02();
        state->unk_54 = ref_L00_003D4A20_02();
        state->unk_50 = 0;
        object->state = 1;
        break;
    case 1:
        if ((object->anim_flags&MOBY_ANIM_ENDED) && object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 10);
        {
            unsigned char *current = g_sound_state + (signed char)((char *)state)[0x27] * 0x70;
            if (*(unsigned char **)(current+0x88) != object || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                ((char *)state)[0x27] = -1;
                if (*(unsigned char **)(fallback+0x88) != object || !fallback[0x74])
                    ((char *)state)[0x27] = ref_L00_003D4A20_01(1, 4, object);
            }
        }
        displaced = 0;
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP && ref_L00_003D4A20_03((char *)state+0x60, (&g_hero.motion))>400.0f) displaced = 1;
        if (displaced) {
            if (g_current_map_index == 7 && g_hero.ground_moby && g_hero.ground_moby->oclass == 0x11d9) {
                ref_L00_003D4A20_04(temp, (&g_hero.motion), (char *)state+0x60);
                ref_L00_003D4A20_05(object->position, object->position, temp);
            } else {
                ReleaseSound((signed char)((char *)state)[0x27], object);
                ((char *)state)[0x27] = -1;
                object->alpha = 128;
                qzero_nc((char *)state+0x10);
                goto destroy;
            }
        }
        *(KilonoidQuad *)((char *)state + 0x60) = *(KilonoidQuad *)(&g_hero.motion);
        if (state->unk_20>17 && (object->anim_flags&MOBY_ANIM_ENDED)) {
            if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, ((s32)(ref_L00_003D4A20_07(7, 12)) * 5 + 2) / 6);
            object->anim_speed = ref_L00_003D4A20_08(0.95f, 1.05f);
        }
        if ((unsigned char)((char *)state)[0x25]<state->unk_40 && g_hero.state.control_mode != 22 && g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            ref_L00_003D4A20_09(object, state);
            synthenoid_l00_update_movement_pal(object, state);
        } else {
            qzero_nc((char *)state+0x10);
            state->unk_20 = g_kilonoid_fade_frames;
            ReleaseSound((signed char)((char *)state)[0x27], object);
            ((char *)state)[0x27] = -1;
            ref_L00_003D4A20_01(2, 0, object);
            object->state = 2;
        }
        kilonoid_fire_shot_pal(object, state);
        break;
    case 2:
        ReleaseSound((signed char)((char *)state)[0x27], object);
        ((char *)state)[0x27] = -1;
        if (ref_L00_003D4A20_12(&state->unk_20)) {
            ReleaseSound((signed char)((char *)state)[0x27], object);
            ((char *)state)[0x27] = -1;
            object->alpha = 128;
            qzero_nc((char *)state+0x10);
destroy:
            ((KilonoidObjectView *)object)->flags &= 0xfdff;
            if (state->unk_38 != -1)
                g_kilonoid_slots[state->unk_38] = 0;
            ref_L00_003D4A20_13(object);
            return;
        }
        zero = 0;
        qcopy(temp, object->position);
        ref_L00_003D4A20_14(temp, g_kilonoid_vector_scale);
        r = (func_001163B0()+48)&63;
        g = (func_001163B0()+32)&63;
        b = func_001163B0()&47;
        r |= g << 8;
        r |= b << 16;
        color = r | (g_kilonoid_color_alpha << 24);
        flip = func_001163B0()%2;
        if (state->unk_20&1) flip = -flip;
        n = ref_L00_003D4A20_07(g_kilonoid_random_min, g_kilonoid_random_max);
        f = ref_L00_003D4A20_08(g_kilonoid_float_min, g_kilonoid_float_max);
        ref_L00_003D4A20_15(temp, n, color, 2, flip, &zero, 0, f, 0.001f, g_kilonoid_effect_size*0.00040000002f);
        ((KilonoidObjectView *)object)->flags |= 0x200;
        object->alpha -= 128/g_kilonoid_fade_frames;
        object->rot[2] = ref_L00_003D4A20_16(object->rot[2], 0.5026549f);
        break;
    }
    if (!object->state) goto basis;
    {
        unsigned char *position = object->position;
        if (!g_active_tether_object) {
            if (g_hero.state.current == HERO_STATE_GRIND) ref_L00_003D4A20_05(position, position, (g_hero.motion.resolved_velocity));
            else {
                ref_L00_003D4A20_05(temp, position, (g_hero.motion.platform_carry));
                ref_L00_003D4A20_17(position, position, temp, 0.4f);
                ref_L00_003D4A20_18(position, position, temp, 0.625f);
            }
        }
        ref_L00_003D4A20_19(position, position);
        ref_L00_003D4A20_20(object, 0.3f);
        part_emit_drifting_from_moby_pal(object, state);
    }
basis:
    hero_moby = g_hero.moby;
    qcopy(object->rot_rows, hero_moby+0xc0);
    qcopy(object->rot_rows[1], hero_moby+0xd0);
    qcopy(object->rot_rows[2], hero_moby+0xe0);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(object->rot_rows, hero_moby+0xd0);
        ref_L00_003D4A20_22(object->rot_rows[1], hero_moby+0xc0, -1.0f);
    }
    f = object->rot[2];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows[2], f);
        ref_L00_003D4A20_25(object->rot_rows, object->rot_rows, temp);
        ref_L00_003D4A20_25(object->rot_rows[1], object->rot_rows[1], temp);
    }
    f = object->rot[1];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows[1], f);
        ref_L00_003D4A20_25(object->rot_rows, object->rot_rows, temp);
        ref_L00_003D4A20_25(object->rot_rows[2], object->rot_rows[2], temp);
    }
    f = object->rot[0];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(temp, object->rot_rows, f);
        ref_L00_003D4A20_25(object->rot_rows[1], object->rot_rows[1], temp);
        ref_L00_003D4A20_25(object->rot_rows[2], object->rot_rows[2], temp);
    }
    ((KilonoidObjectView *)object)->w0 = ((KilonoidObjectView *)object)->w1 = ((KilonoidObjectView *)object)->w2 = 0.0f;
    return;
}
