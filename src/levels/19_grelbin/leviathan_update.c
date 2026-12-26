#include "include_asm.h"
#include "common.h"
#include "pvars/homing_collectible.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/leviathan.h"

extern char g_particle_effect_template[] MACRO_ADDR;
extern char g_hit_position_vec[], g_hero_l19_state_block[];
extern char g_leviathan_data[];
typedef struct { char pad[0x464]; u8 entries[1]; } ActorFlags;
extern ActorFlags g_trigger_active_table;
extern char *g_group_ptr_table[];
extern char *g_moby_l19_array __attribute__((sda));
extern void moby_fade_out_update(void *);
extern int g_leviathan_particle_param __attribute__((sda));
extern int g_active_yeti_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_nibble_table[];
extern int moby_is_in_selected_zone(void *);
extern int FloatToInt(float);
extern void cam_end_override(void *);
extern int leviathan_update_helper(void *);
extern int moby_count_group_not_in_state(int,int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern int FastDecTimer(void *);
extern int math_random_int_range(int,int);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern char *cam_alloc_override_slot(int);
extern float math_step_value_toward_target(void *,void *,float,float,float,float);
extern float vec_distance_xy(void *,void *);
extern void SetDeathBits(void *,int,int);
extern void DeleteMoby(void *);
extern int math_is_value_within_step(void *,float);
extern void func_002A0F48(void *);
extern void hero_copy_field_to_moby(void *);
extern float moby_get_anim_value(void *);
extern void vec_random_direction(void *,float,float);
extern float math_fabs(float);
extern void FastVecAdd(void *,void *,void *);
extern char *cam_moby_create(void *,int,int,int,void *,void *,void *,int,float,float);
extern void moby_init_child_from_parent(void *,void *);
extern int math_random_int_below(int);
extern int PlayMobySound(int,int,void *);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern void leviathan_draw_charge_flash(void *), part_emit_beam_muzzle_glow(void *), DrawGrelbinBeamEffect(void *);
extern void part_spawn_random_direction_effect(void *,float,float);
extern float math_random_signed_float_range(float,float), math_random_float_range(float,float);
extern char *part_spawn_fading_drift(void *,void *,int,int,int,int,int,float,float,float,int);
extern void make_hit_descriptor(void *,void *,int,void *,float);
extern void moby_transform_joint_point(void *,int,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecSub(void *,void *,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern void moby_tick_timers_age(void *);

/* Updates the Arctic Leviathan every frame. It turns toward its target, walks, fires and bursts in turn, and blows apart when it is destroyed. */
void leviathan_update(Moby *moby)
{
    float burst_vel[4] __attribute__((aligned(16)));
    float particle_vel[4] __attribute__((aligned(16)));
    char hit_matrix[0x30] __attribute__((aligned(16)));
    char body_matrix[0x40] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    char *old_child;
    LeviathanVars *vars;
    Moby *spawnedActor=0;
    int can_act,i=0,count=0;
    float size_scale=0.0f;
    u16 flags;

    if (g_hero.state.current == HERO_STATE_STAND_STILL) return;
    if (!moby_is_in_selected_zone(moby->position)) {
        moby->update_dist=FloatToInt((float)moby->draw_dist+15.0f);
        return;
    }
    vars=moby->pvars;
    if (moby->flags&0x80) {
        Moby *child=(void *)vars->child;
        if (child) child->flags|=0x80;
    } else {
        Moby *child=(void *)vars->child;
        if (child) child->flags&=0xFF7F;
    }
    if ((unsigned)(moby->behavior-2)>=2 || g_hero.state.current==HERO_STATE_RIDE || vars->info.health<=0.0f) {
        if (vars->unk_310) { cam_end_override(vars->unk_314); vars->unk_310=0; }
    }
    if (leviathan_update_helper(moby)) {
        if (vars->unk_310) {cam_end_override(vars->unk_314); vars->unk_310=0;}
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
    {
        char *idleTarget;
        can_act=1;
        if (moby->group!=MOBY_NO_GROUP && g_group_ptr_table[moby->group]) {
            if (moby_count_group_not_in_state(vars->unk_308,-1)) can_act=0;
        }
        if (vars->unk_30C!=-1) {
            idleTarget=g_moby_l19_array+(vars->unk_30C<<8);
            if (idleTarget && *(u8 *)((u8 *)idleTarget + 0x20)!=0xFE && *(u8 *)((u8 *)idleTarget + 0x20)!=0xFD) can_act=0;
        }
        if (can_act) {
            if (vars->unk_2FC==1) {
                moby_set_state(moby,4,2);
                if (moby->next_seq) anim_start_blended(moby,0,0,10);
            } else if (vars->unk_220 && FastDecTimer((char *)vars+0x21E)) {
                moby_set_state(moby,2,1);
                vars->unk_220=0;
                if (vars->unk_218<300) vars->unk_218=math_random_int_range(480,600);
            }
        }
        idleTarget=(void *)vars->aim.moby;
        moby_start_effect_from_entry(moby,fast_arc_tan(*(float *)((u8 *)idleTarget + 0x10)-moby->position[0],*(float *)((u8 *)idleTarget + 0x14)-moby->position[1]));
        break;
    }
    case 1:
        if ((vars->unk_2FC==1 || vars->unk_2F8==1) && moby->state!=11) {
            moby_set_state(moby,7,2);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,10);
        }
        break;
    case 2:
    {
        Moby *attackTarget;
        if (!vars->unk_310 && g_hero.state.current!=HERO_STATE_RIDE) {
            vars->unk_314=cam_alloc_override_slot(5);
            *(float *)((u8 *)((char *)vars->unk_314) + 0)=10.0f;
            *(float *)((u8 *)((char *)vars->unk_314) + 4)=0.1f;
            *(s32 *)((u8 *)((char *)vars->unk_314) + 0xC)=0;
            vars->unk_310=1;
        }
        attackTarget=(void *)vars->aim.moby;
        moby_start_effect_from_entry(moby,fast_arc_tan(attackTarget->position[0]-moby->position[0],attackTarget->position[1]-moby->position[1]));
        if (moby->state!=4) math_step_value_toward_target(&moby->position[2],(char *)vars+0x2D4,vars->unk_2D0,0.003888888983f,0.003888888983f,0.7000000477f);
        if (moby->state!=4 && moby->state!=11) {
            if (vec_distance_xy(moby->position,g_hero.motion.pos)<12.0f) vars->unk_2D0=vars->unk_2D8-10.0f;
            else if (vec_distance_xy(moby->position,g_hero.motion.pos)<26.0f) vars->unk_2D0=vars->unk_2D8-7.0f;
            else vars->unk_2D0=vars->unk_2D8-4.0f;
        }
        if (vars->unk_2FC!=1 && vars->unk_2F8!=1 && moby->state!=4 && moby->state!=7 && moby->state!=8 && moby->state!=9 && moby->state!=11) {
            moby_set_state(moby,2,1);
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
        }
        break;
    }
    case 4:
    {
        Moby *dyingTarget;
        dyingTarget=(void *)vars->aim.moby;
        moby_start_effect_from_entry(moby,fast_arc_tan(dyingTarget->position[0]-moby->position[0],dyingTarget->position[1]-moby->position[1]));
        if (moby->state!=4) math_step_value_toward_target(&moby->position[2],(char *)vars+0x2D4,vars->unk_2D0,0.3888888955f,0.3888888955f,0.7000000477f);
        /* fall through */
    }
    case 3:
        if (moby->anim_flags&MOBY_ANIM_ENDED) {SetDeathBits(moby,0,3);DeleteMoby(moby);return;}
    {
    HomingCollectibleVars *childState;
    if (vars->info.health<=0.0f && math_is_value_within_step(moby,45.0f) && !(g_trigger_active_table.entries[(s16)(flags=(u16)moby->uid)])) {
        int counts=g_moby_nibble_table[((s16)flags>>1)+(g_current_map_index<<10)];
        if (!((flags&1) ? (counts>>4)&7 : counts&7)) {
            spawnedActor=CreateMoby(0x1266 /* moby class 4710 */);
            if (spawnedActor) {
                u16 id=(u16)moby->uid;
                if (id&1) {
                    u8 *marks=g_moby_nibble_table+(((s16)id>>1)+(g_current_map_index<<10));
                    if (((*marks>>4)&7)!=7) *marks+=0x10;
                } else {
                    u8 *marks=g_moby_nibble_table+(((s16)id>>1)+(g_current_map_index<<10));
                    if ((*marks&7)!=7) *marks+=1;
                }
                spawnedActor->alpha=0x50;
                spawnedActor->flags|=0x800;
                spawnedActor->update_dist=0xFF; spawnedActor->draw_dist=0xFF; spawnedActor->in_view=1;
                spawnedActor->state=0; spawnedActor->unk_BC=0;
                qcopy(spawnedActor->position,((char *)(void *)vars->child)+0x10);
                spawnedActor->position[2]+=1.0f;
                func_002A0F48(spawnedActor);hero_copy_field_to_moby(spawnedActor);
                childState=spawnedActor->pvars; childState->unk_00=0.1f;
                anim_start_blended(spawnedActor,1,0,20);
                spawnedActor->anim_speed=childState->unk_00+childState->unk_00;spawnedActor->state=2;
            }
        }
    }
    }
        break;
    }
    switch (moby->state) {
    case 4:
    {
        Moby *newActor;
        if (moby_get_anim_value(moby)>=4.0f && !vars->unk_304 && !moby->seq) {
            char *shake=g_hero_l19_state_block;
            int j;
            *(float *)((u8 *)shake + 0x160)=0.25f;
            *(s32 *)((u8 *)shake + 0x168)=0x26;*(s32 *)((u8 *)shake + 0x16C)=0;
            moby->flags=(moby->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            moby->collision=*(s32 *)((u8 *)((char *)moby->pclass) + 0x10);vars->unk_304=1;
            for (j=0;j<5;j++) {
                char *effect;
                Moby *src;
                vec_random_direction(burst_vel,0.2833333611f,0.3500000238f);
                burst_vel[2]=math_fabs(burst_vel[2])*6.5f;
                if (burst_vel[2]>1.2500001192f) burst_vel[2]=1.2500001192f;
                FastVecAdd(burst_vel,burst_vel,g_particle_effect_template);
                src=(void *)vars->child;
                effect=cam_moby_create(src,1,src->oclass,j,src->position,src->rot,burst_vel,0xFF,180.0f,45.0f);
                *(char **)((u8 *)effect + 0x64)=(char *)moby_fade_out_update;
            }
            newActor=CreateMoby(0x1208 /* moby class 4616 */);
            if (newActor) {
                moby_init_child_from_parent(newActor,(void *)vars->child);
                newActor->draw_dist=(u16)moby->draw_dist;newActor->update_dist=moby->update_dist;
                old_child=(void *)vars->child;
                {
                    int row;
                    for (row=0;row<4;row++) qcopy_nc(((char *)newActor->rot_rows)+row*16,old_child+0xC0+row*16);
                }
                DeleteMoby((void *)vars->child);vars->child=newActor;
            }
        }
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            vars->unk_2D0=vars->unk_2D8-7.0f;
            moby_set_state(moby,7,-1);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,10);
        }
        break;
    }
    case 2:
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            count=moby->next_seq;
            if (count!=math_random_int_below(2)+3) anim_start_blended(moby,math_random_int_below(2)+3,0,2);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            if (moby->next_seq!=1) anim_start_blended(moby,1,0,4);
            moby_set_state(moby,2,-1);
        }
        break;
    case 5:
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,7,-1);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,6);
        }
        break;
    case 7:
        if (math_is_value_within_step(moby,13.0f)) PlayMobySound(4,0,moby);
        if (moby_get_anim_value(moby)>17.0f && moby->seq==2) {
            moby->anim_speed=0.5f;gfx_add_draw_callback_first(leviathan_draw_charge_flash,moby);
            if (moby->anim_flags&MOBY_ANIM_ENDED) {
                qcopy(vars->unk_2E0,vars->aim.position);
                moby_set_state(moby,8,-1);
                if (moby->next_seq!=4) anim_start_blended(moby,4,20,20);
            }
        }
        break;
    case 8:
        gfx_add_draw_callback_first(part_emit_beam_muzzle_glow,moby);
        if (vars->unk_22C>=1.0f) {PlayMobySound(3,0,moby);moby_set_state(moby,9,-1);}
        break;
    case 9:
    {
        char *particle;
        gfx_add_draw_callback_first(DrawGrelbinBeamEffect,moby);
        qcopy(burst_vel,g_hit_position_vec);
        for (i=9;i>=0;i--) {
            part_spawn_random_direction_effect(particle_vel,0.2333333492f,0.2666666806f);
            if (particle_vel[2]<0.0f) particle_vel[2]=-particle_vel[2];
            count=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            size_scale=math_random_float_range(0.6f,1.0f);
            part_spawn_fading_drift(vars->unk_2C0,particle_vel,20,0x804020,count,127,127,210000.0f*size_scale,2100.0f,0.00405555591f,g_leviathan_particle_param);
            count=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            size_scale=math_random_float_range(0.6f,1.0f);
            particle=part_spawn_fading_drift(vars->unk_2C0,particle_vel,20,0x804040,count,48,48,630000.0f*size_scale,4200.0f,0.00405555591f,0);
            if (particle) {
                char *g=g_leviathan_data;
                *(u8 *)((u8 *)particle + 2)=*(u8 *)((u8 *)*(char **)((u8 *)g + 0xD4) + 0);
            }
        }
        make_hit_descriptor(hit_matrix,moby,0x10001,g_particle_effect_template,(float)vars->info.damage);
        moby_transform_joint_point(moby,0,body_matrix);
        qcopy(particle_vel,body_matrix+0x30);
        vec_scale_to_length(offset,body_matrix,0.25f);
        FastVecAdd(particle_vel,particle_vel,offset);
        FastVecSub(delta,vars->unk_2E0,particle_vel);
        vec_scale_to_length(delta,delta,vars->unk_238*60.0f);
        FastVecAdd(delta,delta,particle_vel);
        CollLine(particle_vel,delta,0,moby,hit_matrix);
        if (moby->state_time>40) {
            vars->unk_234-=0.05f;
            if (vars->unk_234<=0.0f) {
                vars->unk_22C=0.0f;vars->unk_230=1.0f;vars->primary_radius=0.1f;vars->unk_234=0.1f;vars->unk_238=0.1f;
                moby_set_state(moby,10,-1);
                if (moby->next_seq!=3) anim_start_blended(moby,3,0,10);
            }
        } else {
            vars->unk_234+=0.1f;if (vars->unk_234>1.0f) vars->unk_234=1.0f;
            vars->unk_238+=0.2f;if (vars->unk_238>1.0f) vars->unk_238=1.0f;
        }
        break;
    }
    case 10:
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,7,-1);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,10);
        }
        break;
    case 11:
    {
        Moby *finalTarget;
        finalTarget=(void *)vars->aim.moby;
        if (finalTarget && finalTarget->oclass==MOBY_CLASS_YETI) moby_start_effect_from_entry((void *)vars->aim.moby,fast_arc_tan(moby->position[0]-finalTarget->position[0],moby->position[1]-finalTarget->position[1]));
        if (moby->anim_flags&MOBY_ANIM_ENDED) {
            vars->unk_2D0=vars->unk_2D8-4.0f;
            if (vars->unk_2FC!=1 && vars->unk_2F8!=1) {
                moby_set_state(moby,7,2);
                if (moby->next_seq!=2) anim_start_blended(moby,2,0,10);
            } else {
                moby_set_state(moby,2,1);
                if (moby->next_seq!=1) anim_start_blended(moby,1,0,10);
            }
        }
        if (math_is_value_within_step(moby,11.0f) && moby->seq==6) {
            Hero *ctx;
            char *next;
            char *dead=(void *)vars->aim.moby;
            --g_active_yeti_count;
            DeleteMoby(dead);
            ctx=&g_hero;
            next=ctx->moby;
            vars->aim.found=1;
            vars->aim.moby=next;
            qcopy(vars->aim.position,(ctx->motion.near_ground_point));
        }
        break;
    }
    }
    moby_tick_timers_age(moby);
}
