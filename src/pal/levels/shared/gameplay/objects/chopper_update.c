/* func_PAL_L00_003B96A0, the PAL copy of func_L00_003B5BF8: the same C, where rename func_L00_003B6158 becomes func_PAL_L00_003B9C00; rename func_L00_002AF568 becomes func_PAL_L00_002AF458; rename func_L00_0041C2D0 becomes func_PAL_L00_00421578. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct { int first,second,third; } AllocationOffsets;
typedef struct { void *data; int first,second; float cooldown; int timer; void *target,*previous; short acquire,release; } WeaponContext;
extern unsigned int g_pad_pressed_flags;
extern unsigned char g_chopper_weapon_index;
typedef struct { char pad[0x54]; float rate; char rest[0x88]; } WeaponEntry;
extern WeaponRow g_weapon_l00_table[];
extern void weapon_update_target_lock_pal(void *), weapon_release_shot_slots(void);
extern int get_ammo(int);
extern void hud_add_moby_marker(void *,float,unsigned int,void *,int,float,int,float,int);
extern int AcquireEntitySlot(void *,void (*)(void),int *);
extern char*level_get_slot_body(int,void *);
extern char *mem_round_up_to_16(void *);
extern AllocationOffsets *level_get_slot_header(int,void *);
extern void FastMemZero16(void *,int);
extern int fast_dec_word_timer(int *),fast_dec_float_timer(float *);
extern int math_is_below_plane_within_depth(float);
extern void start_equipped_item_animation_pal(void),initialize_moby_animation_blend(void *,void *,int,int,int,int);
extern int weapon_spend_ammo(int,int);
extern int PlayMobySound(int,int,void *);
extern char *guided_rocket_create_pal(void *,void *,int,void *,int,int);
/* Runs the Chopper and Multi-Star weapon: sets up its shot slots, then fires when the button is
 * pressed and the weapon is ready. (PAL) */
void chopper_update_pal(Moby *object)
{
    int existing;
    WeaponContext *state=object->pvars;
    char *ctx=(char *)state;
    char *cursor,*base,*other,*result;
    int offset;
    void **table;
    int triggered,secondary,finished,allowed;
    weapon_update_target_lock_pal(object);
    if(g_hero.item_mode || g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON || g_hero.state.current==HERO_STATE_LOOK) {
        unsigned int color;
        if(*(float *)((u8 *)ctx + 0xC)>0.0f && get_ammo(-1)) color=0x600000FF;
        else color=0x600FFF0F;
        hud_add_moby_marker(object,1.0f,color,0,38,0.0f,-1,90.0f,4);
    }
    switch(object->state) {
    case 0: {
        other=AcquireEntitySlot(object,weapon_release_shot_slots,&existing);
        state->data=other;
        if(!existing) {
            cursor=level_get_slot_body(object->oclass,other);
            base=cursor;
            cursor=mem_round_up_to_16(cursor+0x64);
            { int i; for(i=0;i<25;i++) {((void **)base)[i]=cursor;cursor+=0x280;} }
            cursor=mem_round_up_to_16(cursor);
            *(int *)((u8 *)ctx + 4)=cursor-base;
            FastMemZero16(cursor,0x20D0);
            cursor=mem_round_up_to_16(cursor+0x20D0);
            *(int *)((u8 *)ctx + 8)=cursor-base;
            { int j; for(j=24;j>=0;j--) ((int *)cursor)[j]=0; }
            cursor=mem_round_up_to_16(cursor+0x64);
            offset=cursor-base;
            table=(void **)cursor;
            cursor=mem_round_up_to_16(cursor+0x64);
            { int k; for(k=0;k<25;k++) {table[k]=cursor;cursor+=0x280;} }
            { AllocationOffsets *offsets=level_get_slot_header(object->oclass,*(void **)ctx);
            offsets->first=*(int *)((u8 *)ctx + 4);offsets->second=*(int *)((u8 *)ctx + 8);offsets->third=offset; }
        }
        object->state=1;*(short *)((u8 *)ctx + 0x1C)=3;
        state->cooldown=0;state->target=0;state->previous=0;state->release=0;
        return;
    }
    case 1: case 2:
        triggered=0;secondary=0;finished=0;allowed=1;
        if(g_hero.item_mode || g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) {
            if(!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) allowed=0;
        } else g_hero.weapon_cooldown=33;
        if(object->state==1) {
            if(fast_dec_float_timer((float *)(ctx+0xC)) && allowed &&
               (g_pad_pressed_flags & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames>=19 &&
               (g_hero.item_mode || g_hero.state.current==HERO_STATE_LOOK || g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) && get_ammo(22)) {
                { WeaponEntry *w=(WeaponEntry *)&g_weapon_l00_table[g_chopper_weapon_index].is_weapon;
                *(float *)((u8 *)ctx + 0xC)=1.0f/w->rate; }
                triggered=1;
            }
            secondary=0;
            if(g_hero.state.current==HERO_STATE_AIMED_ATTACK && !g_hero.anim_changing && math_is_below_plane_within_depth(33.0f)) secondary=get_ammo(22)!=0;
            if(g_hero.state.control_mode==HERO_MODE_JUMP && allowed && !g_hero.frames_since_landing &&
               *(float *)((u8 *)ctx + 0xC)==0.0f && (g_pad_pressed_flags&0x20) && g_hero.items[0].ready_frames>=19 && get_ammo(22)) {
                start_equipped_item_animation_pal();
                other=g_hero.held_item_anim_blend[0];
                if(other) {
                    *(float *)((u8 *)other + 8)=0.0f;
                    initialize_moby_animation_blend(g_hero.moby,other,g_hero.item_hold_anim,1,1,1);
                }
                object->state=2;
                { WeaponEntry *w=(WeaponEntry *)&g_weapon_l00_table[g_chopper_weapon_index].is_weapon;
                *(float *)((u8 *)ctx + 0xC)=1.0f/w->rate; }
                *(int *)((u8 *)ctx + 0x10)=7;
            }
        } else if(fast_dec_word_timer((int *)(ctx+0x10))) {finished=1;object->state=1;}
        if(triggered || secondary || finished) {
            weapon_spend_ammo(-1,1);PlayMobySound(2,0,object);
            result=guided_rocket_create_pal(object,object->position,triggered,*(void **)ctx,*(int *)((u8 *)ctx + 0x14),1);
            if(result) *(void **)(result+0xB8)=object;
        }
        return;
    }
}
