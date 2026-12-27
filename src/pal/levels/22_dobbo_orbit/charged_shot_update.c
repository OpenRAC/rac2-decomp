#include "names.h"
/* charged_shot_update_pal, the PAL copy of charged_shot_update: the same C, where (all 50 Hz values)
   the charge divisor 0.033333335f becomes 0.039473683f, the light argument 20 becomes 17,
   0.33333334f becomes 0.40000004f, the launch 0.6666667f becomes 0.8000001f, vars+0x50's 1.0f becomes 1.2f,
   the >=6 test becomes >=5, 0.39999998f becomes 0.27999997f, the 50 limit and countdown become 42,
   the >5 clamp becomes >4, 0.016666668f becomes 0.020000001f and the 45 argument becomes 37. */
#include "common.h"
#include "pal_units.h"
#include "structs/point_light.h"
#include "structs/particle.h"
#include "pvars/charged_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/particles.h"
#include "globals/charged_shot_screen_effect.h"

extern void multiply_matrix3x3(void *, void *, void *);
extern void quaternion_to_rotation_basis(void *, void *);
extern void vec_negate_and_forward(void *, void *, int);
/* Retail state update, reconstructed from USA v1.01 level 22. */
extern char *g_player_slot_flag_hero __attribute__((sda)), *g_player_slot_flag_other __attribute__((sda));
extern int g_charge_voice_player __attribute__((sda)), g_charge_voice_other __attribute__((sda));
extern float g_charged_shot_turn_normal __attribute__((sda)), g_charged_shot_turn_alt __attribute__((sda));
extern float g_charged_shot_vec_scale __attribute__((sda)), g_charged_shot_turn_arg __attribute__((sda));
extern float g_charged_shot_turn_limit __attribute__((sda)), g_charged_shot_speed __attribute__((sda)), g_charged_shot_hero_range __attribute__((sda));
extern int g_hero_flag_a MACRO_ADDR, g_charged_shot_active MACRO_ADDR;
extern ChargedShotScreenEffect g_charged_shot_screen_effect MACRO_ADDR;
extern int g_frame_counter_l22 MACRO_ADDR;
extern PointLight g_effect_light_table_l22[];
extern char g_hit_moby_list_l22[], g_effect_position_params[] MACRO_ADDR;
extern float g_planet_radius MACRO_ADDR, g_space_ship_param_z MACRO_ADDR;
extern unsigned char *g_spark_texture __attribute__((nosda));
extern void part_spawn_homing_trail_pal(int,void *,void *), part_spawn_glow_record(void *,int,int,int,int,float,float);
extern int gfx_add_point_light(void *,float,float,int);
extern void DeleteMoby(char *);
extern void vec_turn_toward_target(void *,void *,void *,void *,float,float,float,void *,float,void *);
extern int coll_process_hit(void *,int,void *,int,float);
extern void moby_queue_knockback_for_nodes(void *,void *,void *,int,int,int,int,int,float,float,float);
extern char *SpawnExplosion_pal(void *,int,int,int,float,float,int,int,int,int,int,int,int,void *);
extern void *SpawnJointFollowParticle(void *,int,int,int,float);
/* Same registers as its definition: integers a0-t3 then one stack word, the float in $f12. */
extern void *part_spawn_spark_pal(void *,void *,int,int,float,int,int,int,int,int);
extern char *part_spawn_short_lived_pal(void *,void *,int,void *);
typedef struct { char prefix[0x10]; float inverse; char gap[2]; short kind; int color; } ParticleTail;
void charged_shot_update_pal(Moby *moby) {
    struct { Vec4 point, velocity, ground, motion, matrix[3], rotation, direction, scratch, intercept, result, predicted; } frame;
    ChargedShotVars *vars = moby->pvars;
    char **shot_slot = &g_player_slot_flag_other;
    int hit;
    float hit_radius, effect_scale, rotation_length, turn_rate;
    if (((int)moby->parent)==(int)g_hero.moby) shot_slot=&g_player_slot_flag_hero;
    switch (moby->state) {
    case 0: {
        float charge, light_intensity, light_size;
        int r, g, b, count;
        if (vars->on_planet && (g_hero.vehicle_mode==HERO_AS_GIANT_CLANK || !vars->in_flight)) {
            if (!vars->is_other_slot && shot_slot==&g_player_slot_flag_other) { g_charged_shot_screen_effect.enabled=1; g_charged_shot_screen_effect.color=0xFFFF00; }
            charge=IntToFloat(++vars->is_other_slot)*0.039473683f;
            if(charge>1.0f) charge=1.0f;
            if(vars->in_flight) charge *= charge*10.0f;
            else charge *= charge*5.0f;
            { int i; for(i=0;i<FloatToInt(charge);i++) {
                int r, g, b;
                u32 color;
                frame.velocity.q=0;
                frame.velocity.f[0]=math_random_float_range(-1.0f,1.0f);
                frame.velocity.f[1]=math_random_float_range(-1.0f,1.0f);
                frame.velocity.f[2]=math_random_float_range(-1.0f,1.0f);
                frame.point.q=frame.velocity.q;
                if(vars->in_flight) {r=79;g=175;b=255;} else {r=111;g=31;b=15;}
                g=math_random_int_range(r,g); b=math_random_int_range(r,b);
                if(b>255)b=255; if(g>255)g=255;
                vec_scale_to_length(&frame.point,&frame.point,math_random_float_range(15.0f,30.0f));
                add_vectors(&frame.velocity,&frame.point,moby->position);
                color=((u32)g<<8)|0x7F000000;
                part_spawn_homing_trail_pal(((u32)b<<16|color)|r,&frame.point,moby);
            } }
            if(vars->is_other_slot<50) {
                int alpha=g_charged_shot_screen_effect.color>>24;
                if(!g_charged_shot_screen_effect.command && alpha==255) alpha=37;
                g_charged_shot_screen_effect.command=0x1F00000042ULL;
                { int previous=alpha; alpha++; if (previous>=36) alpha=37; }
                g_charged_shot_screen_effect.color=(g_charged_shot_screen_effect.color&0xFFFF00)|(alpha<<24);
            } else g_charged_shot_screen_effect.color |= 0xFF000000;
            if(vars->light!=-1) {
                PointLight *effects=g_effect_light_table_l22; char *lights,*light;
                effects[vars->light].position[0]=moby->position[0];
                effects[vars->light].position[1]=moby->position[1];
                effects[vars->light].position[2]=moby->position[2];
                count=vars->is_other_slot; if(count>50)count=50; if(count<0)count=0;
                effects[vars->light].radius=IntToFloat(count)*0.14f;
                light_intensity=IntToFloat(vars->is_other_slot)*0.039473683f; if(light_intensity>1.0f)light_intensity=1.0f;
                lights=(char *)effects->position; light=lights+vars->light*32;
                r=math_random_int_range(15,47)&255;g=math_random_int_range(47,63)&255;b=math_random_int_range(63,127)&255;
                part_spawn_glow_record(light,r,g,b,17,light_intensity*840000.0f,0.0f);
                effects[vars->light].red=math_random_float_range(effects[vars->light].red*0.8f,effects[vars->light].radius*2.0f*0.14285715f);
                light_size=effects[vars->light].red;
                {
                    float secondary=effects[vars->light].green*0.8f;
                    effects[vars->light].green=math_random_float_range(secondary>light_size?light_size:secondary,light_size);
                }
            } else if(!(g_frame_counter_l22&3)) vars->light=gfx_add_point_light(moby->position,0.0f,0.0f,0);
        } else {
            g_charged_shot_active=0; g_charged_shot_screen_effect.enabled=0;vars->is_other_slot=0;
            snd_start_in_slot(22,0,0);
            if(vars->in_flight) { if(g_charge_voice_player!=-1) {snd_stop_voice(g_charge_voice_player);g_charge_voice_player=snd_start_in_slot(21,0,0);} }
            else if(g_charge_voice_other!=-1) {snd_stop_voice(g_charge_voice_other);g_charge_voice_other=snd_start_in_slot(21,0,0);}
            if(!g_hero_flag_a) {
                vars->velocity[0]=FastCos(g_hero.motion.rot[2])*PAL_SPEED(PER_SEC(40));
                vars->velocity[1]=FastSin(g_hero.motion.rot[2])*PAL_SPEED(PER_SEC(40));vars->velocity[2]=0.0f;moby->state=1;
            } else {FastVecScale(vars,moby->rot_rows,2.0f);moby->state=1;}
            vars->frames=0;
        }
    } break;
    case 1: {
        hit_radius=IntToFloat(vars->frames)*PAL_SPEED(PER_SEC(20))+1.3f;
        vars->frames++;effect_scale=hit_radius+3.5f;hit_radius*=0.5f;
        gravity_get_up_direction(moby->position,&frame.ground,1);
        if (vars->in_flight) vec_scale_to_length(&frame.motion,moby->rot_rows,2.0f);
        else vec_scale_to_length(&frame.motion,moby->rot_rows,g_charged_shot_speed);
        vec_scale_to_length(&frame.direction,&frame.ground,1.0f);
        FastVecCross(&frame.rotation,moby->rot_rows[2],&frame.direction);
        turn_rate=vars->in_flight?g_charged_shot_turn_alt:g_charged_shot_turn_normal;
        FastVecScale(&frame.rotation,&frame.rotation,turn_rate);
        rotation_length=FastVecLength(&frame.rotation);
        frame.rotation.f[3]=-square_root(1.0f-rotation_length*rotation_length);
        quaternion_to_rotation_basis(&frame.rotation,frame.matrix);
        multiply_matrix3x3(moby->rot_rows,frame.matrix,moby->rot_rows);
        if(vars->in_flight) {
            if(fast_vec_dist(g_hero.motion.pos,moby->position)<g_charged_shot_hero_range) { vars->owner=0;vars->can_hit_owner=0; }
        } else {FastVecScale(&frame.motion,vars->direction,1.2f);vec_scale_to_length(&frame.scratch,&frame.motion,1.0f);qcopy(moby->rot_rows,&frame.scratch);}
        if((int)vars->owner && vars->in_flight && vars->can_hit_owner && vars->frames>=5) {
            FastVecSub(&frame.scratch,moby->position,vars->owner->position);
            if(FastVecDot(&frame.scratch,&frame.motion)<0.0f) {
                FastVecScale(&frame.predicted,((u8 *)vars->owner)+0xE0,g_charged_shot_vec_scale);
                FastVecAdd(&frame.result,vars->owner->position,&frame.predicted);
                vec_turn_toward_target(moby->position,moby->rot_rows,&frame.result,vars->turn_velocity,g_charged_shot_turn_arg,g_charged_shot_turn_limit,0.0f,&frame.ground,0.0f,&frame.intercept);
                vec_scale_to_length(moby->rot_rows,moby->rot_rows,1.0f);FastVecScale(&frame.motion,moby->rot_rows,2.0f);
            }
        }
        *(VecQuad *)vars->velocity=frame.motion.q;
        if(vars->light!=-1) {
            PointLight *effects=g_effect_light_table_l22;
            effects[vars->light].radius*=0.27999997f;
            if(effects[vars->light].radius<0.0001f) {gfx_free_point_light(vars->light);vars->light=-1;}
        }
        if(vars->frames>42 || g_hero.vehicle_mode!=HERO_AS_GIANT_CLANK) {
            if(((int)moby->parent)==(int)g_hero.moby) {if(g_charge_voice_player!=-1){snd_stop_voice(g_charge_voice_player);g_charge_voice_player=-1;}}
            else if(g_charge_voice_other!=-1){snd_stop_voice(g_charge_voice_other);g_charge_voice_other=-1;}
            DeleteMoby(*shot_slot);*shot_slot=0;return;
        }
        add_vectors(&frame.ground,moby->position,vars);
        if(!vars->in_flight && gravity_get_center_distance(moby->position)-g_planet_radius<1.3f) arena_push_point_out(moby->position,1.3f);
        if(moby->position[0]<2.0f || moby->position[0]>1021.0f || moby->position[1]<2.0f || moby->position[1]>1021.0f || moby->position[2]<2.0f || moby->position[2]>1021.0f) {
            if(((int)moby->parent)==(int)g_hero.moby) {if(g_charge_voice_player!=-1){snd_stop_voice(g_charge_voice_player);g_charge_voice_player=-1;}}
            else if(g_charge_voice_other!=-1){snd_stop_voice(g_charge_voice_other);g_charge_voice_other=-1;}
            DeleteMoby(*shot_slot);*shot_slot=0;return;
        }
        if(vars->in_flight) {
            int count,i; float emission; Particle *particle;
            hit=coll_process_hit(moby->position,16,moby,0,hit_radius);
            frame.ground.q=*(VecQuad *)moby->position;
            moby_queue_knockback_for_nodes(moby,&frame.ground,g_hit_moby_list_l22,hit,0,0x8B0000,2,1,g_space_ship_param_z,1.0f,1.0f);
            if(hit)SpawnExplosion_pal(moby->position,0,25,20,1.0f,20.0f,20,20,45,1,1,0,0,0);
            count=42-vars->frames;if(count>4)count=4;
            emission=effect_scale*105000.0f;
            { int r=math_random_int_range(63,127),g=math_random_int_range(47,63),b=math_random_int_range(15,47);
            u32 x=(u32)g<<8|0x4F000000; SpawnJointFollowParticle(moby,((u32)r<<16|x)|b,count,-1,emission); }
            part_spawn_random_direction_effect(&frame.point,effect_scale*PAL_SPEED(PER_SEC(1)),(effect_scale+effect_scale)*PAL_SPEED(PER_SEC(1)));
            { int r=math_random_int_range(63,127),g=math_random_int_range(47,63),b=math_random_int_range(15,47); u32 x=(u32)g<<8|0x7F000000;
            part_spawn_spark_pal(moby->position,&frame.point,((u32)r<<16|x)|b,0x4F7F4F2F,210000.0f,37,1,*g_spark_texture,-1,0); }
            for(i=5;i>=0;i--) {
                part_spawn_random_direction_effect(&frame.point,effect_scale*PAL_SPEED(PER_SEC(1)),(effect_scale+effect_scale)*PAL_SPEED(PER_SEC(1)));
                part_spawn_random_direction_effect(&frame.velocity,0.0f,effect_scale*0.5f);
                add_vectors(&frame.ground,&frame.velocity,moby->position);
                particle=part_spawn_short_lived_pal(&frame.velocity,&frame.point,127,moby);
                if(particle)particle->size=math_random_float_range(6000.0f,32000.0f)*effect_scale*0.4f;
            }
            for(i=0;i<8;i++) {
                particle=part_spawn_short_lived_pal(moby->position,g_effect_position_params,127,moby);
                if(particle) {
                    ParticleTail *tail=(ParticleTail *)particle->data;
                    if(i==2 && !math_random_int_below(8))particle->size=180000.0f;
                    else particle->size=math_random_float_range(80000.0f,120000.0f);
                    particle->size*=effect_scale;particle->timer=2;
                    { int color=0x7F7F7F; float inverse=1.0f/IntToFloat(2); tail->kind=3;tail->color=color;tail->inverse=inverse; }
                }
            }
        } else {
            int count; float emission;
            hit=coll_process_hit(moby->position,16,moby->parent,0,hit_radius);
            frame.ground.q=*(VecQuad *)moby->position;
            moby_queue_knockback_for_nodes(moby,&frame.ground,g_hit_moby_list_l22,hit,0,0x8B0007,2,1,g_space_ship_param_z,1.0f,1.0f);
            if(hit)SpawnExplosion_pal(moby->position,0,25,20,1.0f,20.0f,20,20,45,1,1,0,0,0);
            count=42-vars->frames;if(count>4)count=4;
            emission=effect_scale*105000.0f;
            { int r=math_random_int_range(15,47),g=math_random_int_range(47,63),b=math_random_int_range(63,127);
            u32 x=(u32)g<<8|0x4F000000; SpawnJointFollowParticle(moby,((u32)r<<16|x)|b,count,-1,emission); }
            part_spawn_random_direction_effect(&frame.point,effect_scale*PAL_SPEED(PER_SEC(1)),(effect_scale+effect_scale)*PAL_SPEED(PER_SEC(1)));
            { int r=math_random_int_range(15,47),g=math_random_int_range(31,47),b=math_random_int_range(63,127); u32 x=(u32)g<<8|0x7F000000;
            part_spawn_spark_pal(moby->position,&frame.point,((u32)r<<16|x)|b,0x4F1F1F7F,210000.0f,37,1,*g_spark_texture,-1,0); }
        }
    } break;
    default: break;
    }
    if(g_hero_flag_a) {gravity_get_up_direction(moby->position,vars->up,0);vec_negate_and_forward(moby->rot_rows,vars->up,0);}
    vars->on_planet=0;
}
