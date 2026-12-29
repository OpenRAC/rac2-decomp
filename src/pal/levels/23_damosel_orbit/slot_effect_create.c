#include "common.h"
#include "structs/explosion.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float g_active_slot_effect_count __attribute__((sda));
extern s32 g_slot_effect_in_use[5] MACRO_ADDR;
extern u8 g_camera_l23[];
extern void part_spawn_blue_explosion_pal(void *);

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
void *slot_effect_create_pal(u8 *pos, Moby *parent, s32 shake_camera, float scale, s32 moon_rocks, s32 silvers, s32 molten_rocks,
                        s32 clouds, s32 lines, s32 value8, s32 has_shell, s32 has_flash, s32 extra, s32 texture) {
    VecQuad sphere;
    VecQuad from_hero;
    s32 i;
    Moby *moby;
    ExplosionVars *vars;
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
        vars->owner_or_slot = i;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows, parent->rot_rows[0]);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->moon_rocks = moon_rocks;
        vars->silvers = silvers;
        vars->molten_rocks = molten_rocks;
        vars->clouds = clouds;
        vars->scale = scale;
        vars->lines = lines;
        vars->has_shell = has_shell;
        vars->texture = texture;
        vars->life = 0x32;
        vars->timer = 0x32;
        vars->double_scale = scale + scale;
        vars->quadruple_scale = scale * 4.0f;
        vars->has_flash = has_flash;
        vars->extra = extra;
        vars->has_distortion = value8;
        vars->roll_degrees = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            vars->flash_frames = 0x15;
            vars->flash_step = 0.04761905f;
            if (fast_vec_dist(pos, g_camera_l23 + 0x140) < 48.0f && shake_camera != 0) {
                SlotEffectCreateHeroBlock *hero_block = g_camera_l23;
                hero_block->unk_16C = 0;
                hero_block->unk_168 = 0x21;
                hero_block->unk_160 = 0.075f;
            }
            if (vars->has_distortion != 0) {
                FastVecSub(&from_hero, moby->position, g_camera_l23 + 0x140);
                vec_scale_to_length(&from_hero, &from_hero, 1.0f);
                angle = FastArcSin(FastVecDot(&from_hero, g_camera_l23 + 0x370));
                if ((PI / 2) - angle < DEG(26)) {
                    vars->has_distortion = 1;
                } else {
                    vars->has_distortion = 0;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->has_distortion = 0;
        }
        part_spawn_blue_explosion_pal(moby);
    }
    return moby;
}
