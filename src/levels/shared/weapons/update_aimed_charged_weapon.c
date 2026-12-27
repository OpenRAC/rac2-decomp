/* Weapon update (shared by 14 levels): initializes its effect records, draws the aiming reticle,
 * advances the charge/recovery cycle and spawns a projectile toward a target.
 */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/particles.h"
typedef struct { float f[4]; } __attribute__((aligned(16))) WeaponVec;
extern WeaponRow g_weapon_table_l01[];
typedef struct { float values[18]; char pad[8]; WeaponVec a, b; char tail[16]; } WeaponEffect;
extern WeaponEffect g_charge_weapon_effect_table_l01[];
extern CameraSystem g_camera_l01;
extern unsigned char g_charged_beam_weapon_index NOT_SDA;
/* These measured fields share the block at g_weapon_effects. Its full 0x20-byte
 * extent keeps the reticle reset absolute while the small globals below use GP.
 */
typedef struct { int active; char gap[0x18]; float reticle; } WeaponEffects;
extern WeaponEffects g_weapon_effects __attribute__((sda));
extern char *g_nearby_mobys_l01[];
extern int g_weapon_charge_state __attribute__((sda)), g_weapon_charge_initialized __attribute__((sda)), g_weapon_charge_cooldown __attribute__((sda));
extern char *g_weapon_charge_particle_moby __attribute__((sda));
extern float g_weapon_charge_rate_up __attribute__((sda)), g_weapon_charge_rate_down __attribute__((sda)), g_weapon_charge_hold_level_l01 __attribute__((sda)), g_weapon_charge_rate_fast __attribute__((sda)), g_weapon_charge_max __attribute__((sda));
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern int sheepinator_is_mode_four(void),weapon_spend_ammo(int,int);
extern int coll_process_hit(void *, float, int, void *, int);
extern void gfx_queue_draw_callback(void *,void *),plasma_coil_draw_beams(void);
typedef struct { float timer; int handle, anim, unknown; float charge, angle; char pad[8]; WeaponVec origin; float gap, sine, gap2, cosine; } WeaponVars;
/* Updates the Plasma Coil weapon moby: aims, charges, and fires a shot at the target. */
void UpdateAimedChargedWeapon(Moby *obj) {
    WeaponVec velocity, origin, target, delta, point;
    int unused;
    Moby *hit = 0;
    WeaponVars *vars = obj->pvars;
    WeaponRow *material = (WeaponRow *)&g_weapon_table_l01[g_charged_beam_weapon_index].is_weapon;
    float speed = material->shot_speed * PER_SEC(1);
    int i, enabled, count;
    switch (obj->state) {
    case 0: {
        int i;
        if (obj->next_seq != 0 || (obj->anim_flags&2)) anim_start_blended(obj,1,0,0);
        AttachManipulator(obj,0,&vars->origin);
        vars->timer=PER_SEC(22);
        vars->unknown=-1;
        vars->charge=0;
        vars->angle=0;
        obj->state=1;
        g_weapon_effects.reticle=-1.0f;
        g_weapon_charge_state=0;
        g_weapon_charge_initialized=0;
        vars->handle=AcquireEntitySlot(obj,0,&unused);
        vars->anim=level_get_slot_body(obj->oclass,vars->handle);
        for (i=0;i<4;i++) {
            g_charge_weapon_effect_table_l01[i].values[0]=0; g_charge_weapon_effect_table_l01[i].values[1]=0; g_charge_weapon_effect_table_l01[i].values[2]=0;
            g_charge_weapon_effect_table_l01[i].values[3]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[4]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[5]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[6]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table_l01[i].values[7]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table_l01[i].values[8]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table_l01[i].values[9]=0; g_charge_weapon_effect_table_l01[i].values[10]=0; g_charge_weapon_effect_table_l01[i].values[11]=0;
            g_charge_weapon_effect_table_l01[i].values[12]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[13]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[14]=math_random_signed_float_range(0.05f,0.3f);
            g_charge_weapon_effect_table_l01[i].values[15]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table_l01[i].values[16]=math_random_float_range(0.25f,0.75f);
            g_charge_weapon_effect_table_l01[i].values[17]=math_random_float_range(0.25f,0.75f);
            vec_clear_128(&g_charge_weapon_effect_table_l01[i].a);
            vec_clear_128(&g_charge_weapon_effect_table_l01[i].b);
        }
        sheepinator_clear_records();
        break;
    }
    case 1:
        g_weapon_effects.reticle=-1;
        if (g_hero.lock_target) g_hero.aim_target=g_hero.lock_target;
        if (!g_weapon_charge_initialized) g_weapon_charge_initialized=1;
        if (g_hero.state.current==HERO_STATE_LOOK) SetHeroMoveState(29,1);
        enabled=1;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) {
            if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) enabled=0;
            {
                unsigned int color;
                if (vars->timer!=0 && get_ammo(-1)) color=0x600000FF;
                else color=0x600FFF0F;
                hud_add_moby_marker(obj, 1, color, 0, 38, 0, -1, 90, 4);
            }
        } else g_hero.weapon_cooldown=40;
        moby_transform_joint_to_world(obj,0,&origin);
        if (g_hero.aim_target) vec_compute_object_to_target(g_hero.aim_target,&origin,&velocity,speed);
        else hit=part_start_effect_in_front_of_hero(g_hero.facing,1,DEG(10),DEG(10),20,DEG(45),DEG(45));
        if (vars->timer==0 && hit && get_ammo(-1)) {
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
                float scale=math_fabs(0.9f-fast_vec_dist((char *)g_camera_l01.pos,&target)*0.006666667f*0.65f);
                hud_add_moby_marker(obj, scale, 0xFF0FFF0F, &target, 38, 0, -1, 90, 4);
            }
        }
        if (fast_dec_float_timer(vars) && !g_hero.item_use_locked) {
            if ((g_pad_state.held&g_hero.items[0].button_mask) && enabled && !sheepinator_is_mode_four() && g_hero.items[0].ready_frames>=23) {
                if (weapon_spend_ammo(-1,1)) {
                    g_weapon_effects.active=1;
                    PlayMobySound(2,0,obj);
                    switch (g_weapon_charge_state) {
                    case 0:
                        g_weapon_charge_state=1; vars->charge=g_weapon_charge_hold_level_l01; vars->timer=0.5f;
                        break;
                    case 2:
                        g_weapon_charge_state=1; vars->timer=0.5f;
                        break;
                    }
                } else if ((g_pad_state.pressed&g_hero.items[0].button_mask) || g_weapon_effects.active==1) {
                    PlayMobySound(7,0,obj); g_weapon_effects.active=0;
                }
            }
        }
        switch (g_weapon_charge_state) {
        case 0:
            if (vars->charge<g_weapon_charge_hold_level_l01) {
                vars->charge+=g_weapon_charge_rate_fast;
                if (vars->charge>g_weapon_charge_hold_level_l01) vars->charge=g_weapon_charge_hold_level_l01;
            }
            break;
        case 1:
            vars->charge+=g_weapon_charge_rate_up;
            if (vars->charge>g_weapon_charge_max) {
                moby_transform_joint_to_world(obj,0,&target);
                if (g_hero.item_near_wall==1) vec_scale_to_length(&velocity,obj->rot_rows[1],-speed);
                else vec_scale_to_length(&velocity,g_hero.facing,speed);
                count=coll_process_hit(&target, 1.0f, 0, obj, 0);
                for(i=0;i<count;i++) {
                    Moby *candidate=g_nearby_mobys_l01[i];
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
                g_weapon_charge_particle_moby=SpawnParticlePoolMoby(obj,vars->handle,&target,&velocity);
                if (g_weapon_charge_particle_moby) *(Moby **)(g_weapon_charge_particle_moby+0xB8)=obj;
                g_weapon_charge_cooldown=50; g_weapon_charge_state=2;
            }
            break;
        case 2:
            vars->charge-=g_weapon_charge_rate_down;
            if (vars->charge<=g_weapon_charge_hold_level_l01) { vars->charge=g_weapon_charge_hold_level_l01; g_weapon_charge_state=0; }
            break;
        }
        if (obj->in_view) gfx_queue_draw_callback(plasma_coil_draw_beams,obj);
        vars->angle=fast_subtract_rotations(vars->angle,vars->charge*DEG(18));
        vars->sine=FastSin(vars->angle*0.5f);
        vars->cosine=FastCos(vars->angle*0.5f);
        break;
    }
}
