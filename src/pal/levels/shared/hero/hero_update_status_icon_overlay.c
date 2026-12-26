#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/hero.h"
#include "structs/moby_anim.h"
#include "game/math.h"

#include "structs/hero.h"
#include "structs/moby_blocks.h"
extern int hero_get_item_icon_id(int);
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
extern char *ref_L00_002AEB18_0(int,int);
extern void ref_L00_002AEB18_1(int,void *);
extern void ref_L00_002AEB18_2(int,void *,int,int,int,int);
extern void ref_L00_002AEB18_3(int,void *);
extern char g_hero_status_overlay_buffer[];

/* Shows or hides a small icon over the hero, picking the picture by what the hero is doing, and fades it (PAL). */
void hero_update_status_icon_overlay_pal(void)
{
    int enabled=0,id=0,mode;
    float opacity=1.0f;
    TargetInfo *data;
    MobyAnimSlot *overlay;
    if(g_hero.look_target) {
        data=moby_get_target_info(g_hero.look_target);
        enabled=1;
        id=0x72;
        if(data->unk_2B[1]) {
            id=hero_get_item_icon_id((unsigned char)data->unk_2B[1]);
            if(g_hero.state.control_mode==HERO_MODE_RUN) opacity=0.7f;
        }
    }
    if(g_hero.condition_anim_timer) {
        enabled=1;
        id=hero_get_item_icon_id(g_hero.condition_item);
    }
    if(g_hero.health.hp==1) {
        int anim=((unsigned char *)(int)g_hero.moby)[0x43];
        enabled=1;
        if((anim==0x51 || anim==0x7b || anim==0x57) && !g_hero.anim_changing) enabled=0;
        opacity=0.8f; id=0x74;
    }
    mode=hero_slot_item_id(0);
    if((mode==30 || mode==28 || mode==29) && g_hero.item_anim_active) {
        enabled=1; opacity=0.8f; id=0x6f;
    }
    if(enabled) {
        if(!g_hero.condition_anim_slot) {
            g_hero.condition_anim_slot=ref_L00_002AEB18_0((int)g_hero.moby,24);
            g_hero.condition_anim_slot->weight=0;
        }
    } else {
        if(!g_hero.condition_anim_slot) return;
        if(ApproachValue(&g_hero.condition_anim_slot->weight,0.0f,PAL_SPEED(0.05f))==0.0f)
            ref_L00_002AEB18_1((int)g_hero.moby,(char **)&g_hero.condition_anim_slot);
    }
    overlay=g_hero.condition_anim_slot;
    if(!overlay) return;
    if(!enabled) return;
    {
        ApproachValue(&overlay->weight,opacity,PAL_SPEED(0.05f));
        g_hero.condition_anim_slot->pose_buffers[0]=g_hero_status_overlay_buffer;
        g_hero.condition_anim_slot->pose_buffers[1]=g_hero_status_overlay_buffer+0x600;
        if(g_hero.condition_anim_slot->next_seq!=id)
            ref_L00_002AEB18_2((int)g_hero.moby,g_hero.condition_anim_slot,id,0,7,1);
        else ref_L00_002AEB18_3((int)g_hero.moby,g_hero.condition_anim_slot);
    }
}
