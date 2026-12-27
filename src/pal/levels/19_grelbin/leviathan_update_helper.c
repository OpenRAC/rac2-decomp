#include "common.h"
#include "kill_counts.h"
#include "pvars/leviathan.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/collision.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern CheckpointState g_level_checkpoint_l19;

#include "pvars/homing_collectible.h"
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern CollisionHit g_collision_hit_l19;
extern u8 g_moby_kill_counts[];
extern void SetDeathBits_pal(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void gfx_update_color_fade_pal(void *,void *);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *);
extern int g_active_yeti_count MACRO_ADDR;
extern Moby *g_moby_list_head_l19 MACRO_ADDR;
extern int weapon_select_aim_target(void *,int,float,int,float,int);

/* Sets up the Leviathan's helper object on its first frame, takes hit damage, and watches for a Y.E.T.I. to grab. Returns 1 when the object should be removed. (PAL version) */
int leviathan_update_helper_pal(Moby *moby)
{
    LeviathanVars *vars=moby->pvars;
    Moby *other_moby;
    Moby *spawn;
    HomingCollectibleVars *data;
    int i;
    float top[4] __attribute__((aligned(16)));
    float bottom[4] __attribute__((aligned(16)));
    if (moby->state==0) {
        moby->collision=0;
        moby->flags=(moby->flags|1)&0xEFFF;
        vars->has_collision=0;
        if (vars->source_index!=-1) vars->child=g_moby_pool_start_l19+vars->source_index;
        else {
            vars->child=CreateMoby(0x1178);
            if (!vars->child) {
        success:
            return 1;
            }
            moby_init_child_from_parent(vars->child,moby);
            vars->child->draw_dist=moby->draw_dist;
            vars->child->update_dist=moby->update_dist;
            vars->child->flags|=0x100;
            qcopy(top,moby->position); qcopy(bottom,moby->position);
            top[2]+=1.f; bottom[2]-=10.f;
            CollLine(top,bottom,2,moby,0);
            mat_align_to_dir(vars->child->rot_rows,(unsigned char *)g_collision_hit_l19.normal.i,0);
        }
        {
        vars->target_z=vars->surface_z=moby->position[2];
        { u16 distance=90; moby->draw_dist=distance; moby->update_dist=distance; }
        vars->primary_radius=0.1f; vars->dive_progress=0; vars->dive_scale=1.f; vars->second_radius=0.1f;
        vars->reaction.radius=0.5f;vars->reaction.height=0.5f;vars->reaction.ignores_small=1;
        vars->pull_speed=0.1f; vars->reaction.state=12; vars->reaction.behavior=LEVIATHAN_IS_DEAD; vars->reaction.death_anim=5;
        vars->reaction.bounce=0.15f; vars->info.aim_height=16.f; vars->info.morph=1;
        if (!vars->info.max_health) {vars->info.health=1.f;vars->info.max_health=1;}
        }
        vars->move.radius=0;vars->move.arrive_distance=0.5f;vars->move.clearance=0.2f;vars->move.max_step_down=vars->move.max_step_up=0.75f;
        vars->move.max_slope=DEG(90);vars->move.walk_angle=DEG(30);
        moby_set_controller_speed_limits(moby,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        vars->move.flags|=2;
        moby_set_state(moby,1,LEVIATHAN_IS_CALM);
        if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,0);
    {
        u16 id=moby->uid;
        int value;
        if (g_level_checkpoint_l19.mobys.gone[(s16)id]) goto replace;
        value=KILL_COUNT_BYTE(id);
        if KILL_COUNT_IN(value, id) {
        replace:
        {
            Moby *replacement;
            replacement=CreateMoby(MOBY_CLASS_LEVIATHAN_REMAINS);
            if (!replacement) goto success;
            moby_init_child_from_parent(replacement,vars->child);
            replacement->draw_dist=moby->draw_dist;replacement->update_dist=moby->update_dist;
            { float (*src)[4]=vars->child->rot_rows;
            for(i=0;i<4;i++) qcopy(replacement->rot_rows[i],src[i]); }
            DeleteMoby(vars->child);
            vars->child=replacement;
            goto success;
        }
        }
    }
    }
    if(vars->info.morph==2) {
        u16 id;
        u8 *count;
        SetDeathBits_pal(moby,0,3);
        spawn=CreateMoby(MOBY_CLASS_HOMING_COLLECTIBLE);
        if(!spawn) goto success;
        id=moby->uid;
        if(id&1) { count=((s16)id>>1)+(g_current_map_index<<10)+g_moby_kill_counts; if(((*count>>4)&7)!=7) *count+=16;}
        else { count=((s16)id>>1)+(g_current_map_index<<10)+g_moby_kill_counts; if((*count&7)!=7) *count+=1;}
        spawn->alpha=80;spawn->flags|=0x800;spawn->update_dist=255;spawn->draw_dist=255;
        spawn->state=0;spawn->command=0;spawn->in_view=1;
        qcopy(spawn->position,vars->child->position);
        spawn->position[2]+=1.f;refresh_moby_spatial_bounds(spawn);moby_copy_hero_light(spawn);
        data=spawn->pvars;data->anim_speed=0.1f;
        anim_start_blended_pal(spawn,1,0,20);
        { float duration=data->anim_speed; spawn->state=2;spawn->anim_speed=duration+duration; }
        goto success;
    }
    gfx_update_color_fade_pal(moby,&vars->reaction.fade);
    {
    other_moby=moby_get_hit(moby,0x10000,0);
    if(!FastDecTimer(&vars->info.hit_timer)) other_moby=0;
    if(other_moby) {
        float damage=other_moby->scale;
        if(vars->reaction.own_class_damage!=0.f) {
            Moby *source=*(Moby **)&other_moby->state;
            if(source && moby->oclass==source->oclass) other_moby->scale=damage*vars->reaction.own_class_damage;
        }
        {
            float damage=moby_update_aim_target_strength_pal(moby,other_moby);
            moby->hit_slot=255;vars->reaction.fade.color[0]=200;
            vars->info.health-=damage;
        }
        gfx_start_color_fade_pal(moby,&vars->reaction.fade);
        if(vars->info.health<=0.f) {
            Moby *target;
            if(moby->next_seq!=5) anim_start_blended_pal(moby,5,0,17);
            moby_set_state(moby,12,LEVIATHAN_IS_DEAD);
            target=vars->aim.moby;
            if(target && target->oclass==MOBY_CLASS_YETI) {
                g_active_yeti_count=g_active_yeti_count-1;
                DeleteMoby(target);
                vars->aim.moby=g_hero.moby;
                vars->aim.found=1;qcopy(vars->aim.position,g_hero.motion.near_ground_point);
            }
        }
        moby->hit_slot=255;
    }
    }
    if(moby->state!=LEVIATHAN_EATS) {
    vars->sees_far=weapon_select_aim_target(moby,vars->unk_210,36.f,0,10.f,0);
    if(moby->behavior) {
        vars->sees_near=weapon_select_aim_target(moby,vars->unk_2F4,vars->unk_214*1.5f,0,0.f,0);
        if(vars->unk_2F4==-1) {
            if(vec_distance_xy(moby->position,g_hero.motion.pos)<32.f) vars->sees_near=1;
            else vars->sees_near=0;
        }
    }
    if(g_hero.state.current==HERO_STATE_RIDE) qcopy(vars->aim.position,g_hero.motion.pos);
    other_moby=g_moby_list_head_l19;
    while(other_moby) {
        if(other_moby->oclass==MOBY_CLASS_YETI && moby->state!=LEVIATHAN_SPITS && moby->state!=LEVIATHAN_COMES_OUT && moby->state!=LEVIATHAN_IS_UNDER_GROUND && vars->info.health>0.f) {
            if(moby->state==LEVIATHAN_DIVES && moby->state_time>=16) break;
            if(vec_distance_xy(moby->position,other_moby->position)<16.f && vec_distance_xy(moby->position,other_moby->position)>15.f && other_moby->behavior && ((LeviathanVars *)other_moby->pvars)->unk_254) {
                vars->aim.moby=other_moby;vars->aim.found=1;qcopy(vars->aim.position,other_moby->position);break;
            }
        }
        other_moby=(Moby *)other_moby->next;
    }
    }
    {
    Moby *target=vars->aim.moby;
    if(target && target->oclass==MOBY_CLASS_YETI && vec_distance_xy(moby->position,target->position)<16.f && vec_distance_xy(moby->position,vars->aim.moby->position)>15.f && moby->state!=LEVIATHAN_EATS && moby->behavior) {
        vars->target_z=vars->surface_z;
        if(moby->next_seq!=6) anim_start_blended_pal(moby,6,0,16);
        moby_set_state(moby,LEVIATHAN_EATS,-1);
        vars->aim.moby->state=23;vars->aim.moby->behavior=LEVIATHAN_WAS_HIT;
        anim_start_blended_pal(vars->aim.moby,6,0,12);
    }
    }
    return 0;
}
