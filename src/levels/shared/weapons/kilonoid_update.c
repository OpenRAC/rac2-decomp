#include "common.h"
#include "structs/moby.h"

/* Kilonoid update. The four active slots require -G16. This unit also uses
 * the qualified copy, expression-order and unsplit-GCSE profiles. */
typedef unsigned int KilonoidQuad __attribute__((mode(TI)));

extern int g_game_l00_mode __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_active_tether_object __attribute__((sda));
extern int g_kilonoid_state_value __attribute__((sda)), g_kilonoid_fade_frames __attribute__((sda)), g_kilonoid_random_min __attribute__((sda)), g_kilonoid_random_max __attribute__((sda)), g_kilonoid_color_alpha __attribute__((sda));
extern float g_kilonoid_vector_scale __attribute__((sda)), g_kilonoid_float_min __attribute__((sda)), g_kilonoid_float_max __attribute__((sda)), g_kilonoid_effect_size __attribute__((sda));
/* The creator scans four pointer slots (003D3E54: index < 4). */
extern unsigned char *g_kilonoid_slots[4] __attribute__((sda));
typedef struct {
    unsigned char pad000[0x80];
    float position[4];
    unsigned char pad090[0x90];
    float displacement[4];
    unsigned char pad130[0x20];
    float velocity[4];
    unsigned char pad160[0x1dc];
    char *attached;
    unsigned char pad340[0x1f50];
    char *moby;
    int state;
    int pad2298;
    int mode;
    unsigned char pad22a0[0x14];
    unsigned char flag;
} KilonoidHeroView;
extern KilonoidHeroView g_hero_state __attribute__((nosda));
extern unsigned char g_sound_state[] __attribute__((nosda));
extern void ref_L00_003D4A20_00(char *, int, int, int);
extern int ref_L00_003D4A20_01(int, int, char *);
extern float ref_L00_003D4A20_02(void);
extern float ref_L00_003D4A20_03(void *, void *);
extern void ref_L00_003D4A20_04(void *, void *, void *);
extern void ref_L00_003D4A20_05(void *, void *, void *);
extern void ref_L00_003D4A20_06(int);
extern int ref_L00_003D4A20_07(int, int);
extern float ref_L00_003D4A20_08(float, float);
extern void ref_L00_003D4A20_09(char *, char *);
extern void ref_L00_003D4A20_10(char *, char *);
extern void ref_L00_003D4A20_11(char *, char *);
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
extern void ref_L00_003D4A20_21(char *, char *);
extern void ref_L00_003D4A20_22(void *, void *, float);
extern float ref_L00_003D4A20_23(float);
extern void ref_L00_003D4A20_24(void *, void *, float);
extern void ref_L00_003D4A20_25(void *, void *, void *);

