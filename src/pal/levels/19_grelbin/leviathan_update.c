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

extern CheckpointState g_level_l19_checkpoint;

extern struct Particle *part_spawn_fading_drift(void *position, void *velocity, int life, int color, int spin_speed,
    int start_alpha, int end_alpha, float start_size, float end_size, float gravity, int picture);
extern void part_spawn_random_direction_effect(void *, float, float);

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
extern void moby_fade_out_update(void *);
extern int g_leviathan_particle_param __attribute__((sda));
extern int g_active_yeti_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_moby_nibble_table[];
extern int leviathan_update_helper_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern char *cam_alloc_override_slot_pal(int);
extern void SetDeathBits_pal(void *,int,int);
extern int math_is_value_within_step_pal(void *,float);
extern Moby *cam_moby_create_pal(void *,int,int,int,void *,void *,void *,int,float,float);
extern void leviathan_draw_charge_flash(void *), part_emit_beam_muzzle_glow(void *), DrawGrelbinBeamEffect(void *);
extern void moby_tick_timers_age(void *);

/* Updates the Leviathan boss: eyes the hero, charges and fires its beam, takes hits and spawns the yeti it drops (PAL: 50 Hz timings). */
void leviathan_update_pal(Moby *obj)
{
    float direction[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    char hit_desc[0x30] __attribute__((aligned(16)));
    char joint_matrix[0x40] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    Moby *src_matrix;
    LeviathanVars *vars;
    Moby *spawned_actor;
    int can_act,i,value;
    float random_scale;
    u16 flags;

    if (g_hero.state.current == HERO_STATE_STAND_STILL) return;
    if (!moby_is_in_selected_zone(obj->position)) {
        obj->update_dist=FloatToInt((float)obj->draw_dist+15.0f);
        return;
    }
    vars=obj->pvars;
    if (obj->flags&0x80) {
        Moby *child=(void *)vars->child;
        if (child) child->flags|=0x80;
    } else {
        Moby *child=(void *)vars->child;
        if (child) child->flags&=0xFF7F;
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
    case 0:
    {
        Moby *idle_target;
        can_act=1;
        if (obj->group!=0xFF && g_moby_group_lists_l19[obj->group]) {
            if (moby_count_group_not_in_state(vars->watched_group,-1)) can_act=0;
        }
        if (vars->linked_moby!=-1) {
            idle_target=&g_moby_pool_start_l19[vars->linked_moby];
            if (idle_target && idle_target->state!=0xFE && idle_target->state!=0xFD) can_act=0;
        }
        if (can_act) {
            if (vars->sees_far==1) {
                moby_set_state(obj,4,2);
                if (obj->next_seq) anim_start_blended_pal(obj,0,0,8);
            } else if (vars->was_hit && FastDecTimer(&vars->hit_timer)) {
                moby_set_state(obj,2,1);
                vars->was_hit=0;
                if (vars->idle_delay<250) vars->idle_delay=PAL_FRAMES(math_random_int_range(480,600));
            }
        }
        idle_target=(void *)vars->aim.moby;
        moby_start_effect_from_entry(obj,fast_arc_tan(idle_target->position[0]-obj->position[0],idle_target->position[1]-obj->position[1]));
        break;
    }
    case 1:
        if ((vars->sees_far==1 || vars->sees_near==1) && obj->state!=11) {
            moby_set_state(obj,7,2);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    case 2:
    {
        Moby *attack_target;
        if (!vars->has_camera && g_hero.state.current!=HERO_STATE_RIDE) {
            vars->camera=cam_alloc_override_slot_pal(5);
            *(float *)((u8 *)(vars->camera))=10.0f;
            *(float *)((u8 *)(vars->camera) + 4)=0.1f;
            *(s32 *)((u8 *)(vars->camera) + 0xC)=0;
            vars->has_camera=1;
        }
        attack_target=(void *)vars->aim.moby;
        moby_start_effect_from_entry(obj,fast_arc_tan(attack_target->position[0]-obj->position[0],attack_target->position[1]-obj->position[1]));
        if (obj->state!=4) math_step_value_toward_target(&obj->position[2],&vars->rise_velocity,vars->target_z,PAL_ACCEL(PER_SEC_SQ(14)),PAL_ACCEL(PER_SEC_SQ(14)),0.84000003f);
        if (obj->state!=4 && obj->state!=11) {
            if (vec_distance_xy(obj->position,g_hero.motion.pos)<12.0f) vars->target_z=vars->surface_z-10.0f;
            else if (vec_distance_xy(obj->position,g_hero.motion.pos)<26.0f) vars->target_z=vars->surface_z-7.0f;
            else vars->target_z=vars->surface_z-4.0f;
        }
        if (vars->sees_far!=1 && vars->sees_near!=1 && obj->state!=4 && obj->state!=7 && obj->state!=8 && obj->state!=9 && obj->state!=11) {
            moby_set_state(obj,2,1);
            if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,8);
        }
        break;
    }
    case 4:
    {
        Moby *dying_target;
        dying_target=(void *)vars->aim.moby;
        moby_start_effect_from_entry(obj,fast_arc_tan(dying_target->position[0]-obj->position[0],dying_target->position[1]-obj->position[1]));
        if (obj->state!=4) math_step_value_toward_target(&obj->position[2],&vars->rise_velocity,vars->target_z,0.56f,0.56f,0.84000003f);
        /* fall through */
    }
    case 3:
        if (obj->anim_flags&2) {SetDeathBits_pal(obj,0,3);DeleteMoby(obj);return;}
    {
    HomingCollectibleVars *child_state;
    if (vars->info.health<=0.0f && math_is_value_within_step_pal(obj,37.0f) && !(g_level_l19_checkpoint.mobys.gone[(s16)(flags=(u16)obj->uid)])) {
        int counts=g_moby_nibble_table[((s32)(flags<<16)>>17)+(g_current_map_index<<10)];
        if (!((flags&1) ? (counts>>4)&7 : counts&7)) {
            spawned_actor=CreateMoby(MOBY_CLASS_HOMING_COLLECTIBLE);
            if (spawned_actor) {
                u16 id=(u16)obj->uid;
                if (id&1) {
                    u8 *marks=g_moby_nibble_table+(((s32)(id<<16)>>17)+(g_current_map_index<<10));
                    if (((*marks>>4)&7)!=7) *marks+=0x10;
                } else {
                    u8 *marks=g_moby_nibble_table+(((s32)(id<<16)>>17)+(g_current_map_index<<10));
                    if ((*marks&7)!=7) *marks+=1;
                }
                spawned_actor->alpha=0x50;
                spawned_actor->flags|=0x800;
                spawned_actor->update_dist=0xFF; spawned_actor->draw_dist=0xFF; spawned_actor->in_view=1;
                spawned_actor->state=0; spawned_actor->command=0;
                qcopy(spawned_actor->position,vars->child->position);
                spawned_actor->position[2]+=1.0f;
                refresh_moby_spatial_bounds(spawned_actor);moby_copy_hero_light(spawned_actor);
                child_state=spawned_actor->pvars; child_state->anim_speed=0.1f;
                anim_start_blended_pal(spawned_actor,1,0,20);
                spawned_actor->anim_speed=child_state->anim_speed+child_state->anim_speed;spawned_actor->state=2;
            }
        }
    }
    }
        break;
    }
    switch (obj->state) {
    case 4:
    {
        Moby *new_actor;
        if (moby_get_anim_value(obj)>=4.0f && !vars->has_collision && !obj->seq) {
            CameraSystem *shake=&g_camera_l19;
            int j;
            shake->shake[0].amplitude=0.25f;
            shake->shake[0].frames=0x20;shake->shake[0].frames_max=0;
            obj->flags=(obj->flags&0xFFBE)|0x1000;
            obj->collision=obj->pclass->collision;vars->has_collision=1;
            for (j=0;j<5;j++) {
                Moby *effect;
                Moby *src;
                vec_random_direction(direction,PAL_SPEED(PER_SEC(17)),0.42000002f);
                direction[2]=math_fabs(direction[2])*6.5f;
                if (direction[2]>1.5000001f) direction[2]=1.5000001f;
                FastVecAdd(direction,direction,&g_zero_vector_l19);
                src=(void *)vars->child;
                effect=cam_moby_create_pal(src,1,src->oclass,j,src->position,src->rot,direction,0xFF,180.0f,45.0f);
                effect->update=(char *)moby_fade_out_update;
            }
            new_actor=CreateMoby(0x1208);
            if (new_actor) {
                moby_init_child_from_parent(new_actor,vars->child);
                new_actor->draw_dist=(u16)obj->draw_dist;new_actor->update_dist=obj->update_dist;
                src_matrix=(void *)vars->child;
                {
                    int row;
                    for (row=0;row<4;row++) qcopy_nc(((char *)new_actor->rot_rows)+row*16,src_matrix->rot_rows[row]);
                }
                DeleteMoby(vars->child);vars->child=new_actor;
            }
        }
        if (obj->anim_flags&2) {
            vars->target_z=vars->surface_z-7.0f;
            moby_set_state(obj,7,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    }
    case 2:
        if (obj->anim_flags&2) {
            value=obj->next_seq;
            if (value!=math_random_int_below(2)+3) anim_start_blended_pal(obj,math_random_int_below(2)+3,0,2);
            moby_set_state(obj,3,-1);
        }
        break;
    case 3:
        if (obj->anim_flags&2) {
            if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,3);
            moby_set_state(obj,2,-1);
        }
        break;
    case 5:
        if (obj->anim_flags&2) {
            moby_set_state(obj,7,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,5);
        }
        break;
    case 7:
        if (math_is_value_within_step_pal(obj,13.0f)) PlayMobySound(4,0,obj);
        if (moby_get_anim_value(obj)>17.0f && obj->seq==2) {
            obj->anim_speed=0.5f;gfx_add_draw_callback_first(leviathan_draw_charge_flash,obj);
            if (obj->anim_flags&2) {
                qcopy(vars->aim_point,vars->aim.position);
                moby_set_state(obj,8,-1);
                if (obj->next_seq!=4) anim_start_blended_pal(obj,4,20,17);
            }
        }
        break;
    case 8:
        gfx_add_draw_callback_first(part_emit_beam_muzzle_glow,obj);
        if (vars->dive_progress>=1.0f) {PlayMobySound(3,0,obj);moby_set_state(obj,9,-1);}
        break;
    case 9:
    {
        Particle *particle;
        gfx_add_draw_callback_first(DrawGrelbinBeamEffect,obj);
        qcopy(direction,g_collision_hit_l19.point.i);
        for (i=9;i>=0;i--) {
            part_spawn_random_direction_effect(velocity,PAL_SPEED(PER_SEC(14)),PAL_SPEED(PER_SEC(16)));
            if (velocity[2]<0.0f) velocity[2]=-velocity[2];
            value=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            random_scale=math_random_float_range(0.6f,1.0f);
            part_spawn_fading_drift(vars->mouth_position,velocity,17,0x804020,value,127,127,210000.0f*random_scale,2100.0f,0.00584f,g_leviathan_particle_param);
            value=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            random_scale=math_random_float_range(0.6f,1.0f);
            particle=part_spawn_fading_drift(vars->mouth_position,velocity,17,0x804040,value,48,48,630000.0f*random_scale,4200.0f,0.00584f,0);
            if (particle) {
                char *g=g_particle_texture_table_l19;
                particle->texture=*(u8 *)((u8 *)*(char **)((u8 *)g + 0xD4));
            }
        }
        make_hit_descriptor(hit_desc,obj,0x10001,&g_zero_vector_l19,(float)vars->info.damage);
        moby_transform_joint_point(obj,0,joint_matrix);
        qcopy(velocity,joint_matrix+0x30);
        vec_scale_to_length(scaled,joint_matrix,0.25f);
        FastVecAdd(velocity,velocity,scaled);
        FastVecSub(delta,vars->aim_point,velocity);
        vec_scale_to_length(delta,delta,vars->pull_speed*60.0f);
        FastVecAdd(delta,delta,velocity);
        CollLine(velocity,delta,0,obj,hit_desc);
        if (obj->state_time>40) {
            vars->second_radius-=0.05f;
            if (vars->second_radius<=0.0f) {
                vars->dive_progress=0.0f;vars->dive_scale=1.0f;vars->primary_radius=0.1f;vars->second_radius=0.1f;vars->pull_speed=0.1f;
                moby_set_state(obj,10,-1);
                if (obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8);
            }
        } else {
            vars->second_radius+=0.1f;if (vars->second_radius>1.0f) vars->second_radius=1.0f;
            vars->pull_speed+=0.2f;if (vars->pull_speed>1.0f) vars->pull_speed=1.0f;
        }
        break;
    }
    case 10:
        if (obj->anim_flags&2) {
            moby_set_state(obj,7,-1);
            if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
        }
        break;
    case 11:
    {
        Moby *final_target;
        final_target=(void *)vars->aim.moby;
        if (final_target && final_target->oclass==MOBY_CLASS_YETI) moby_start_effect_from_entry(vars->aim.moby,fast_arc_tan(obj->position[0]-final_target->position[0],obj->position[1]-final_target->position[1]));
        if (obj->anim_flags&2) {
            vars->target_z=vars->surface_z-4.0f;
            if (vars->sees_far!=1 && vars->sees_near!=1) {
                moby_set_state(obj,7,2);
                if (obj->next_seq!=2) anim_start_blended_pal(obj,2,0,8);
            } else {
                moby_set_state(obj,2,1);
                if (obj->next_seq!=1) anim_start_blended_pal(obj,1,0,8);
            }
        }
        if (math_is_value_within_step_pal(obj,11.0f) && obj->seq==6) {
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
