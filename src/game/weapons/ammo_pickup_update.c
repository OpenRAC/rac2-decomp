#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AmmoPickupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x2];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 sound_item;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
} AmmoPickupVars;

/* Ammo pickup physics and collection. The corresponding RAC1 body is
 * devestator_ammo_update in trespasser_and_throwing_gloves.c.
 * -G8 supplies the timestamp store; -g retains the division's label padding.
 */
typedef float VecE[4] __attribute__((aligned(16)));
extern VecE g_coll_hit_point, g_coll_hit_position;

typedef struct {
    u8 pad00[0x80]; VecE position; u8 pad90[0x50]; VecE pickup_target;
    u8 padF0[0x2290-0xF0]; void *moby;
    u8 pad2294[0x24A4-0x2294]; f32 reach_distance, reach_height;
    u8 pad24AC[0x20]; s32 health;
} AmmoHero;
typedef struct {
    u8 pad00[0x38]; s16 sound_multiple, sound_single;
    u8 pad3C[0x8E - 0x3C]; u16 max_ammo; u8 pad90[0x50];
} AmmoDef;
extern u8 g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern s32 g_item_ammo_counts[];
extern s32 g_game_time[] __attribute__((sda));
extern s32 g_ammo_pickup_time[] __attribute__((sda));
/* The sound timestamp is read absolutely and written through the SDA alias.
 * Both declarations bind to the same word in each program.
 */
