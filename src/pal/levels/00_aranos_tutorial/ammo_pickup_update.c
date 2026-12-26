#include "names.h"
/* func_PAL_L00_0039C438, the PAL copy of func_0030ECC8: the same C, with PAL's callee names and
 * the 50 Hz values: per-frame rates and speeds scaled by 6/5 or (6/5)^2, timers by 5/6, 30.0f
 * becoming 25.0f and 1.2f becoming 1.24f. The modulus % 60 stays. */
#include "common.h"
#include "pvars/ammo_pickup.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef float VecE[4] __attribute__((aligned(16)));
extern VecE g_coll_hit_point, g_coll_hit_position;
typedef struct {
    u8 pad00[0x38]; s16 sound_multiple, sound_single;
    u8 pad3C[0x8E - 0x3C]; u16 max_ammo; u8 pad90[0x50];
} AmmoDef;
extern WeaponRow g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern s32 g_item_ammo_counts[];
extern s32 g_game_time[] __attribute__((sda));
extern s32 g_ammo_pickup_time[] __attribute__((sda));
extern s32 D_001B24A8_gp SDATA(D_001B24A8);
extern s32 fast_dec_word_timer(s32 *);
extern u32 weapon_add_ammo(s32, s32);
extern s32 snd_play_from_class_bank(s32, s32, void *, s32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_clear_128(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void value_forward_three_args_pal(s32, s32, s32);
extern void DeleteMoby(void *);
extern f32 FastVecLength(void *);
extern f32 math_fabs(f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 func_002A0558(void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 FastCos(f32);
extern s32 coll_test_point(void *, s32, s32, f32);
extern s32 CollLine(void *, void *, s32, s32, s32);
extern s32 FloatToInt(f32);
extern s32 subtract_integer_with_clamp(s32);

/* Updates an ammo pickup. It falls and bounces, fades in when it can be collected, flies to the player when picked up and adds the ammo (PAL). */
void ammo_pickup_update_pal(Moby *moby)
{
    VecE start, next;
    f32 alpha;
    AmmoPickupVars *vars = moby->pvars;
    fast_dec_word_timer((s32 *)&vars->timer);
    if (moby->state == 1 || moby->state == 4 || moby->state == 3) {
        if (FastVecLength(vars->velocity) != 0.0f) {
            qcopy(start, moby->position);
            start[2] += 0.5f;
            if (coll_test_point(start,2,0,0.4f)) {
                qcopy(moby->position,g_coll_hit_point);
                moby->position[2] -= 0.5f;
            }
        }
        vars->velocity[2] -= 0.00196f;
        FastVecAdd(next,moby->position,vars->velocity);
        vars->velocity[2] -= 0.00196f;
        qcopy(start,moby->position);
        start[2] += 0.1f;
        if (CollLine(start,next,2,0,0)) {
            vec_clear_128(vars->velocity);
            qcopy(moby->position,g_coll_hit_position);
        } else qcopy(moby->position,next);
    }
    switch (moby->state) {
    case 0:
        moby->state=1;
        break;
    case 1: {
        AmmoDef *entry, *defs;
        u8 *mapping;
        s32 *counts;
        s32 eligible, old, current, difference, item, sound_item, sound;
        s32 elapsed;
        alpha = (f32)moby->alpha;
        ApproachValue(&alpha,128.0f,5.0f);
        moby->alpha = FloatToInt(alpha);
        if (vars->timer>0) break;
        if (FastVecLength(vars->velocity) != 0.0f) break;
        eligible=1;
        if (math_fabs(moby->position[2]-((Hero *)&g_hero)->motion.pos[2]) > ((Hero *)&g_hero)->reach_height) eligible=0;
        else if (vec_distance_xy(moby->position,((Hero *)&g_hero)->motion.pos)>((Hero *)&g_hero)->reach_distance) eligible=0;
        item=vars->sound_item;
        mapping=g_item_slot_to_record;
        counts=g_item_ammo_counts;
        defs=(AmmoDef *)&g_weapon_table[0].is_weapon;
        entry=&defs[mapping[item]];
        old=counts[item];
        if (old >= entry->max_ammo) eligible=0;
        if (moby->position[2]<vars->ground_z-2.0f) eligible=1;
        if (!((Hero *)&g_hero)->health.hp) eligible=0;
        if (eligible) {
            weapon_add_ammo(item,vars->unk_00);
            sound_item=vars->sound_item;
            current=counts[sound_item];
            if (old<current) {
                difference=current-old;
                if (difference==1) sound=defs[mapping[sound_item]].sound_single;
                else sound=defs[mapping[sound_item]].sound_multiple;
                value_forward_three_args_pal(sound,difference,-1);
            }
            moby->state=2;
            moby->scale*=1.24f;
            vec_clear_128(vars->velocity);
            elapsed=g_game_time[0]-g_ammo_pickup_time[0];
            vars->fall_speed=0.16000001f;
            if (subtract_integer_with_clamp(elapsed)>=9) {
                snd_play_from_class_bank(0,0,moby,0xD5);
                /* Last pickup-sound frame. */
                D_001B24A8_gp=g_game_time[0];
            }
        } else {
            if (moby->alpha<255) moby->alpha++;
            if (func_002A0558(moby,((Hero *)&g_hero)->moby)<=-0.2f) {
                moby->state=3;
                vars->delay=50;
            }
        }
        break;
    }
    case 2: {
        f32 speed, ease;
        ApproachValue((f32 *)&vars->fall_speed,0.0f,0.0096f);
        moby->position[2]+=vars->fall_speed;
        speed=FastVecLength(vars->velocity);
        ApproachValue(&speed,1.2800001f,0.0096f);
        FastVecSub(vars->velocity,((Hero *)&g_hero)->motion.body_center,moby->position);
        if (moby->scale==0.0f || FastVecLength(vars->velocity)<speed) { DeleteMoby(moby); break; }
        vec_scale_to_length(vars->velocity,vars->velocity,speed);
        FastVecAdd(moby->position,moby->position,vars->velocity);
        ease=fast_vec_dist(moby->position,((Hero *)&g_hero)->motion.body_center)/(speed*25.0f+0.01f);
        if (ease>1.0f) ease=1.0f;
        else if (ease<0.3f) ease=0.3f;
        ApproachValue(&moby->scale,moby->pclass->scale*ease,moby->pclass->scale*0.1f);
        break;
    }
    case 3: {
        f32 ease;
        s32 item, phase, pulse;
        AmmoDef *entry, *defs;
        u8 *mapping;
        s32 *counts;
        phase = g_game_time[0]%60;
        alpha=(f32)moby->alpha;
        ease=FastCos((f32)phase*0.104719676f-3.1415901f);
        pulse=FloatToInt(ease*5.0f+5.0f)+10;
        ApproachValue(&alpha,(f32)pulse,5.0f);
        moby->alpha=FloatToInt(alpha);
        if (!(func_002A0558(moby,g_hero.moby)>=0.0f)) {
            item=vars->sound_item;
            mapping=g_item_slot_to_record;
            counts=g_item_ammo_counts;
            defs=(AmmoDef *)&g_weapon_table[0].is_weapon;
            entry=&defs[mapping[item]];
            if (counts[item]>=entry->max_ammo) break;
        }
        moby->state=1;
        break;
    }
    case 4: {
        u8 *entry;
        entry=moby->pclass;
        moby->scale+=(*(f32 *)((u8 *)entry + 0x24)-moby->scale)*0.036000002f;
        if ((*(f32 *)((u8 *)entry + 0x24)-moby->scale)/ *(f32 *)((u8 *)entry + 0x24)<0.01f) {
            moby->scale=*(f32 *)((u8 *)entry + 0x24);
            moby->state=1;
            moby->collision=*(s32 *)((u8 *)entry + 0x10);
        }
        break;
    }
    }
}