/* Releases sound slot index, but only if it is in use and still belongs to the given object. */
static __inline__ void ReleaseSound(int slot, unsigned char *owner)
{
    unsigned char *sound;
    if (slot != -1) {
        sound = g_sound_state + slot * 0x70;
        if (*(unsigned char **)(sound + 0x88) == owner && sound[0x74])
            ref_L00_003D4A20_06(slot);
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

/* Per-frame update of a kilonoid: it follows the hero, runs its shooting helpers while it has
   shots left, then fades out and frees its slot. A jump of the hero too large for one frame also
   removes it, except on map 7 next to a moby of class 4569. */
void kilonoid_update(Moby *moby)
{
    float scratch[4];
    KilonoidQuad zero;
    char *vars, *hero_moby;
    int displaced, r, g, b, color, spin_direction, n;
    float f;
    if (!moby)
        return;
    vars = moby->pvars;
    if (!vars)
        return;
    if (g_game_l00_mode) {
        *(short *)(vars+0x46) = 1;
        ((KilonoidObjectView *)moby)->flags |= 0x41;
        return;
    }
    if (*(short *)(vars+0x46) == 1) ((KilonoidObjectView *)moby)->flags &= 0xffbe;
    moby->scale += (*(float *)(moby->pclass+0x24)-moby->scale)*0.1f;
    switch (moby->state) {
    case 0:
        qzero_nc(vars);
        qzero_nc(vars+0x10);
        vars[0x26] = 0;
        *(int *)(vars+0x20) = 0;
        *(short *)(vars+0x46) = 0;
        if (moby->next_seq) ref_L00_003D4A20_00(moby, 0, 0, 10);
        moby->update_dist = 255;
        moby->draw_dist = 255;
        vars[0x25] = 0;
        *(int *)(vars+0x30) = 0;
        *(int *)(vars+0x2c) = g_kilonoid_state_value;
        *(KilonoidQuad *)(vars+0x60) = *(KilonoidQuad *)g_hero_state.position;
        {
            unsigned char *current = g_sound_state + (signed char)vars[0x27] * 0x70;
            if (*(unsigned char **)(current+0x88) != moby || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                vars[0x27] = -1;
                if (*(unsigned char **)(fallback+0x88) != moby || !fallback[0x74])
                    vars[0x27] = ref_L00_003D4A20_01(1, 4, moby);
            }
        }
        qzero_nc(vars+0x10);
        *(float *)(vars+0x48) = ref_L00_003D4A20_02();
        *(float *)(vars+0x4c) = ref_L00_003D4A20_02();
        *(float *)(vars+0x54) = ref_L00_003D4A20_02();
        *(int *)(vars+0x50) = 0;
        moby->state = 1;
        break;
    case 1:
        if ((moby->anim_flags&2) && moby->next_seq != 1) ref_L00_003D4A20_00(moby, 1, 0, 10);
        {
            unsigned char *current = g_sound_state + (signed char)vars[0x27] * 0x70;
            if (*(unsigned char **)(current+0x88) != moby || !current[0x74]) {
                unsigned char *fallback = g_sound_state - 0x70;
                vars[0x27] = -1;
                if (*(unsigned char **)(fallback+0x88) != moby || !fallback[0x74])
                    vars[0x27] = ref_L00_003D4A20_01(1, 4, moby);
            }
        }
        displaced = 0;
        if (g_hero_state.state != 129 && ref_L00_003D4A20_03(vars+0x60, g_hero_state.position)>400.0f) displaced = 1;
        if (displaced) {
            if (g_current_map_index == 7 && g_hero_state.attached && *(short *)(g_hero_state.attached+0xaa) == 0x11d9 /* moby class 4569 */) {
                ref_L00_003D4A20_04(scratch, g_hero_state.position, vars+0x60);
                ref_L00_003D4A20_05(moby->position, moby->position, scratch);
            } else {
                ReleaseSound((signed char)vars[0x27], moby);
                vars[0x27] = -1;
                moby->alpha = 128;
                qzero_nc(vars+0x10);
                goto destroy;
            }
        }
        *(KilonoidQuad *)(vars+0x60) = *(KilonoidQuad *)g_hero_state.position;
        if (*(int *)(vars+0x20)>20 && (moby->anim_flags&2)) {
            if (moby->next_seq != 1) ref_L00_003D4A20_00(moby, 1, 0, ref_L00_003D4A20_07(7, 12));
            moby->anim_speed = ref_L00_003D4A20_08(0.95f, 1.05f);
        }
        if ((unsigned char)vars[0x25]<*(int *)(vars+0x40) && g_hero_state.mode != 22 && g_hero_state.mode != 20 && !g_hero_state.flag) {
            ref_L00_003D4A20_09(moby, vars);
            ref_L00_003D4A20_10(moby, vars);
        } else {
            qzero_nc(vars+0x10);
            *(int *)(vars+0x20) = g_kilonoid_fade_frames;
            ReleaseSound((signed char)vars[0x27], moby);
            vars[0x27] = -1;
            ref_L00_003D4A20_01(2, 0, moby);
            moby->state = 2;
        }
        ref_L00_003D4A20_11(moby, vars);
        break;
    case 2:
        ReleaseSound((signed char)vars[0x27], moby);
        vars[0x27] = -1;
        if (ref_L00_003D4A20_12(vars+0x20)) {
            ReleaseSound((signed char)vars[0x27], moby);
            vars[0x27] = -1;
            moby->alpha = 128;
            qzero_nc(vars+0x10);
destroy:
            ((KilonoidObjectView *)moby)->flags &= 0xfdff;
            if (*(int *)(vars+0x38) != -1)
                g_kilonoid_slots[*(int *)(vars+0x38)] = 0;
            ref_L00_003D4A20_13(moby);
            return;
        }
        zero = 0;
        qcopy(scratch, moby->position);
        ref_L00_003D4A20_14(scratch, g_kilonoid_vector_scale);
        r = (func_001163B0()+48)&63;
        g = (func_001163B0()+32)&63;
        b = func_001163B0()&47;
        r |= g << 8;
        r |= b << 16;
        color = r | (g_kilonoid_color_alpha << 24);
        spin_direction = func_001163B0()%2;
        if (*(int *)(vars+0x20)&1) spin_direction = -spin_direction;
        n = ref_L00_003D4A20_07(g_kilonoid_random_min, g_kilonoid_random_max);
        f = ref_L00_003D4A20_08(g_kilonoid_float_min, g_kilonoid_float_max);
        ref_L00_003D4A20_15(scratch, n, color, 2, spin_direction, &zero, 0, f, 0.001f, g_kilonoid_effect_size*0.00027777778f);
        ((KilonoidObjectView *)moby)->flags |= 0x200;
        moby->alpha -= 128/g_kilonoid_fade_frames;
        moby->rot[2] = ref_L00_003D4A20_16(moby->rot[2], 0.41887909f);
        break;
    }
    if (!moby->state) goto basis;
    {
        unsigned char *position = moby->position;
        if (!g_active_tether_object) {
            if (g_hero_state.state == 39) ref_L00_003D4A20_05(position, position, g_hero_state.displacement);
            else {
                ref_L00_003D4A20_05(scratch, position, g_hero_state.velocity);
                ref_L00_003D4A20_17(position, position, scratch, 0.4f);
                ref_L00_003D4A20_18(position, position, scratch, 0.625f);
            }
        }
        ref_L00_003D4A20_19(position, position);
        ref_L00_003D4A20_20(moby, 0.3f);
        ref_L00_003D4A20_21(moby, vars);
    }
basis:
    hero_moby = g_hero_state.moby;
    /* Take the hero's orientation, then turn it by the angles at +0xF0 to +0xF8. */
    qcopy(moby->rot_rows, hero_moby+0xc0);
    qcopy(moby->rot_rows[1], hero_moby+0xd0);
    qcopy(moby->rot_rows[2], hero_moby+0xe0);
    if (g_hero_state.mode == 15) {
        qcopy(moby->rot_rows, hero_moby+0xd0);
        ref_L00_003D4A20_22(moby->rot_rows[1], hero_moby+0xc0, -1.0f);
    }
    f = moby->rot[2];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows[2], f);
        ref_L00_003D4A20_25(moby->rot_rows, moby->rot_rows, scratch);
        ref_L00_003D4A20_25(moby->rot_rows[1], moby->rot_rows[1], scratch);
    }
    f = moby->rot[1];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows[1], f);
        ref_L00_003D4A20_25(moby->rot_rows, moby->rot_rows, scratch);
        ref_L00_003D4A20_25(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    f = moby->rot[0];
    if (ref_L00_003D4A20_23(f)>0.00001f) {
        ref_L00_003D4A20_24(scratch, moby->rot_rows, f);
        ref_L00_003D4A20_25(moby->rot_rows[1], moby->rot_rows[1], scratch);
        ref_L00_003D4A20_25(moby->rot_rows[2], moby->rot_rows[2], scratch);
    }
    ((KilonoidObjectView *)moby)->w0 = ((KilonoidObjectView *)moby)->w1 = ((KilonoidObjectView *)moby)->w2 = 0.0f;
    return;
}
