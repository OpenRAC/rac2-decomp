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

extern CheckpointState g_level_l19_checkpoint;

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
    GrelbinUpdateState *state=moby->pvars;
    Moby *other;
    Moby *spawn;
    HomingCollectibleVars *data;
    int i;
    float top[4] __attribute__((aligned(16)));
    float bottom[4] __attribute__((aligned(16)));
    if (moby->state==0) {
        moby->collision=0;
        moby->flags=(moby->flags|1)&0xEFFF;
        state->w304=0;
        if (state->sourceIndex!=-1) state->source=g_moby_pool_start_l19+state->sourceIndex;
        else {
            state->source=CreateMoby(0x1178);
            if (!state->source) {
        success:
            return 1;
            }
            moby_init_child_from_parent(state->source,moby);
            state->source->draw_dist=moby->draw_dist;
            state->source->update_dist=moby->update_dist;
            state->source->flags|=0x100;
            qcopy(top,moby->position); qcopy(bottom,moby->position);
            top[2]+=1.f; bottom[2]-=10.f;
            CollLine(top,bottom,2,moby,0);
            mat_align_to_dir(state->source->rot_rows,(unsigned char *)g_collision_hit_l19.normal.i,0);
        }
        {
        state->height=state->previousHeight=moby->position[2];
        { u16 distance=90; moby->draw_dist=distance; moby->update_dist=distance; }
        state->f228=0.1f; state->w22C=0; state->f230=1.f; state->f234=0.1f;
        state->f170=0.5f;state->f174=0.5f;state->b1B7=1;
        state->f238=0.1f; state->b150=12; state->w188=3; state->b156=5;
        state->f17C=0.15f; state->range=16.f; state->phase=1;
        if (!state->healthSet) {state->health=1.f;state->healthSet=1;}
        }
        state->w50=0;state->f84=0.5f;state->f54=0.2f;state->f5C=state->f58=0.75f;
        state->f60=DEG(90);state->f80=DEG(30);
        moby_set_controller_speed_limits(moby,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        state->flags|=2;
        moby_set_state(moby,1,0);
        if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,0);
    {
        u16 id=moby->uid;
        int value;
        if (g_level_l19_checkpoint.mobys.gone[(s16)id]) goto replace;
        value=g_moby_nibble_table[((s16)id>>1)+(g_current_map_index<<10)];
        if ((id&1) ? ((value>>4)&7) : (value&7)) {
        replace:
        {
            Moby *replacement;
            replacement=CreateMoby(0x1208);
            if (!replacement) goto success;
            moby_init_child_from_parent(replacement,state->source);
            replacement->draw_dist=moby->draw_dist;replacement->update_dist=moby->update_dist;
            { float (*src)[4]=state->source->rot_rows;
            for(i=0;i<4;i++) qcopy(replacement->rot_rows[i],src[i]); }
            DeleteMoby(state->source);
            state->source=replacement;
            goto success;
        }
        }
    }
    }
    if(state->phase==2) {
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
        qcopy(spawn->position,state->source->position);
        spawn->position[2]+=1.f;refresh_moby_spatial_bounds(spawn);moby_copy_hero_light(spawn);
        data=spawn->pvars;data->anim_speed=0.1f;
        anim_start_blended_pal(spawn,1,0,20);
        { float duration=data->anim_speed; spawn->state=2;spawn->anim_speed=duration+duration; }
        goto success;
    }
    gfx_update_color_fade_pal(moby,&state->damageState);
    {
    other=moby_get_hit(moby,0x10000,0);
    if(!FastDecTimer((u8 *)state+0x26)) other=0;
    if(other) {
        float damage=other->scale;
        if(state->damageScale!=0.f) {
            Moby *source=*(Moby **)&other->state;
            if(source && moby->oclass==source->oclass) other->scale=damage*state->damageScale;
        }
        {
            float damage=moby_update_aim_target_strength_pal(moby,other);
            moby->hit_slot=255;state->damageTimer=200;
            state->health-=damage;
        }
        gfx_start_color_fade_pal(moby,&state->damageState);
        if(state->health<=0.f) {
            Moby *target;
            if(moby->next_seq!=5) anim_start_blended_pal(moby,5,0,17);
            moby_set_state(moby,12,3);
            target=state->target;
            if(target && target->oclass==MOBY_CLASS_YETI) {
                g_active_yeti_count=g_active_yeti_count-1;
                DeleteMoby(target);
                state->target=g_hero.moby;
                state->targetSet=1;qcopy(state->targetPosition,g_hero.motion.near_ground_point);
            }
        }
        moby->hit_slot=255;
    }
    }
    if(moby->state!=11) {
    state->w2FC=weapon_select_aim_target(moby,state->w210,36.f,0,10.f,0);
    if(moby->behavior) {
        state->w2F8=weapon_select_aim_target(moby,state->w2F4,state->f214*1.5f,0,0.f,0);
        if(state->w2F4==-1) {
            if(vec_distance_xy(moby->position,g_hero.motion.pos)<32.f) state->w2F8=1;
            else state->w2F8=0;
        }
    }
    if(g_hero.state.current==HERO_STATE_RIDE) qcopy(state->targetPosition,g_hero.motion.pos);
    other=g_moby_list_head_l19;
    while(other) {
        if(other->oclass==MOBY_CLASS_YETI && moby->state!=4 && moby->state!=9 && moby->state!=8 && state->health>0.f) {
            if(moby->state==7 && moby->state_time>=16) break;
            if(vec_distance_xy(moby->position,((Moby *)other)->position)<16.f && vec_distance_xy(moby->position,((Moby *)other)->position)>15.f && other->behavior && *(int *)((other->pvars) + 0x254)) {
                state->target=other;state->targetSet=1;qcopy(state->targetPosition,((Moby *)other)->position);break;
            }
        }
        other=(Moby *)other->next;
    }
    }
    {
    Moby *target=state->target;
    if(target && target->oclass==MOBY_CLASS_YETI && vec_distance_xy(moby->position,target->position)<16.f && vec_distance_xy(moby->position,state->target->position)>15.f && moby->state!=11 && moby->behavior) {
        state->height=state->previousHeight;
        if(moby->next_seq!=6) anim_start_blended_pal(moby,6,0,16);
        moby_set_state(moby,11,-1);
        state->target->state=23;state->target->behavior=4;
        anim_start_blended_pal(state->target,6,0,12);
    }
    }
    return 0;
}
