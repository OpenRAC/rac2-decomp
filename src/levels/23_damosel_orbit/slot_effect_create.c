#include "common.h"
#include "structs/explosion.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* number of live effects of this kind, and the five slots they occupy */
extern float g_active_slot_effect_count __attribute__((sda));
extern s32 g_slot_effect_in_use[5] MACRO_ADDR;
extern u8 g_camera_l23[];

typedef struct {
    /* 0x000 */ u8 pad_000[0x160];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 pad_164[0x4];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
} SlotEffectCreateHeroBlock;

/* spawns object 0x11DF at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at g_camera_l23 + 0x140 */
/* Creates an effect object in one of five free slots, if any is free. It also shakes the
   camera when the hero is close. */
void *slot_effect_create(u8 *pos, Moby *parent, s32 shake_camera, float scale, s32 a3, s32 a4, s32 a5,
                        s32 a6, s32 a7, s32 aim_check, s32 a9, s32 a10, s32 a11, s32 a12) {
    VecQuad sphere;
    VecQuad from_hero;
    s32 i;
    Moby *moby;
    ExplosionVars *pvars;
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
        pvars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        pvars->owner_or_slot = i;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows, parent->rot_rows);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        pvars->moon_rocks = a3;
        pvars->silvers = a4;
        pvars->molten_rocks = a5;
        pvars->clouds = a6;
        pvars->scale = scale;
        pvars->lines = a7;
        pvars->has_shell = a9;
        pvars->texture = a12;
        pvars->life = 0x3C;
        pvars->timer = 0x3C;
        pvars->double_scale = scale + scale;
        pvars->quadruple_scale = scale * 4.0f;
        pvars->has_flash = a10;
        pvars->extra = a11;
        pvars->has_distortion = aim_check;
        pvars->roll_degrees = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            pvars->flash_frames = 0x19;
            pvars->flash_step = 0.04f;
            if (fast_vec_dist(pos, g_camera_l23 + 0x140) < 48.0f && shake_camera != 0) {
                SlotEffectCreateHeroBlock *hero_block = g_camera_l23;
                hero_block->unk_16C = 0;
                hero_block->unk_168 = 0x28;
                hero_block->unk_160 = 0.075f;
            }
            if (pvars->has_distortion != 0) {
                FastVecSub(&from_hero, moby->position, g_camera_l23 + 0x140);
                vec_scale_to_length(&from_hero, &from_hero, 1.0f);
                angle = FastArcSin(FastVecDot(&from_hero, g_camera_l23 + 0x370));
                if ((PI / 2) - angle < DEG(26)) {
                    pvars->has_distortion = 1;
                } else {
                    pvars->has_distortion = 0;
                }
            }
        } else {
            pvars->flash_frames = 0;
            pvars->has_distortion = 0;
        }
        part_spawn_blue_explosion(moby);
    }
    return moby;
}
