#include "common.h"
#include "enums/text_id_pal.h"
#include "enums/item_id.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/save.h"
#include "structs/vector.h"
#include "enums/hero_anim.h"
/* GoldBoltUpdate_pal, the PAL copy of GoldBoltUpdate: the same C, where rename gold_bolt_glow_init becomes gold_bolt_glow_init_pal; rename gfx_draw_glow_rings becomes gfx_draw_glow_rings_pal; rename part_spawn_sparkle_drift becomes part_spawn_sparkle_drift_pal; rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal; rename hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; rename anim_start_blended becomes anim_start_blended_pal; rename set_hero_animation becomes set_hero_animation_pal; rename bobbing_moby_update_2_l01 becomes bobbing_moby_update_2_l01_pal. */
#include "structs/hero.h"
#include "structs/moby.h"
#include "pvars/gold_bolt4688.h"

extern u8 g_has_box_breaker MACRO_ADDR;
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
extern s32 g_cutscene_active_flag_l01 MACRO_ADDR;
extern s32 g_camera_lock_flag_gp SDATA(D_L01_001B1FA8);
extern void gold_bolt_glow_init_pal(void *);
extern void gfx_draw_glow_rings_pal(void *);
extern void part_spawn_sparkle_drift_pal(void *);
extern void gold_bolt_cam_update(void *);
extern void bobbing_moby_update_2_l01_pal(void *);
extern void msg_box_show_short_text_id_pal(s32, s32);
extern void hero_reset_for_area_start(s32);
extern void hero_reset_position_and_direction_pal(void *, void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void set_hero_animation_pal(s32, s32, f32);

#define SPIN 0.0003490659f

/* Gold bolt update: idle spin, hero pickup check, pickup animation and camera, removal.
 * Adapted from RAC1's gold_bolt_update (GPL-3.0). */
void GoldBoltUpdate_pal(Moby *moby) {
    GoldBolt4688Vars *vars = moby->pvars;
    Vec4A at, look, at2, look2;
    s32 i;

    switch (moby->state) {
    case 0:
        if (g_has_box_breaker) {
            goto remove;
        }
        qcopy(&vars->home, (Vec4A *)moby->position);
        vars->home[3] = moby->rot[2];
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        moby->rot[3] = math_random_angle();
        vars->unk_68 = g_spin_rate_x * SPIN;
        vars->unk_64 = g_spin_rate_y * SPIN;
        vars->unk_60 = g_spin_rate_z * SPIN;
        if (moby->draw_dist < 0x40) {
            moby->draw_dist = 0x40;
        }
        moby->state = 1;
        gold_bolt_glow_init_pal(moby);
        break;
    case 1:
        moby->scale = ((MobyClass *)moby->pclass)->scale * g_bobbing_scale_factor;
        moby->rot[0] = FastAddRotations(moby->rot[0], g_spin_rate_x * SPIN);
        moby->rot[1] = FastAddRotations(moby->rot[1], g_spin_rate_y * SPIN);
        moby->rot[2] = FastAddRotations(moby->rot[2], g_spin_rate_z * SPIN);
        moby->rot[3] = FastAddRotations(moby->rot[3], g_spin_rate_w * SPIN);
        gfx_draw_glow_rings_pal(moby);
        if (!math_random_int_below(g_random_effect_chance)) {
            part_spawn_sparkle_drift_pal(moby);
        }
        if (!(vec_distance_xy((Vec4A *)moby->position, (Vec4A *)g_hero.motion.pos) < 3.0f)) {
            break;
        }
        if (!(math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 2.0f)) {
            break;
        }
        if (g_hero.health.hp == 0) {
            break;
        }
        if (g_hero.vehicle_mode != HERO_AS_HOLOGUISE && g_hero.vehicle_mode != HERO_AS_RATCHET) {
            break;
        }
        if (vars->unk_0C != 0) {
            g_platinum_bolt_timer = 150;
            msg_box_show_short_text_id_pal(TEXT_BOX_BREAKER, -1);
            give_item(ITEM_BOX_BREAKER);
            PlayMobySound(1, 0, moby);
        remove:
            DeleteMoby(moby);
            break;
        }
        at.x = FastCos(vars->home[3]) * 2.5f;
        at.y = FastSin(vars->home[3]) * 2.5f;
        at.z = 0.0f;
        FastVecAdd(&at, &at, &vars->home);
        vec_clear_128(&look);
        look.z = FastAddRotations(vars->home[3], DEG(180));
        FadeToBlack(8);
        if (g_hero.vehicle_mode == HERO_AS_HOLOGUISE) {
            hero_reset_for_area_start(0);
        }
        hero_reset_position_and_direction_pal(&at, &look, 0x6F, 0);
        PlayMobySound(0, 0, moby);
        at2.x = FastCos(vars->home[3]) * 1.25f;
        at2.y = FastSin(vars->home[3]) * 1.25f;
        at2.z = 0.0f;
        at2.x += FastCos(FastAddRotations(vars->home[3], DEG(90))) * 4.0f;
        at2.y += FastSin(FastAddRotations(vars->home[3], DEG(90))) * 4.0f;
        FastVecAdd(&at2, &at2, &vars->home);
        at2.z += 1.0f;
        vec_clear_128(&look2);
        look2.z = fast_subtract_rotations(vars->home[3], DEG(90));
        SetCamera5Pose(&at2, &look2, 1, 0, 0);
        cam_set_pose_position(&at2);
        cam_set_pose_rotation(&look2);
        qcopy((Vec4A *)moby->position, (Vec4A *)g_hero.motion.pos);
        qcopy((Vec4A *)moby->rot, (Vec4A *)g_hero.motion.rot);
        if (moby->next_seq != 1) {
            anim_start_blended_pal(moby, 1, 0, 0);
        }
        set_hero_animation_pal(0x7B, 0, 0.0f);
        if (g_cheat_mirrored_hero) {
            moby->flags |= MOBY_MIRRORED;
        }
        g_hero.hide_item = 1;
        g_cutscene_active_flag_l01 = 1;
        moby->state = 2;
        (((GoldBolt4688Vars *)vars)->unk_6C) = 50;
        break;
    case 2:
        g_weapon_wheel_slot_six_l01.busy = 1;
        gold_bolt_cam_update(moby);
        qcopy((Vec4A *)moby->position, (Vec4A *)g_hero.motion.pos);
        qcopy((Vec4A *)moby->rot, (Vec4A *)g_hero.motion.rot);
        if (moby->seq == 1) {
            bobbing_moby_update_2_l01_pal(moby);
            if (!math_random_int_below(10)) {
                part_spawn_sparkle_drift_pal(moby);
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                if (moby->next_seq != 0) {
                    anim_start_blended_pal(moby, 0, 0, 0);
                }
                moby->in_view = 0;
                moby->flags |= MOBY_HIDDEN;
                for (i = 0; i < 4; i++) {
                    part_spawn_sparkle_drift_pal(moby);
                }
            }
        }
        if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            set_hero_animation_pal(HERO_ANIM_IDLE, 0, 25.0f);
        }
        if (moby->seq != 0 || !fast_dec_word_timer(&(((GoldBolt4688Vars *)vars)->unk_6C))) {
            break;
        }
        g_platinum_bolt_timer = 150;
        msg_box_show_short_text_id_pal(TEXT_YOU_GOT_THE_BOX_BREAKER, -1);
        give_item(ITEM_BOX_BREAKER);
        g_camera_lock_flag_gp = 0;
        hero_reset_position_and_direction_pal((Vec4A *)&g_hero.motion, (Vec4A *)g_hero.motion.rot, 0, 0);
        cam_set_mode_state(0);
        MemcardSave(0, -1);
        DeleteMoby(moby);
        break;
    }
}
