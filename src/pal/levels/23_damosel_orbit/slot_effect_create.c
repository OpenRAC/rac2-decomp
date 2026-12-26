#include "include_asm.h"

#include "common.h"
#include "pvars/slot_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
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
extern void part_spawn_blue_explosion_pal(void *);

/* spawns object 0x11DF at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at D_L23_001BA500 + 0x140 */
void *slot_effect_create_pal(u8 *pos, u8 *parent, s32 flag, float scale, s32 value3, s32 value4, s32 value5,
                        s32 value6, s32 value7, s32 value8, s32 value9, s32 value10, s32 value11, s32 value12) {
    VecQuad sphere;
    VecQuad dir;
    s32 i;
    Moby *effect;
    SlotEffectVars *vars;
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
    effect = CreateMoby(0x11DF);
    if (effect != 0) {
        vars = effect->pvars;
        effect->update_dist = 0xFF;
        effect->draw_dist = 0xFF;
        effect->state = 0;
        vars->slot_index = i;
        qcopy(effect->position, pos);
        effect->position[3] = 1.0f;
        qcopy(effect->rot_rows, parent + 0xC0);
        qcopy(effect->rot_rows[1], parent + 0xD0);
        qcopy(effect->rot_rows[2], parent + 0xE0);
        effect->rot_rows[0][3] = effect->rot_rows[1][3] = effect->rot_rows[2][3] = 0.0f;
        vars->unk_20 = value3;
        vars->unk_24 = value4;
        vars->unk_28 = value5;
        vars->unk_2C = value6;
        vars->unk_14 = scale;
        vars->unk_30 = value7;
        vars->unk_34 = value9;
        vars->unk_48 = value12;
        vars->unk_00 = 0x32;
        vars->unk_02 = 0x32;
        vars->big_scale = scale + scale;
        vars->glow_scale = scale * 4.0f;
        vars->unk_1C = value10;
        vars->unk_38 = value11;
        vars->aim_check = value8;
        vars->spin_speed = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, effect->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            vars->delay = 0x15;
            vars->unk_10 = 0.04761905f;
            if (fast_vec_dist(pos, g_hero_l23_state_block + 0x140) < 48.0f && flag != 0) {
                u8 *ref = g_hero_l23_state_block;
                *(s32 *)(ref + 0x16C) = 0;
                *(s32 *)(ref + 0x168) = 0x21;
                *(float *)(ref + 0x160) = 0.075f;
            }
            if (vars->aim_check != 0) {
                FastVecSub(&dir, effect->position, g_hero_l23_state_block + 0x140);
                vec_scale_to_length(&dir, &dir, 1.0f);
                angle = FastArcSin(FastVecDot(&dir, g_hero_l23_state_block + 0x370));
                if (1.5707964f - angle < 0.45378566f) {
                    vars->aim_check = 1;
                } else {
                    vars->aim_check = 0;
                }
            }
        } else {
            vars->delay = 0;
            vars->aim_check = 0;
        }
        part_spawn_blue_explosion_pal(effect);
    }
    return effect;
}
