#include "common.h"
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
extern u8 g_moby_nibble_table[];
extern void SetDeathBits_pal(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void gfx_update_color_fade_pal(void *,void *);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *);
extern int g_active_yeti_count MACRO_ADDR;
extern Moby *g_moby_list_head_l19 MACRO_ADDR;
extern int weapon_select_aim_target(void *,int,float,int,float,int);
typedef struct {
    u8 pad0[0x20];
    float health;
    s16 healthSet;
    u8 pad26[0x8];
    u8 phase;
    u8 pad2F[0x1];
    float range;
    u8 pad34[0x1C];
    int w50;
    float f54;
    float f58;
    float f5C;
    float f60;
    u8 pad64[0x1C];
    float f80;
    float f84;
    int flags;
    u8 pad8C[0xB4];
    u8 damageState[7];
    u8 damageTimer;
    u8 pad148[0x8];
    u8 b150;
    u8 pad151[0x5];
    u8 b156;
    u8 pad157[0x19];
    float f170;
    float f174;
    u8 pad178[0x4];
    float f17C;
    u8 pad180[0x8];
    int w188;
    u8 pad18C[0x2B];
    u8 b1B7;
    u8 pad1B8[0x30];
    float damageScale;
    u8 pad1EC[0x4];
    float targetPosition[4];
    Moby *target;
    int targetSet;
    u8 pad208[0x8];
    int w210;
    float f214;
    u8 pad218[0x10];
    float f228;
    int w22C;
    float f230;
    float f234;
    float f238;
    u8 pad23C[0x94];
    float height;
    u8 pad2D4[0x4];
    float previousHeight;
    int sourceIndex;
    u8 pad2E0[0x10];
    Moby *source;
    int w2F4;
    int w2F8;
    int w2FC;
    u8 pad300[0x4];
    int w304;
} GrelbinUpdateState;

