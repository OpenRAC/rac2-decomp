#include "common.h"
#include "pvars/slot_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* number of live effects of this kind, and the five slots they occupy */
extern float g_active_slot_effect_count __attribute__((sda));
extern s32 g_slot_effect_in_use[5] MACRO_ADDR;
extern u8 g_hero_l23_state_block[];

extern float math_random_signed_float_range(float, float);
extern s32 fast_bsphere_check(void *, float);
extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern void part_spawn_blue_explosion(void *);

/* spawns object 0x11DF at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at D_L23_001BA500 + 0x140 */
/* Creates an effect object in one of five free slots, if any is free. It also shakes the
   camera when the hero is close. */
void *slot_effect_create(u8 *pos, Moby *parent, s32 shake_camera, float scale, s32 a3, s32 a4, s32 a5,
                        s32 a6, s32 a7, s32 aim_check, s32 a9, s32 a10, s32 a11, s32 a12) {
    VecQuad sphere;
    VecQuad from_hero;
    s32 i;
    Moby *moby;
    SlotEffectVars *pvars;
    float angle;

    if (g_active_slot_effect_count == -1.0f) {
        for (i = 0; i < 5; i++) {
            g_slot_effect_in_use[i] = 0;
        }
        g_active_slot_effect_count = 0.0f;
    }
    if (g_active_slot_effect_count >= 5.0f) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (g_slot_effect_in_use[i] == 0) {
            break;
        }
    }
    g_active_slot_effect_count += 1.0f;
    g_slot_effect_in_use[i] = 1;
    moby = CreateMoby(0x11DF /* moby class 4575 */);
    if (moby != 0) {
        pvars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        pvars->slot_index = i;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows, parent->rot_rows);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        pvars->unk_20 = a3;
        pvars->unk_24 = a4;
        pvars->unk_28 = a5;
        pvars->unk_2C = a6;
        pvars->unk_14 = scale;
        pvars->unk_30 = a7;
        pvars->unk_34 = a9;
        pvars->unk_48 = a12;
        pvars->unk_00 = 0x3C;
        pvars->unk_02 = 0x3C;
        pvars->big_scale = scale + scale;
        pvars->glow_scale = scale * 4.0f;
        pvars->unk_1C = a10;
        pvars->unk_38 = a11;
        pvars->aim_check = aim_check;
        pvars->spin_speed = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            pvars->delay = 0x19;
            pvars->unk_10 = 0.04f;
            if (fast_vec_dist(pos, g_hero_l23_state_block + 0x140) < 48.0f && shake_camera != 0) {
                u8 *hero_block = g_hero_l23_state_block;
                *(s32 *)(hero_block + 0x16C) = 0;
                *(s32 *)(hero_block + 0x168) = 0x28;
                *(float *)(hero_block + 0x160) = 0.075f;
            }
            if (pvars->aim_check != 0) {
                FastVecSub(&from_hero, moby->position, g_hero_l23_state_block + 0x140);
                vec_scale_to_length(&from_hero, &from_hero, 1.0f);
                angle = FastArcSin(FastVecDot(&from_hero, g_hero_l23_state_block + 0x370));
                if (1.5707964f - angle < 0.45378566f) {
                    pvars->aim_check = 1;
                } else {
                    pvars->aim_check = 0;
                }
            }
        } else {
            pvars->delay = 0;
            pvars->aim_check = 0;
        }
        part_spawn_blue_explosion(moby);
    }
    return moby;
}
