#include "common.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/slot_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float g_active_slot_effect_count __attribute__((sda));
extern s32 g_slot_effect_in_use[5] MACRO_ADDR;
extern u8 g_camera_l23[];
extern void part_spawn_blue_explosion_pal(void *);

/* spawns object 0x11DF at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at g_camera_l23 + 0x140 */
void *slot_effect_create_pal(u8 *pos, Moby *parent, s32 shake_camera, float scale, s32 a3, s32 a4, s32 a5,
                        s32 a6, s32 a7, s32 value8, s32 a9, s32 a10, s32 a11, s32 a12) {
    VecQuad sphere;
    VecQuad from_hero;
    s32 i;
    Moby *moby;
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
    moby = CreateMoby(MOBY_CLASS_SLOT_EFFECT);
    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        vars->slot_index = i;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows, parent->rot_rows[0]);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->unk_20 = a3;
        vars->unk_24 = a4;
        vars->unk_28 = a5;
        vars->unk_2C = a6;
        vars->unk_14 = scale;
        vars->unk_30 = a7;
        vars->unk_34 = a9;
        vars->unk_48 = a12;
        vars->unk_00 = 0x32;
        vars->unk_02 = 0x32;
        vars->big_scale = scale + scale;
        vars->glow_scale = scale * 4.0f;
        vars->unk_1C = a10;
        vars->unk_38 = a11;
        vars->aim_check = value8;
        vars->spin_speed = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            vars->delay = 0x15;
            vars->unk_10 = 0.04761905f;
            if (fast_vec_dist(pos, g_camera_l23 + 0x140) < 48.0f && shake_camera != 0) {
                u8 *hero_block = g_camera_l23;
                *(s32 *)(hero_block + 0x16C) = 0;
                *(s32 *)(hero_block + 0x168) = 0x21;
                *(float *)(hero_block + 0x160) = 0.075f;
            }
            if (vars->aim_check != 0) {
                FastVecSub(&from_hero, moby->position, g_camera_l23 + 0x140);
                vec_scale_to_length(&from_hero, &from_hero, 1.0f);
                angle = FastArcSin(FastVecDot(&from_hero, g_camera_l23 + 0x370));
                if ((PI / 2) - angle < DEG(26)) {
                    vars->aim_check = 1;
                } else {
                    vars->aim_check = 0;
                }
            }
        } else {
            vars->delay = 0;
            vars->aim_check = 0;
        }
        part_spawn_blue_explosion_pal(moby);
    }
    return moby;
}