/* Sets up the Leviathan's helper object on its first frame, takes hit damage, and watches for a Y.E.T.I. to grab. Returns 1 when the object should be removed. (PAL version) */
int leviathan_update_helper_pal(Moby *moby)
{
    GrelbinUpdateState *vars=moby->pvars;
    Moby *other_moby;
    Moby *spawn;
    HomingCollectibleVars *data;
    int i;
    float top[4] __attribute__((aligned(16)));
    float bottom[4] __attribute__((aligned(16)));
    if (moby->state==0) {
        moby->collision=0;
        moby->flags=(moby->flags|1)&0xEFFF;
        vars->w304=0;
        if (vars->sourceIndex!=-1) vars->source=g_moby_pool_start_l19+vars->sourceIndex;
        else {
            vars->source=CreateMoby(0x1178);
            if (!vars->source) {
        success:
            return 1;
            }
            moby_init_child_from_parent(vars->source,moby);
            vars->source->draw_dist=moby->draw_dist;
            vars->source->update_dist=moby->update_dist;
            vars->source->flags|=0x100;
            qcopy(top,moby->position); qcopy(bottom,moby->position);
            top[2]+=1.f; bottom[2]-=10.f;
            CollLine(top,bottom,2,moby,0);
            mat_align_to_dir(vars->source->rot_rows,(unsigned char *)g_collision_hit_l19.normal.i,0);
        }
        {
        vars->height=vars->previousHeight=moby->position[2];
        { u16 distance=90; moby->draw_dist=distance; moby->update_dist=distance; }
        vars->f228=0.1f; vars->w22C=0; vars->f230=1.f; vars->f234=0.1f;
        vars->f170=0.5f;vars->f174=0.5f;vars->b1B7=1;
        vars->f238=0.1f; vars->b150=12; vars->w188=3; vars->b156=5;
        vars->f17C=0.15f; vars->range=16.f; vars->phase=1;
        if (!vars->healthSet) {vars->health=1.f;vars->healthSet=1;}
        }
        vars->w50=0;vars->f84=0.5f;vars->f54=0.2f;vars->f5C=vars->f58=0.75f;
        vars->f60=DEG(90);vars->f80=DEG(30);
        moby_set_controller_speed_limits(moby,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        vars->flags|=2;
        moby_set_state(moby,1,0);
        if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,0);
    {
        u16 id=moby->uid;
        int value;
        if (g_level_checkpoint_l19.mobys.gone[(s16)id]) goto replace;
        value=g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)];
        if ((id&1) ? ((value>>4)&7) : (value&7)) {
        replace:
        {
            Moby *replacement;
            replacement=CreateMoby(0x1208);
            if (!replacement) goto success;
            moby_init_child_from_parent(replacement,vars->source);
            replacement->draw_dist=moby->draw_dist;replacement->update_dist=moby->update_dist;
            { float (*src)[4]=vars->source->rot_rows;
            for(i=0;i<4;i++) qcopy(replacement->rot_rows[i],src[i]); }
            DeleteMoby(vars->source);
            vars->source=replacement;
            goto success;
        }
        }
    }
    }
    if(vars->phase==2) {
        u16 id;
        u8 *count;
        SetDeathBits_pal(moby,0,3);
        spawn=CreateMoby(MOBY_CLASS_HOMING_COLLECTIBLE);
        if(!spawn) goto success;
        id=moby->uid;
        if(id&1) { count=((s16)id>>1)+(g_current_map_index<<10)+g_moby_nibble_table; if(((*count>>4)&7)!=7) *count+=16;}
        else { count=((s16)id>>1)+(g_current_map_index<<10)+g_moby_nibble_table; if((*count&7)!=7) *count+=1;}
        spawn->alpha=80;spawn->flags|=0x800;spawn->update_dist=255;spawn->draw_dist=255;
        spawn->state=0;spawn->command=0;spawn->in_view=1;
        qcopy(spawn->position,vars->source->position);
        spawn->position[2]+=1.f;refresh_moby_spatial_bounds(spawn);moby_copy_hero_light(spawn);
        data=spawn->pvars;data->anim_speed=0.1f;
        anim_start_blended_pal(spawn,1,0,20);
        { float duration=data->anim_speed; spawn->state=2;spawn->anim_speed=duration+duration; }
        goto success;
    }
    gfx_update_color_fade_pal(moby,&vars->damageState);
    {
    other_moby=moby_get_hit(moby,0x10000,0);
    if(!FastDecTimer((u8 *)vars+0x26)) other_moby=0;
    if(other_moby) {
        float damage=other_moby->scale;
        if(vars->damageScale!=0.f) {
            Moby *source=*(Moby **)&other_moby->state;
            if(source && moby->oclass==source->oclass) other_moby->scale=damage*vars->damageScale;
        }
        {
            float damage=moby_update_aim_target_strength_pal(moby,other_moby);
            moby->hit_slot=255;vars->damageTimer=200;
            vars->health-=damage;
        }
        gfx_start_color_fade_pal(moby,&vars->damageState);
        if(vars->health<=0.f) {
            Moby *target;
            if(moby->next_seq!=5) anim_start_blended_pal(moby,5,0,17);
            moby_set_state(moby,12,3);
            target=vars->target;
            if(target && target->oclass==MOBY_CLASS_YETI) {
                g_active_yeti_count=g_active_yeti_count-1;
                DeleteMoby(target);
                vars->target=g_hero.moby;
                vars->targetSet=1;qcopy(vars->targetPosition,g_hero.motion.near_ground_point);
            }
        }
        moby->hit_slot=255;
    }
    }
    if(moby->state!=11) {
    vars->w2FC=weapon_select_aim_target(moby,vars->w210,36.f,0,10.f,0);
    if(moby->behavior) {
        vars->w2F8=weapon_select_aim_target(moby,vars->w2F4,vars->f214*1.5f,0,0.f,0);
        if(vars->w2F4==-1) {
            if(vec_distance_xy(moby->position,g_hero.motion.pos)<32.f) vars->w2F8=1;
            else vars->w2F8=0;
        }
    }
    if(g_hero.state.current==HERO_STATE_RIDE) qcopy(vars->targetPosition,g_hero.motion.pos);
    other_moby=g_moby_list_head_l19;
    while(other_moby) {
        if(other_moby->oclass==MOBY_CLASS_YETI && moby->state!=4 && moby->state!=9 && moby->state!=8 && vars->health>0.f) {
            if(moby->state==7 && moby->state_time>=16) break;
            if(vec_distance_xy(moby->position,((Moby *)other_moby)->position)<16.f && vec_distance_xy(moby->position,((Moby *)other_moby)->position)>15.f && other_moby->behavior && *(int *)((other_moby->pvars) + 0x254)) {
                vars->target=other_moby;vars->targetSet=1;qcopy(vars->targetPosition,((Moby *)other_moby)->position);break;
            }
        }
        other_moby=(Moby *)other_moby->next;
    }
    }
    {
    Moby *target=vars->target;
    if(target && target->oclass==MOBY_CLASS_YETI && vec_distance_xy(moby->position,target->position)<16.f && vec_distance_xy(moby->position,vars->target->position)>15.f && moby->state!=11 && moby->behavior) {
        vars->height=vars->previousHeight;
        if(moby->next_seq!=6) anim_start_blended_pal(moby,6,0,16);
        moby_set_state(moby,11,-1);
        vars->target->state=23;vars->target->behavior=4;
        anim_start_blended_pal(vars->target,6,0,12);
    }
    }
    return 0;
}
