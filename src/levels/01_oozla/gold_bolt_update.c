#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/save.h"

typedef struct {
    f32 x, y, z, w;
} Vec4f __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[2];
    Vec4f home;
    u8 pad20[0x60 - 0x20];
    f32 unk60;
    f32 unk64;
    f32 unk68;
    s32 timer;
} GoldBoltVars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} GoldBoltClass;


extern u8 g_hero_override_flag MACRO_ADDR;
extern u8 g_cheat_mirrored_hero MACRO_ADDR;
extern f32 g_bobbing_scale_factor __attribute__((sda));
extern f32 g_spin_rate_x __attribute__((sda));
extern f32 g_spin_rate_y __attribute__((sda));
extern f32 g_spin_rate_z __attribute__((sda));
extern f32 g_spin_rate_w __attribute__((sda));
extern s32 g_random_effect_chance __attribute__((sda));
extern s32 g_platinum_bolt_timer MACRO_ADDR;
/* The same block src/levels/01_oozla/update_item_vendor_moby.c writes: a symbol-plus-offset store counts as
   two instructions, so it stays out of the jal delay slot. */
extern struct {
    s16 f0, f2, f4, pad6;
    s32 busy;
} D_L01_001B22A0 MACRO_ADDR;
extern s32 g_camera_lock_flag MACRO_ADDR;
extern s32 D_L01_001B1FA8_gp SDATA(D_L01_001B1FA8);
extern void gold_bolt_glow_init(void *);
extern void gfx_draw_glow_rings(void *);
extern void part_spawn_sparkle_drift(void *);
extern void gold_bolt_cam_update(void *);
extern void bobbing_l01_moby_update_2(void *);
extern void hero_reset_for_area_start(s32);

#define SPIN 0.0002908882452175021f

/* Gold bolt update: idle spin, hero pickup check, pickup animation and camera, removal.
 * Adapted from RAC1's gold_bolt_update (GPL-3.0). */
void GoldBoltUpdate(Moby *moby) {
    GoldBoltVars *vars = moby->pvars;
    Hero *hero;
    Vec4f at, look, at2, look2;
    s32 i;

    switch (moby->state) {
    case 0:
        if (g_hero_override_flag) {
            goto remove;
        }
        qcopy(&vars->home, (Vec4f *)moby->position);
        vars->home.w = moby->rot[2];
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        moby->rot[3] = math_random_angle();
        vars->unk68 = g_spin_rate_x * SPIN;
        vars->unk64 = g_spin_rate_y * SPIN;
        vars->unk60 = g_spin_rate_z * SPIN;
        if (moby->draw_dist < 0x40) {
            moby->draw_dist = 0x40;
        }
        moby->state = 1;
        gold_bolt_glow_init(moby);
        break;
    case 1:
        moby->scale = ((GoldBoltClass *)moby->pclass)->scale * g_bobbing_scale_factor;
        moby->rot[0] = FastAddRotations(moby->rot[0], g_spin_rate_x * SPIN);
        moby->rot[1] = FastAddRotations(moby->rot[1], g_spin_rate_y * SPIN);
        moby->rot[2] = FastAddRotations(moby->rot[2], g_spin_rate_z * SPIN);
        moby->rot[3] = FastAddRotations(moby->rot[3], g_spin_rate_w * SPIN);
        gfx_draw_glow_rings(moby);
        if (!math_random_int_below(g_random_effect_chance)) {
            part_spawn_sparkle_drift(moby);
        }
        if (!(vec_distance_xy((Vec4f *)moby->position, (Vec4f *)g_hero.motion.pos) < 3.0f)) {
            break;
        }
        if (!(math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 2.0f)) {
            break;
        }
        if (g_hero.health.hp == 0) {
            break;
        }
        if (g_hero.vehicle_mode != 3 && g_hero.vehicle_mode != HERO_AS_RATCHET) {
            break;
        }
        if (vars->unkC != 0) {
            g_platinum_bolt_timer = 180;
            msg_box_show_short_text_id(0xAAA, -1);
            help_unlock_entry(50);
            PlayMobySound(1, 0, moby);
        remove:
            DeleteMoby(moby);
            break;
        }
        at.x = FastCos(vars->home.w) * 2.5f;
        at.y = FastSin(vars->home.w) * 2.5f;
        at.z = 0.0f;
        FastVecAdd(&at, &at, &vars->home);
        vec_clear_128(&look);
        look.z = FastAddRotations(vars->home.w, 3.141593f);
        FadeToBlack(10);
        if (g_hero.vehicle_mode == 3) {
            hero_reset_for_area_start(0);
        }
        hero_reset_position_and_direction(&at, &look, 0x6F, 0);
        PlayMobySound(0, 0, moby);
        at2.x = FastCos(vars->home.w) * 1.25f;
        at2.y = FastSin(vars->home.w) * 1.25f;
        at2.z = 0.0f;
        at2.x += FastCos(FastAddRotations(vars->home.w, 1.5707965f)) * 4.0f;
        at2.y += FastSin(FastAddRotations(vars->home.w, 1.5707965f)) * 4.0f;
        FastVecAdd(&at2, &at2, &vars->home);
        at2.z += 1.0f;
        vec_clear_128(&look2);
        look2.z = fast_subtract_rotations(vars->home.w, 1.5707965f);
        SetCamera5Pose(&at2, &look2, 1, 0, 0);
        object_copy_vector_to_selected(&at2);
        cam_set_state_rotation(&look2);
        qcopy((Vec4f *)moby->position, (Vec4f *)g_hero.motion.pos);
        qcopy((Vec4f *)moby->rot, (Vec4f *)g_hero.motion.rot);
        if (moby->next_seq != 1) {
            anim_start_blended(moby, 1, 0, 0);
        }
        set_hero_animation(0x7B, 0, 0.0f);
        if (g_cheat_mirrored_hero) {
            moby->flags |= 0x8000;
        }
        g_hero.hide_item = 1;
        g_camera_lock_flag = 1;
        moby->state = 2;
        vars->timer = 60;
        break;
    case 2:
        g_cutscene_trigger_state.busy = 1;
        gold_bolt_cam_update(moby);
        qcopy((Vec4f *)moby->position, (Vec4f *)g_hero.motion.pos);
        qcopy((Vec4f *)moby->rot, (Vec4f *)g_hero.motion.rot);
        if (moby->seq == 1) {
            bobbing_l01_moby_update_2(moby);
            if (!math_random_int_below(10)) {
                part_spawn_sparkle_drift(moby);
            }
            if (moby->anim_flags & 2) {
                if (moby->next_seq != 0) {
                    anim_start_blended(moby, 0, 0, 0);
                }
                moby->in_view = 0;
                moby->flags |= 1;
                for (i = 0; i < 4; i++) {
                    part_spawn_sparkle_drift(moby);
                }
            }
        }
        hero = &g_hero;
        if (hero->anim_flags & 2) {
            set_hero_animation(0, 0, 30.0f);
        }
        if (moby->seq != 0 || !fast_dec_word_timer(&vars->timer)) {
            break;
        }
        g_platinum_bolt_timer = 180;
        msg_box_show_short_text_id(0x129A, -1);
        help_unlock_entry(50);
        D_L01_001B1FA8_gp = 0;
        hero_reset_position_and_direction((Vec4f *)&hero->motion, (Vec4f *)hero->motion.rot, 0, 0);
        cam_set_mode_state(0);
        MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
