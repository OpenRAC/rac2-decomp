#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/render.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"
#include "game/gameplay.h"

extern CheckpointState g_level_checkpoint_l19;

/* leviathan_update_pal, the PAL copy of leviathan_update: the same C at 50 Hz, with the timers, rates and
   velocities scaled and the table index spelled as a shift pair. */
#include "pvars/homing_collectible.h"
#include "pvars/leviathan.h"

extern Vec4 g_zero_vector_l19 MACRO_ADDR;
extern CollisionHit g_collision_hit_l19;
extern CameraSystem g_camera_l19;
extern char g_particle_texture_table_l19[];
extern char *g_moby_group_lists_l19[];
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern int g_leviathan_particle_param __attribute__((sda));
extern int g_active_yeti_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_kill_counts[];
extern int leviathan_update_helper_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern char *cam_alloc_override_slot_pal(int);
extern void SetDeathBits_pal(void *,int,int);
extern int moby_anim_passes_pal(void *,float);
extern Moby *cam_moby_create_pal(void *,int,int,int,void *,void *,void *,int,float,float);
extern void leviathan_draw_charge_flash(void *), part_emit_beam_muzzle_glow(void *), DrawGrelbinBeamEffect(void *);
extern void moby_tick_timers_age(void *);

/* Updates the Leviathan boss: eyes the hero, charges and fires its beam, takes hits and spawns the yeti it drops (PAL: 50 Hz timings). */
void leviathan_update_pal(Moby *obj)
{
    float burst_vel[4] __attribute__((aligned(16)));
    float particle_vel[4] __attribute__((aligned(16)));
    char hit_matrix[0x30] __attribute__((aligned(16)));
    char body_matrix[0x40] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    Moby *old_child;
    LeviathanVars *vars;
    Moby *spawnedActor;
    int can_act,i,count;
    float size_scale;
    u16 flags;

    if (g_hero.state.current == HERO_STATE_STAND_STILL) return;
    if (!moby_is_in_selected_zone(obj->position)) {
        obj->update_dist=FloatToInt((float)obj->draw_dist+15.0f);
        return;
    }
    vars=obj->pvars;
    if (obj->flags&MOBY_HIDDEN_BY_SCENE) {
        Moby *child=(void *)vars->child;
        if (child) child->flags|=MOBY_HIDDEN_BY_SCENE;
    } else {
        Moby *child=(void *)vars->child;
        if (child) child->flags&=~MOBY_HIDDEN_BY_SCENE;
    }
    if ((unsigned)(obj->behavior-2)>=2 || g_hero.state.current==HERO_STATE_RIDE || vars->info.health<=0.0f) {
        if (vars->has_camera) { cam_end_override(vars->camera); vars->has_camera=0; }
    }
    if (leviathan_update_helper_pal(obj)) {
        if (vars->has_camera) {cam_end_override(vars->camera); vars->has_camera=0;}
        DeleteMoby(obj);
        return;
    }
    switch (obj->behavior) {
    case LEVIATHAN_IS_CALM:
    {
        Moby *idleTarget;
        can_act=1;
        if (obj->group!=MOBY_NO_GROUP && g_moby_group_lists_l19[obj->group]) {
            if (moby_count_group_not_in_state(vars->watched_group,-1)) can_act=0;
        }
        if (vars->linked_moby!=-1) {
            idleTarget=&g_moby_pool_start_l19[vars->linked_moby];
            if (idleTarget && idleTarget->state!=MOBY_FREE && idleTarget->state!=MOBY_DELETED) can_act=0;
        }
        if (can_act) {
            if (vars->sees_far==1) {
                moby_set_state(obj,LEVIATHAN_SPITS,LEVIATHAN_FIGHTS);
                if (obj->next_seq) anim_start_blended_pal(obj,0,0,8);
            } else if (vars->was_hit && FastDecTimer(&vars->hit_timer)) {
                moby_set_state(obj,LEVIATHAN_STANDS,LEVIATHAN_IS_ALERT);
                vars->was_hit=0;
                if (vars->idle_delay<250) vars->idle_delay=PAL_FRAMES(math_random_int_range(480,600));
            }
        }
        idleTarget=(void *)vars->aim.moby;
        moby_turn_to_yaw(obj,fast_arc_tan(idleTarget->position[0]-obj->position[0],idleTarget->position[1]-obj->position[1]));
        break;
    }
    case LEVIATHAN_IS_ALERT:
        if ((vars->sees_far==1 || vars->sees_near==1) && obj->state!=LEVIATHAN_EATS) {
            moby_set_state(obj,LEVIATHAN_DIVES,LEVIATHAN_FIGHTS);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    case LEVIATHAN_FIGHTS:
    {
        Moby *attackTarget;
        if (!vars->has_camera && g_hero.state.current!=HERO_STATE_RIDE) {
            vars->camera=cam_alloc_override_slot_pal(5);
            vars->camera->dist = 10.0f;
            vars->camera->height = 0.1f;
            vars->camera->elv = 0;
            vars->has_camera=1;
        }
        attackTarget=(void *)vars->aim.moby;
        moby_turn_to_yaw(obj,fast_arc_tan(attackTarget->position[0]-obj->position[0],attackTarget->position[1]-obj->position[1]));
        if (obj->state!=LEVIATHAN_SPITS) math_step_value_toward_target(&obj->position[2],&vars->rise_velocity,vars->target_z,PAL_ACCEL(PER_SEC_SQ(14)),PAL_ACCEL(PER_SEC_SQ(14)),0.84000003f);
        if (obj->state!=LEVIATHAN_SPITS && obj->state!=LEVIATHAN_EATS) {
            if (vec_distance_xy(obj->position,g_hero.motion.pos)<12.0f) vars->target_z=vars->surface_z-10.0f;
            else if (vec_distance_xy(obj->position,g_hero.motion.pos)<26.0f) vars->target_z=vars->surface_z-7.0f;
            else vars->target_z=vars->surface_z-4.0f;
        }
        if (vars->sees_far!=1 && vars->sees_near!=1 && obj->state!=LEVIATHAN_SPITS && obj->state!=LEVIATHAN_DIVES && obj->state!=LEVIATHAN_IS_UNDER_GROUND && obj->state!=LEVIATHAN_COMES_OUT && obj->state!=LEVIATHAN_EATS) {
            moby_set_state(obj,LEVIATHAN_STANDS,LEVIATHAN_IS_ALERT);
            if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,8);
        }
        break;
    }
    case LEVIATHAN_WAS_HIT:
    {
        Moby *dyingTarget;
        dyingTarget=(void *)vars->aim.moby;
        moby_turn_to_yaw(obj,fast_arc_tan(dyingTarget->position[0]-obj->position[0],dyingTarget->position[1]-obj->position[1]));
        if (obj->state!=LEVIATHAN_SPITS) math_step_value_toward_target(&obj->position[2],&vars->rise_velocity,vars->target_z,0.56f,0.56f,0.84000003f);
        /* fall through */
    }
    case LEVIATHAN_IS_DEAD:
        if (obj->anim_flags&MOBY_ANIM_ENDED) {SetDeathBits_pal(obj,0,3);DeleteMoby(obj);return;}
    {
    HomingCollectibleVars *childState;
    if (vars->info.health<=0.0f && moby_anim_passes_pal(obj,37.0f) && !(g_level_checkpoint_l19.mobys.gone[(s16)(flags=(u16)obj->uid)])) {
        int counts=g_moby_kill_counts[((s32)(flags<<16)>>17)+(g_current_map_index<<10)];
        if (!((flags&1) ? (counts>>4)&7 : counts&7)) {
            spawnedActor=CreateMoby(MOBY_CLASS_HOMING_COLLECTIBLE);
            if (spawnedActor) {
                u16 id=(u16)obj->uid;
                if (id&1) {
                    u8 *marks=g_moby_kill_counts+(((s32)(id<<16)>>17)+(g_current_map_index<<10));
                    if (((*marks>>4)&7)!=7) *marks+=0x10;
                } else {
                    u8 *marks=g_moby_kill_counts+(((s32)(id<<16)>>17)+(g_current_map_index<<10));
                    if ((*marks&7)!=7) *marks+=1;
                }
                spawnedActor->alpha=0x50;
                spawnedActor->flags|=0x800;
                spawnedActor->update_dist=0xFF; spawnedActor->draw_dist=0xFF; spawnedActor->in_view=1;
                spawnedActor->state=0; spawnedActor->command=0;
                qcopy(spawnedActor->position,vars->child->position);
                spawnedActor->position[2]+=1.0f;
                refresh_moby_spatial_bounds(spawnedActor);moby_copy_hero_light(spawnedActor);
                childState=spawnedActor->pvars; childState->anim_speed=0.1f;
                anim_start_blended_pal(spawnedActor,1,0,20);
                spawnedActor->anim_speed=childState->anim_speed+childState->anim_speed;spawnedActor->state=2;
            }
        }
    }
    }
        break;
    }
    switch (obj->state) {
    case LEVIATHAN_SPITS:
    {
        Moby *newActor;
        if (moby_get_anim_value(obj)>=4.0f && !vars->has_collision && !obj->seq) {
            CameraSystem *shake=&g_camera_l19;
            int j;
            shake->shake[0].amplitude=0.25f;
            shake->shake[0].frames=0x20;shake->shake[0].frames_max=0;
            obj->flags=(obj->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            obj->collision=obj->pclass->collision;vars->has_collision=1;
            for (j=0;j<5;j++) {
                Moby *effect;
                Moby *src;
                vec_random_direction(burst_vel,PAL_SPEED(PER_SEC(17)),0.42000002f);
                burst_vel[2]=math_fabs(burst_vel[2])*6.5f;
                if (burst_vel[2]>1.5000001f) burst_vel[2]=1.5000001f;
                FastVecAdd(burst_vel,burst_vel,&g_zero_vector_l19);
                src=(void *)vars->child;
                effect=cam_moby_create_pal(src,1,src->oclass,j,src->position,src->rot,burst_vel,0xFF,180.0f,45.0f);
                effect->update=(char *)moby_fade_out_update;
            }
            newActor=CreateMoby(MOBY_CLASS_LEVIATHAN_REMAINS);
            if (newActor) {
                moby_init_child_from_parent(newActor,vars->child);
                newActor->draw_dist=(u16)obj->draw_dist;newActor->update_dist=obj->update_dist;
                old_child=(void *)vars->child;
                {
                    int row;
                    for (row=0;row<4;row++) qcopy_nc(((char *)newActor->rot_rows)+row*16,old_child->rot_rows[row]);
                }
                DeleteMoby(vars->child);vars->child=newActor;
            }
        }
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            vars->target_z=vars->surface_z-7.0f;
            moby_set_state(obj,LEVIATHAN_DIVES,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    }
    case LEVIATHAN_STANDS:
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            count=obj->next_seq;
            if (count!=math_random_int_below(2)+3) anim_start_blended_pal(obj,math_random_int_below(2)+3,0,2);
            moby_set_state(obj,LEVIATHAN_GESTURES,-1);
        }
        break;
    case LEVIATHAN_GESTURES:
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,3);
            moby_set_state(obj,LEVIATHAN_STANDS,-1);
        }
        break;
    case LEVIATHAN_PAUSES:
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(obj,LEVIATHAN_DIVES,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,5);
        }
        break;
    case LEVIATHAN_DIVES:
        if (moby_anim_passes_pal(obj,13.0f)) PlayMobySound(4,0,obj);
        if (moby_get_anim_value(obj)>17.0f && obj->seq==2) {
            obj->anim_speed=0.5f;gfx_add_draw_callback_first(leviathan_draw_charge_flash,obj);
            if (obj->anim_flags&MOBY_ANIM_ENDED) {
                qcopy(vars->aim_point,vars->aim.position);
                moby_set_state(obj,LEVIATHAN_IS_UNDER_GROUND,-1);
                if (obj->next_seq!=4) anim_start_blended_pal(obj,4,20,17);
            }
        }
        break;
    case LEVIATHAN_IS_UNDER_GROUND:
        gfx_add_draw_callback_first(part_emit_beam_muzzle_glow,obj);
        if (vars->dive_progress>=1.0f) {PlayMobySound(3,0,obj);moby_set_state(obj,LEVIATHAN_COMES_OUT,-1);}
        break;
    case LEVIATHAN_COMES_OUT:
    {
        Particle *particle;
        gfx_add_draw_callback_first(DrawGrelbinBeamEffect,obj);
        qcopy(burst_vel,g_collision_hit_l19.point.i);
        for (i=9;i>=0;i--) {
            part_spawn_random_direction_effect(particle_vel,PAL_SPEED(PER_SEC(14)),PAL_SPEED(PER_SEC(16)));
            if (particle_vel[2]<0.0f) particle_vel[2]=-particle_vel[2];
            count=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            size_scale=math_random_float_range(0.6f,1.0f);
            part_spawn_fading_drift(vars->mouth_position,particle_vel,17,0x804020,count,127,127,210000.0f*size_scale,2100.0f,0.00584f,g_leviathan_particle_param);
            count=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            size_scale=math_random_float_range(0.6f,1.0f);
            particle=part_spawn_fading_drift(vars->mouth_position,particle_vel,17,0x804040,count,48,48,630000.0f*size_scale,4200.0f,0.00584f,0);
            if (particle) {
                char *g=g_particle_texture_table_l19;
                particle->texture=*(u8 *)((u8 *)*(char **)((u8 *)g + 0xD4));
            }
        }
        make_hit_descriptor(hit_matrix,obj,0x10001,&g_zero_vector_l19,(float)vars->info.damage);
        moby_transform_joint_point(obj,0,body_matrix);
        qcopy(particle_vel,body_matrix+0x30);
        vec_scale_to_length(offset,body_matrix,0.25f);
        FastVecAdd(particle_vel,particle_vel,offset);
        FastVecSub(delta,vars->aim_point,particle_vel);
        vec_scale_to_length(delta,delta,vars->pull_speed*60.0f);
        FastVecAdd(delta,delta,particle_vel);
        CollLine(particle_vel,delta,0,obj,hit_matrix);
        if (obj->state_time>40) {
            vars->second_radius-=0.05f;
            if (vars->second_radius<=0.0f) {
                vars->dive_progress=0.0f;vars->dive_scale=1.0f;vars->primary_radius=0.1f;vars->second_radius=0.1f;vars->pull_speed=0.1f;
                moby_set_state(obj,LEVIATHAN_LANDS,-1);
                if (obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8);
            }
        } else {
            vars->second_radius+=0.1f;if (vars->second_radius>1.0f) vars->second_radius=1.0f;
            vars->pull_speed+=0.2f;if (vars->pull_speed>1.0f) vars->pull_speed=1.0f;
        }
        break;
    }
    case LEVIATHAN_LANDS:
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(obj,LEVIATHAN_DIVES,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    case LEVIATHAN_EATS:
    {
        Moby *finalTarget;
        finalTarget=(void *)vars->aim.moby;
        if (finalTarget && finalTarget->oclass==MOBY_CLASS_YETI) moby_turn_to_yaw(vars->aim.moby,fast_arc_tan(obj->position[0]-finalTarget->position[0],obj->position[1]-finalTarget->position[1]));
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            vars->target_z=vars->surface_z-4.0f;
            if (vars->sees_far!=1 && vars->sees_near!=1) {
                moby_set_state(obj,LEVIATHAN_DIVES,LEVIATHAN_FIGHTS);
                if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
            } else {
                moby_set_state(obj,LEVIATHAN_STANDS,LEVIATHAN_IS_ALERT);
                if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,8);
            }
        }
        if (moby_anim_passes_pal(obj,11.0f) && obj->seq==6) {
            Moby *next;
            Moby *dead=vars->aim.moby;
            --g_active_yeti_count;
            DeleteMoby(dead);
            next=g_hero.moby;
            vars->aim.found=1;
            vars->aim.moby=(char *)next;
            qcopy(vars->aim.position,g_hero.motion.near_ground_point);
        }
        break;
    }
    }
    moby_tick_timers_age(obj);
}
