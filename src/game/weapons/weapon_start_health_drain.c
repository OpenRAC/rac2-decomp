#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* func_00334160: retail keeps the owned-flag mask 2 in a register from the first block and
   reuses it for the weapon type==2 test; the type tests are one || whose true arm jumps to a
   shared return, and D_001A7A80 is reached by an unsplit lui/addiu pair. */
typedef struct {
    float vector[4];
    char pad10[8];
    unsigned char type;
    unsigned char source;
    short oclass;
    char pad1C[4];
    int flag;
    char pad24[0xC];
} Hit;
typedef struct { int active; unsigned char type; char pad[0x47]; short map; char pad2[0x92]; } Weapon1271;
typedef struct { float cost,a; int frames; float b; } Effect1271;
typedef struct { int timer,color,alpha; float zero,a,b; char *object; int state,owner,active; char pad[8]; } Slot1271;
extern WeaponRow g_weapon_table[];
extern unsigned char g_movie_seen_flags[] MACRO_ADDR;
extern u8 g_item_slot_to_record[];
extern Effect1271 g_health_drain_table[2][119];
extern Slot1271 g_health_drain_slots[30];
typedef struct { char pad[0xb8]; int owner; } Attacker341;
extern Attacker341 *g_health_drain_attacker __attribute__((sda));
extern float *moby_get_private_value_0(void *);
extern int moby_find_entry_index_by_id(int);
extern void get_moby_color(void *,int *,int *,int *);
extern void FastVecScale(void *,void *,float),vec_scale_to_length(void *,void *,float);
extern void make_hit_descriptor(void *,void *,int,void *,float),QueueMobyImpact(void *,void *);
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
    Weapon1271 *weapon=(Weapon1271 *)&g_weapon_table[g_item_slot_to_record[id]].is_weapon;
    if(weapon->active) {
        int type=weapon->type;
        if(type==2 || (type==1 && IsSpecial1271(id))) return 1;
    }
    return 0;
}
/* Tells if a weapon can cause the second kind of drain effect. */
static __inline__ int IsEffect3_1271(int id)
{
    Weapon1271 *weapon=(Weapon1271 *)&g_weapon_table[g_item_slot_to_record[id]].is_weapon;
    int active=0;
    if(weapon->active) active=weapon->type==3;
    return active;
}
/* Starts a slow health drain on a target hit by a weapon. If the target runs out of health, it deals the final hit to it. */
int weapon_start_health_drain(Moby *target,int weapon_id,int owner)
{
    float backwards[4] __attribute__((aligned(16)));
    Hit damage __attribute__((aligned(16)));
    int red,green,blue;
    int mapped=g_weapon_table[weapon_id].prev_row;
    int mode,result=1,i;
    int mask=2;
    if(!mapped) mapped=weapon_id;
    if(!(g_movie_seen_flags[mapped]&mask)) return 1;
    mode=IsEffect1271(mapped) || IsEffect3_1271(mapped);
    {
        if(target->pclass->type!=5) return 1;
        if(!(target->flags&MOBY_IS_TARGET)) return 1;
        if((signed char)target->state<0) return 1;
        if(!target->collision) return 1;
        {
            float *health=moby_get_private_value_0(target);
            if(!health || *health<=0.0f) return 1;
        }
        if(moby_find_entry_index_by_id((int)target)!=-1) return 1;
        {
            for(i=0;i<30;i++) {
                if(!g_health_drain_slots[i].object) {
                    Slot1271 *slot=&g_health_drain_slots[i];
                    float *health;
                    slot->timer=g_health_drain_table[mode][weapon_id].frames*60;
                    slot->a=g_health_drain_table[mode][weapon_id].a; slot->b=g_health_drain_table[mode][weapon_id].b;
                    slot->object=target;slot->owner=owner;slot->state=0;
                    health=moby_get_private_value_0(target);
                    *health-=g_health_drain_table[mode][weapon_id].cost;
                    {
                    int colored=0;
                    if(*(unsigned short *)(slot->object+0x34)&0x20) {
                        char *tint=*(char **)((u8 *)*(char **)((u8 *)slot->object + 0x68) + 0x10);
                        if(tint && *(short *)((u8 *)tint + 0)) {red=*(unsigned char *)((u8 *)tint + 4);green=*(unsigned char *)((u8 *)tint + 5);blue=*(unsigned char *)((u8 *)tint + 6);colored=1;}
                    }
                    if(!colored) get_moby_color(slot->object,&red,&green,&blue);
                    }
                    slot->color=(blue<<16)+(green<<8)+red;
                    slot->alpha=0xff0000;slot->zero=0.0f;slot->active=1;
                    result=0;
                    if(*health<=slot->zero && g_health_drain_attacker) {
                        FastVecScale(backwards,slot->object+0xc0,-1.0f);
                        vec_scale_to_length(damage.vector,damage.vector,0.0016666668234393f);
                        g_health_drain_attacker->owner=slot->owner;
                        make_hit_descriptor(damage.vector,g_health_drain_attacker,0x810000,backwards,0.001f);
                        *(VecQuad *)damage.vector=*(VecQuad *)backwards;
                        damage.vector[3]=HIT_PUSH_MARK;
                        damage.flag=1;
                        damage.type=5;
                        damage.source=1;
                        damage.oclass=*(unsigned short *)(slot->object+0xaa);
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
