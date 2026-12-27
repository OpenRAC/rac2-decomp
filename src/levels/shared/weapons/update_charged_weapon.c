#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/particles.h"
#include "moby_classes.h"
#include "globals/charge_weapon_effects.h"
/* Shared weapon update (same code as UpdateMuseumChargedWeapon): initializes its effect
 * records, draws the aiming reticle, advances the charge/recovery cycle and spawns
 * a projectile toward a target.
 * The catalogue name retains the old entry; retail begins at 0x003E8188.
 * The call taking plasma_coil_draw_beams has a per-level target: gfx_register_overlay_draw_callback.
 */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/moby_blocks.h"
typedef struct { float f[4]; } __attribute__((aligned(16))) ChargeWeaponVec;
typedef struct { float values[18]; char pad[8]; ChargeWeaponVec a, b; char tail[16]; } ChargeWeaponEffect;
extern ChargeWeaponEffect g_charge_weapon_effect_table[];
extern CameraSystem g_camera_l00;
extern unsigned char g_charged_beam_weapon_index NOT_SDA;
extern ChargeWeaponEffects g_charge_weapon_effects __attribute__((sda));
extern Moby *g_nearby_mobys_l00[];
extern int g_charge_weapon_state __attribute__((sda)), g_charge_weapon_initialized __attribute__((sda)), g_charge_cooldown_timer __attribute__((sda));
extern char *g_charge_weapon_moby __attribute__((sda));
extern float g_charge_rate_up __attribute__((sda)), g_charge_rate_down __attribute__((sda)), g_weapon_charge_hold_level __attribute__((sda)), g_charge_boost_rate __attribute__((sda)), g_charge_max __attribute__((sda));
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern int sheepinator_is_mode_four(void),weapon_spend_ammo(int,int);
extern int coll_process_hit(void *, float, int, void *, int);
extern void gfx_register_overlay_draw_callback(void *,void *),plasma_coil_draw_beams(void);
typedef struct { float timer; int handle, anim, unknown; float charge, angle; char pad[8]; ChargeWeaponVec origin; float gap, sine, gap2, cosine; } ChargeWeaponVars;
/* Updates the Plasma Coil weapon: it charges up, aims at a target and fires a projectile. */
void UpdateChargedWeapon(Moby *obj) {
    ChargeWeaponVec velocity, origin, target, delta, point;
    int unused;
    Moby *hit = 0;
    ChargeWeaponVars *weapon_vars = obj->pvars;
    WeaponRow *material = (WeaponRow *)&g_weapon_table_l00[g_charged_beam_weapon_index].is_weapon;
    float speed = material->shot_speed * PER_SEC(1);
    int i, enabled, count;
    switch (obj->state) {
    case 0: {
        int i;
        if (obj->next_seq != 0 || (obj->anim_flags&2)) anim_start_blended(obj,1,0,0);
        AttachManipulator(obj,0,&weapon_vars->origin);
        weapon_vars->timer=PER_SEC(22);
        weapon_vars->unknown=-1;
        weapon_vars->charge=0;
        weapon_vars->angle=0;
        obj->state=1;
        g_charge_weapon_effects.reticle=-1.0f;
        g_charge_weapon_state=0;
        g_charge_weapon_initialized=0;
        weapon_vars->handle=AcquireEntitySlot(obj,0,&unused);
        weapon_vars->anim=level_get_slot_body(obj->oclass,weapon_vars->handle);
        for (i=0;i<4;i++) {
            g_charge_weapon_effect_table[i].values[0]=0; g_charge_weapon_effect_table[i].values[1]=0; g_charge_weapon_effect_table[i].values[2]=0;
            g_charge_weapon_effect_table[i].values[3]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[4]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[5]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[6]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table[i].values[7]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table[i].values[8]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table[i].values[9]=0; g_charge_weapon_effect_table[i].values[10]=0; g_charge_weapon_effect_table[i].values[11]=0;
            g_charge_weapon_effect_table[i].values[12]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[13]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[14]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table[i].values[15]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table[i].values[16]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table[i].values[17]=math_random_float_range(0.25f,0.75f);
            vec_clear_128(&g_charge_weapon_effect_table[i].a);
            vec_clear_128(&g_charge_weapon_effect_table[i].b);
        }
        sheepinator_clear_records();
        break;
    }
    case 1:
        g_charge_weapon_effects.reticle=-1;
        if (g_hero.lock_target) g_hero.aim_target=g_hero.lock_target;
        if (!g_charge_weapon_initialized) g_charge_weapon_initialized=1;
        if (g_hero.state.current==HERO_STATE_LOOK) hero_set_move_state_l00(HERO_STATE_LOOK_WITH_WEAPON,1);
        enabled=1;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) enabled=0;
            {
                unsigned int color;
                if (weapon_vars->timer!=0 && get_ammo(-1)) color=0x600000FF;
                else color=0x600FFF0F;
                hud_add_moby_marker(obj, 1, color, 0, 38, 0, -1, 90, 4);
            }
        } else g_hero.weapon_cooldown=40;
        moby_transform_joint_to_world(obj,0,&origin);
        if (g_hero.aim_target) vec_compute_object_to_target(g_hero.aim_target,&origin,&velocity,speed);
        else hit=part_start_effect_in_front_of_hero(g_hero.facing,1,DEG(10),DEG(10),20,DEG(45),DEG(45));
        if (weapon_vars->timer==0 && hit && get_ammo(-1)) {
            TargetInfo *extra;
            /* The copy only writes target; no scalar local or source field aliases it. */
            qcopy_nc(&target,hit->position);
            extra=moby_get_target_info(hit);
            if (extra) {
                gravity_get_up_direction(hit->position,&delta,1);
                FastVecScale(&delta,&delta,extra->aim_height);
                FastVecAdd(&target,&delta,hit->position);
            }
            {
                float scale=math_fabs(0.9f-fast_vec_dist((char *)g_camera_l00.pos,&target)*0.006666667f*0.65f);
                hud_add_moby_marker(obj, scale, 0xFF0FFF0F, &target, 38, 0, -1, 90, 4);
            }
        }
        if (fast_dec_float_timer(weapon_vars) && !g_hero.item_use_locked) {
            if ((g_pad_state.held&g_hero.items[0].button_mask) && enabled && !sheepinator_is_mode_four() && g_hero.items[0].ready_frames>=23) {
                if (weapon_spend_ammo(-1,1)) {
                    g_charge_weapon_effects.active=1;
                    PlayMobySound(2,0,obj);
                    switch (g_charge_weapon_state) {
                    case 0:
                        g_charge_weapon_state=1; weapon_vars->charge=g_weapon_charge_hold_level; weapon_vars->timer=0.5f;
                        break;
                    case 2:
                        g_charge_weapon_state=1; weapon_vars->timer=0.5f;
                        break;
                    }
                } else if ((g_pad_state.pressed&g_hero.items[0].button_mask) || g_charge_weapon_effects.active==1) {
                    PlayMobySound(7,0,obj); g_charge_weapon_effects.active=0;
                }
            }
        }
        switch (g_charge_weapon_state) {
        case 0:
            if (weapon_vars->charge<g_weapon_charge_hold_level) {
                weapon_vars->charge+=g_charge_boost_rate;
                if (weapon_vars->charge>g_weapon_charge_hold_level) weapon_vars->charge=g_weapon_charge_hold_level;
            }
            break;
        case 1:
            weapon_vars->charge+=g_charge_rate_up;
            if (weapon_vars->charge>g_charge_max) {
                moby_transform_joint_to_world(obj,0,&target);
                if (g_hero.item_near_wall==1) vec_scale_to_length(&velocity,obj->rot_rows[1],-speed);
                else vec_scale_to_length(&velocity,g_hero.facing,speed);
                count=coll_process_hit(&target, 1.0f, 0, obj, 0);
                for(i=0;i<count;i++) {
                    Moby *candidate=g_nearby_mobys_l00[i];
                    TargetInfo *details=moby_get_target_info(candidate);
                    if (candidate==g_hero.moby || !(candidate->flags&MOBY_IS_TARGET) || candidate->oclass==MOBY_CLASS_DECAYING_ENEMY || candidate->oclass==0xECC /* moby class 3788 */) continue;
                    qcopy(&point,candidate->position);
                    if (details) {
                        moby_forward_position_call(candidate,&delta,1);
                        FastVecScale(&delta,&delta,details->aim_height);
                        FastVecAdd(&point,&delta,&point);
                    }
                    FastVecSub(&velocity,&point,&target);
                    vec_scale_to_length(&velocity,&velocity,speed);
                    break;
                }
                if (hit) {
                    TargetInfo *extra;
                    qcopy(&delta,hit->position);
                    extra=moby_get_target_info(hit);
                    if (extra) {
                        gravity_get_up_direction(hit->position,&point,1);
                        FastVecScale(&point,&point,extra->aim_height);
                        FastVecAdd(&delta,&point,hit->position);
                    }
                    FastVecSub(&velocity,&delta,&target);
                    vec_scale_to_length(&velocity,&velocity,speed);
                }
                g_charge_weapon_moby=SpawnParticlePoolMoby(obj,weapon_vars->handle,&target,&velocity);
                if (g_charge_weapon_moby) *(Moby **)(g_charge_weapon_moby+0xB8)=obj;
                g_charge_cooldown_timer=50; g_charge_weapon_state=2;
            }
            break;
        case 2:
            weapon_vars->charge-=g_charge_rate_down;
            if (weapon_vars->charge<=g_weapon_charge_hold_level) { weapon_vars->charge=g_weapon_charge_hold_level; g_charge_weapon_state=0; }
            break;
        }
        if (obj->in_view) gfx_register_overlay_draw_callback(plasma_coil_draw_beams,obj);
        weapon_vars->angle=fast_subtract_rotations(weapon_vars->angle,weapon_vars->charge*DEG(18));
        weapon_vars->sine=FastSin(weapon_vars->angle*0.5f);
        weapon_vars->cosine=FastCos(weapon_vars->angle*0.5f);
        break;
    }
}
