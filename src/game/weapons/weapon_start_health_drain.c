#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "globals/health_drain_entry.h"
#include "globals/health_drain_slots_data.h"
#include "globals/health_drain_attacker.h"

extern unsigned char g_weapon_mods_owned[] MACRO_ADDR;
extern HealthDrainEntry g_health_drain_table[2][119];
extern HealthDrainSlotsData g_health_drain_slots[30];
extern HealthDrainAttacker *g_health_drain_attacker __attribute__((sda));
/* Tells if a weapon number is one of the special ones. */
static __inline__ int IsSpecial1271(int id)
{
    int special=0;
    switch(id) {
    case 12:case 14:case 17:case 18:case 53:special=1;break;
    }
    return special;
}
/* Tells if a weapon can cause the first kind of drain effect. */
static __inline__ int IsEffect1271(int id)
{
    WeaponRow *weapon=(WeaponRow *)&g_weapon_table[g_item_slot_to_record[id]].is_weapon;
    if(weapon->is_weapon) {
        int type=weapon->level;
        if(type==2 || (type==1 && IsSpecial1271(id))) return 1;
    }
    return 0;
}
/* Tells if a weapon can cause the second kind of drain effect. */
static __inline__ int IsEffect3_1271(int id)
{
    WeaponRow *weapon=(WeaponRow *)&g_weapon_table[g_item_slot_to_record[id]].is_weapon;
    int active=0;
    if(weapon->is_weapon) active=weapon->level==3;
    return active;
}
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
} WeaponStartHealthDrainTint;

/* Starts a slow health drain on a target hit by a weapon. If the target runs out of health, it deals the final hit to it. */
int weapon_start_health_drain(Moby *target,int weapon_id,int owner)
{
    float backwards[4] __attribute__((aligned(16)));
    HitInfo damage __attribute__((aligned(16)));
    int red,green,blue;
    int mapped=g_weapon_table[weapon_id].prev_row;
    int mode,result=1,i;
    int mask=2;
    if(!mapped) mapped=weapon_id;
    if(!(g_weapon_mods_owned[mapped]&mask)) return 1;
    mode=IsEffect1271(mapped) || IsEffect3_1271(mapped);
    {
        if(target->pclass->type!=5) return 1;
        if(!(target->flags&MOBY_IS_TARGET)) return 1;
        if((signed char)target->state<0) return 1;
        if(!target->collision) return 1;
        {
            TargetInfo *health=moby_get_target_info(target);
            if(!health || health->health<=0.0f) return 1;
        }
        if(moby_find_entry_index_by_id(target)!=-1) return 1;
        {
            for(i=0;i<30;i++) {
                if(!g_health_drain_slots[i].object) {
                    HealthDrainSlotsData *slot=&g_health_drain_slots[i];
                    TargetInfo *health;
                    slot->timer=g_health_drain_table[mode][weapon_id].frames*60;
                    slot->unk_010=g_health_drain_table[mode][weapon_id].unk_004; slot->unk_014=g_health_drain_table[mode][weapon_id].unk_00C;
                    slot->object=target;slot->owner=owner;slot->state=0;
                    health=moby_get_target_info(target);
                    health->health-=g_health_drain_table[mode][weapon_id].cost;
                    {
                    int colored=0;
                    if(((Moby *)slot->object)->flags&0x20) {
                        WeaponStartHealthDrainTint *tint=*(char **)((u8 *)((Moby *)slot->object)->pvars + 0x10);
                        if(tint && *(short *)(tint)) {red=tint->unk_04;green=tint->unk_05;blue=tint->unk_06;colored=1;}
                    }
                    if(!colored) get_moby_color(slot->object,&red,&green,&blue);
                    }
                    slot->color=(blue<<16)+(green<<8)+red;
                    slot->alpha=0xff0000;slot->zero=0.0f;slot->active=1;
                    result=0;
                    if(health->health<=slot->zero && g_health_drain_attacker) {
                        FastVecScale(backwards,slot->object->rot_rows[0],-1.0f);
                        vec_scale_to_length(damage.push.f,damage.push.f,0.0016666668f);
                        g_health_drain_attacker->owner=slot->owner;
                        make_hit_descriptor(damage.push.f,g_health_drain_attacker,0x810000,backwards,0.001f);
                        vec_copy(damage.push.f, backwards);
                        damage.push.f[3]=HIT_PUSH_MARK;
                        damage.has_push=1;
                        damage.kind=5;
                        damage.strength=1;
                        damage.source_class=(unsigned short)((Moby *)slot->object)->oclass;
                        QueueMobyImpact(slot->object,&damage);
                        slot->object=0;
                    }
                    break;
                }
            }
        }
    }
    return result;
}
