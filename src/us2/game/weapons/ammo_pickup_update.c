#include "include_asm.h"

#include "common.h"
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
extern u32 stub_empty_7(s32, s32);
extern s32 snd_play_from_class_bank(s32, s32, void *, s32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_clear_128(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void value_forward_three_args_us2(s32, s32, s32);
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
extern u32 ref_US2_0030FAC0_00(s32, s32);

/* Updates an ammo pickup: it falls and settles, waits for the hero to be in reach, then flies to the hero and adds the ammo (v2.00 copy). */
void ammo_pickup_update_us2(Moby *object)
{
    VecE start, next;
    f32 alpha;
    u8 *state = object->pvars;
    fast_dec_word_timer((s32 *)(state+0x20));
    if (object->state == 1 || object->state == 4 || object->state == 3) {
        if (FastVecLength(state+0x10) != 0.0f) {
            qcopy(start, object->position);
            start[2] += 0.5f;
            if (coll_test_point(start,2,0,0.4f)) {
                qcopy(object->position,g_coll_hit_point);
                *(f32 *)((u8 *)object + 0x18) -= 0.5f;
            }
        }
        *(f32 *)((u8 *)state + 0x18) -= 0.0013611112f;
        FastVecAdd(next,object->position,state+0x10);
        *(f32 *)((u8 *)state + 0x18) -= 0.0013611112f;
        qcopy(start,object->position);
        start[2] += 0.1f;
        if (CollLine(start,next,2,0,0)) {
            vec_clear_128(state+0x10);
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
        if (*(s32 *)((u8 *)state + 0x20)>0) break;
        if (FastVecLength(state+0x10) != 0.0f) break;
        eligible=1;
        if (math_fabs(*(f32 *)((u8 *)object + 0x18)-((Hero *)&g_hero)->motion.pos[2]) > ((Hero *)&g_hero)->reach_height) eligible=0;
        else if (vec_distance_xy(object->position,((Hero *)&g_hero)->motion.pos)>((Hero *)&g_hero)->reach_distance) eligible=0;
        item=*(s32 *)((u8 *)state + 8);
        mapping=g_item_slot_to_record;
        counts=g_item_ammo_counts;
        defs=(AmmoDef *)&g_weapon_table[0].is_weapon;
        entry=&defs[mapping[item]];
        old=counts[item];
        if (old >= entry->max_ammo) eligible=0;
        if (*(f32 *)((u8 *)object + 0x18)<*(f32 *)((u8 *)state + 0x28)-2.0f) eligible=1;
        if (!((Hero *)&g_hero)->health.hp) eligible=0;
        if (eligible) {
            ref_US2_0030FAC0_00(item,*(s32 *)((u8 *)state + 0));
            sound_item=*(s32 *)((u8 *)state + 8);
            current=counts[sound_item];
            if (old<current) {
                difference=current-old;
                if (difference==1) sound=defs[mapping[sound_item]].sound_single;
                else sound=defs[mapping[sound_item]].sound_multiple;
                value_forward_three_args_us2(sound,difference,-1);
            }
            object->state=2;
            *(f32 *)((u8 *)object + 0x2C)*=1.2f;
            vec_clear_128(state+0x10);
            elapsed=g_game_time[0]-g_ammo_pickup_time[0];
            *(f32 *)((u8 *)state + 0x24)=0.13333334f;
            if (subtract_integer_with_clamp(elapsed)>=11) {
                snd_play_from_class_bank(0,0,object,0xD5);
                /* Last pickup-sound frame. */
                D_001B24A8_gp=g_game_time[0];
            }
        } else {
            if (object->alpha<255) object->alpha++;
            if (func_002A0558(object,((Hero *)&g_hero)->moby)<=-0.2f) {
                object->state=3;
                *(s16 *)(state+6)=60;
            }
        }
        break;
    }
    case 2: {
        f32 speed, scale;
        ApproachValue((f32 *)(state+0x24),0.0f,0.006666667f);
        *(f32 *)((u8 *)object + 0x18)+=*(f32 *)((u8 *)state + 0x24);
        speed=FastVecLength(state+0x10);
        ApproachValue(&speed,1.0666667f,0.006666667f);
        FastVecSub(state+0x10,((Hero *)&g_hero)->motion.body_center,object->position);
        if (*(f32 *)((u8 *)object + 0x2C)==0.0f || FastVecLength(state+0x10)<speed) { DeleteMoby(object); break; }
        vec_scale_to_length(state+0x10,state+0x10,speed);
        FastVecAdd(object->position,object->position,state+0x10);
        scale=fast_vec_dist(object->position,((Hero *)&g_hero)->motion.body_center)/(speed*30.0f+0.01f);
        if (scale>1.0f) scale=1.0f;
        else if (scale<0.3f) scale=0.3f;
        ApproachValue(&object->scale,*(f32 *)((u8 *)object->pclass + 0x24)*scale,*(f32 *)((u8 *)object->pclass + 0x24)*0.1f);
        break;
    }
    case 3: {
        f32 wave;
        s32 item, phase, pulse;
        AmmoDef *entry, *defs;
        u8 *mapping;
        s32 *counts;
        phase = g_game_time[0]%60;
        alpha=(f32)object->alpha;
        wave=FastCos((f32)phase*0.104719676f-3.1415901f);
        pulse=FloatToInt(wave*5.0f+5.0f)+10;
        ApproachValue(&alpha,(f32)pulse,4.0f);
        object->alpha=FloatToInt(alpha);
        if (func_002A0558(object,g_hero.moby)>=0.0f) goto reactivate;
        item=*(s32 *)((u8 *)state + 8);
        mapping=g_item_slot_to_record;
        counts=g_item_ammo_counts;
        defs=(AmmoDef *)&g_weapon_table[0].is_weapon;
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