extern s32 D_001B24A8_gp SDATA(D_001B24A8);
extern s32 fast_dec_word_timer(s32 *);
extern u32 stub_empty_7(s32, s32);
extern s32 snd_play_from_class_bank(s32, s32, void *, s32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_clear_128(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void value_forward_three_args(s32, s32, s32);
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


/* Updates an ammo pickup. It falls and bounces, fades in when it can be collected, flies to the player when picked up and adds the ammo. */
void ammo_pickup_update(Moby *object)
{
    VecE start, next;
    f32 alpha;
    AmmoPickupVars *vars = object->pvars;
    fast_dec_word_timer((s32 *)&vars->timer);
    if (object->state == 1 || object->state == 4 || object->state == 3) {
        if (FastVecLength((u8 *)vars+0x10) != 0.0f) {
            qcopy(start, object->position);
            start[2] += 0.5f;
            if (coll_test_point(start,2,0,0.4f)) {
                qcopy(object->position,g_coll_hit_point);
                *(f32 *)((u8 *)object + 0x18) -= 0.5f;
            }
        }
        vars->unk_10[2] -= 0.0013611112f;
        FastVecAdd(next,object->position,vars->unk_10);
        vars->unk_10[2] -= 0.0013611112f;
        qcopy(start,object->position);
        start[2] += 0.1f;
        if (CollLine(start,next,2,0,0)) {
            vec_clear_128(vars->unk_10);
            qcopy(object->position,g_coll_hit_position);
        } else qcopy(object->position,next);
    }
    switch (object->state) {
    case 0:
        object->state=1;
        break;
    case 1: {
        AmmoDef *entry, *defs;
        u8 *mapping;
        s32 *counts;
        s32 eligible, old, current, difference, item, sound_item, sound;
        s32 elapsed;
        alpha = (f32)object->alpha;
        ApproachValue(&alpha,128.0f,4.0f);
        object->alpha = FloatToInt(alpha);
        if (vars->timer>0) break;
        if (FastVecLength((u8 *)vars+0x10) != 0.0f) break;
        eligible=1;
        if (math_fabs(*(f32 *)((u8 *)object + 0x18)-((AmmoHero *)&g_hero)->position[2]) > ((AmmoHero *)&g_hero)->reach_height) eligible=0;
        else if (vec_distance_xy(object->position,((AmmoHero *)&g_hero)->position)>((AmmoHero *)&g_hero)->reach_distance) eligible=0;
        item=vars->sound_item;
        mapping=g_item_slot_to_record;
        counts=g_item_ammo_counts;
        defs=(AmmoDef *)g_weapon_table;
        entry=&defs[mapping[item]];
        old=counts[item];
        if (old >= entry->max_ammo) eligible=0;
        if (*(f32 *)((u8 *)object + 0x18)<vars->unk_28-2.0f) eligible=1;
        if (!((AmmoHero *)&g_hero)->health) eligible=0;
        if (eligible) {
            stub_empty_7(item,vars->unk_00);
            sound_item=vars->sound_item;
            current=counts[sound_item];
            if (old<current) {
                difference=current-old;
                if (difference==1) sound=defs[mapping[sound_item]].sound_single;
                else sound=defs[mapping[sound_item]].sound_multiple;
                value_forward_three_args(sound,difference,-1);
            }
            object->state=2;
            *(f32 *)((u8 *)object + 0x2C)*=1.2f;
            vec_clear_128(vars->unk_10);
            elapsed=g_game_time[0]-g_ammo_pickup_time[0];
            vars->unk_24=0.13333334f;
            if (subtract_integer_with_clamp(elapsed)>=11) {
                snd_play_from_class_bank(0,0,object,0xD5);
                /* Last pickup-sound frame. */
                D_001B24A8_gp=g_game_time[0];
            }
        } else {
            if (object->alpha<255) object->alpha++;
            if (func_002A0558(object,((AmmoHero *)&g_hero)->moby)<=-0.2f) {
                object->state=3;
                vars->unk_06=60;
            }
        }
        break;
    }
    case 2: {
        f32 speed, factor;
        ApproachValue(&vars->unk_24,0.0f,0.006666667f);
        *(f32 *)((u8 *)object + 0x18)+=vars->unk_24;
        speed=FastVecLength(vars->unk_10);
        ApproachValue(&speed,1.0666667f,0.006666667f);
        FastVecSub(vars->unk_10,((AmmoHero *)&g_hero)->pickup_target,object->position);
        if (*(f32 *)((u8 *)object + 0x2C)==0.0f || FastVecLength((u8 *)vars+0x10)<speed) { DeleteMoby(object); break; }
        vec_scale_to_length(vars->unk_10,vars->unk_10,speed);
        FastVecAdd(object->position,object->position,vars->unk_10);
        factor=fast_vec_dist(object->position,((AmmoHero *)&g_hero)->pickup_target)/(speed*30.0f+0.01f);
        if (factor>1.0f) factor=1.0f;
        else if (factor<0.3f) factor=0.3f;
        ApproachValue(&object->scale,*(f32 *)((u8 *)object->pclass + 0x24)*factor,*(f32 *)((u8 *)object->pclass + 0x24)*0.1f);
        break;
    }
    case 3: {
        f32 factor;
        s32 item, phase, pulse;
        AmmoDef *entry, *defs;
        u8 *mapping;
        s32 *counts;
        phase = g_game_time[0]%60;
        alpha=(f32)object->alpha;
        factor=FastCos((f32)phase*0.104719676f-3.1415901f);
        pulse=FloatToInt(factor*5.0f+5.0f)+10;
        ApproachValue(&alpha,(f32)pulse,4.0f);
        object->alpha=FloatToInt(alpha);
        if (func_002A0558(object,g_hero.moby)>=0.0f) goto reactivate;
        item=vars->sound_item;
        mapping=g_item_slot_to_record;
        counts=g_item_ammo_counts;
        defs=(AmmoDef *)g_weapon_table;
        entry=&defs[mapping[item]];
        if (counts[item]>=entry->max_ammo) break;
    reactivate:
        object->state=1;
        break;
    }
    case 4: {
        u8 *entry;
        entry=object->pclass;
        *(f32 *)((u8 *)object + 0x2C)+=(*(f32 *)((u8 *)entry + 0x24)-*(f32 *)((u8 *)object + 0x2C))*0.03f;
        if ((*(f32 *)((u8 *)entry + 0x24)-*(f32 *)((u8 *)object + 0x2C))/ *(f32 *)((u8 *)entry + 0x24)<0.01f) {
            *(f32 *)((u8 *)object + 0x2C)=*(f32 *)((u8 *)entry + 0x24);
            object->state=1;
            *(s32 *)((u8 *)object + 0x98)=*(s32 *)((u8 *)entry + 0x10);
        }
        break;
    }
    }
}
