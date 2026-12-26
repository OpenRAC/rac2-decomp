#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
/* Retail state update, reconstructed from USA v1.01 level 22. */
extern char *g_player_slot_flag_hero __attribute__((sda)), *g_player_slot_flag_other __attribute__((sda));
extern int g_charge_voice_player __attribute__((sda)), g_charge_voice_other __attribute__((sda));
extern float g_charged_shot_turn_normal __attribute__((sda)), g_charged_shot_turn_alt __attribute__((sda));
extern float g_charged_shot_vec_scale __attribute__((sda)), g_charged_shot_turn_arg __attribute__((sda));
extern float g_charged_shot_turn_limit __attribute__((sda)), g_charged_shot_speed __attribute__((sda)), g_charged_shot_hero_range __attribute__((sda));
extern int g_hero_flag_a MACRO_ADDR, g_charged_shot_active MACRO_ADDR;
typedef struct { int enabled; unsigned int color; unsigned long long command; } ScreenEffect;
extern ScreenEffect g_charged_shot_screen_effect MACRO_ADDR;
extern int g_frame_l22_counter MACRO_ADDR;
typedef struct { float size, secondary, unknown[2]; float position[3], radius; } Effect;
extern Effect g_effect_l22_light_table[];
extern char g_hit_l22_moby_list[], g_effect_position_params[] MACRO_ADDR;
extern float g_planet_radius MACRO_ADDR, g_space_ship_param_z MACRO_ADDR;
extern unsigned char *g_spark_texture __attribute__((nosda));
extern float IntToFloat(int);
extern int FloatToInt(float), math_random_int_range(int,int), math_random_int_below(int);
extern float math_random_float_range(float,float), FastCos(float), FastSin(float), square_root(float);
extern void vec_scale_to_length(void *,void *,float), FastVecScale(void *,void *,float);
extern void add_vectors(void *,void *,void *), FastVecAdd(void *,void *,void *), FastVecSub(void *,void *,void *);
extern void part_spawn_homing_trail(int,void *,void *), part_spawn_glow_record(void *,int,int,int,int,float,float);
extern int gfx_add_point_light(void *,float,float,int);
extern void snd_stop_voice(int), DeleteMoby(char *), gfx_free_point_light(int);
extern int snd_start_in_slot(int,int,int);
extern void gravity_get_up_direction(void *,void *,int), vec_negate_and_forward(void *,void *,int);
extern void quaternion_to_rotation_basis(void *,void *), multiply_matrix3x3(void *,void *,void *);
extern float FastVecLength(void *),FastVecDot(void *,void *),fast_vec_dist(void *,void *),gravity_get_center_distance(void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_turn_toward_target(void *,void *,void *,void *,float,float,float,void *,float,void *);
extern void arena_push_point_out(void *,float);
extern int coll_process_hit(void *,int,void *,int,float);
extern void moby_queue_knockback_for_nodes(void *,void *,void *,int,int,int,int,int,float,float,float);
extern char *SpawnExplosion(void *,int,int,int,float,float,int,int,int,int,int,int,int,void *);
extern void *SpawnJointFollowParticle(void *,int,int,int,float);
extern void part_spawn_random_direction_effect(void *,float,float);
/* Same registers as its definition: integers a0-t3 then one stack word, the float in $f12. */
extern void *part_spawn_spark(void *,void *,int,int,float,int,int,int,int,int);
extern char *part_spawn_short_lived(void *,void *,int,void *);
typedef struct { char prefix[0x10]; float inverse; char gap[2]; short kind; int color; } ParticleTail;
/* Per-frame update of a charged energy shot. While the trigger is held it draws in sparks and
   grows a light; on release it flies, hits whatever it touches and leaves particles, and what is
   probably the upgraded version also homes on its target. It is removed after 50 frames, on
   leaving the map, or when the hero leaves state 2. */
void charged_shot_update(Moby *moby) {
    struct { Vec4 point, velocity, ground, motion, matrix[3], rotation, direction, scratch, intercept, result, predicted; } frame;
    char *pvars = moby->pvars;
    char **shot_slot = &g_player_slot_flag_other;
    int hit;
    float hit_radius, effect_scale, rotation_length, turn_rate;
    if (*(int *)((u8 *)moby + 0xB8)==(int)g_hero.moby) shot_slot=&g_player_slot_flag_hero;
    switch (*(unsigned char *)((u8 *)moby + 0x20)) {
    case 0: {
        float charge, light_intensity, light_size;
        int r, g, b, count;
        if (*(short *)((u8 *)pvars + 0x2E) && (g_hero.vehicle_mode==HERO_AS_GIANT_CLANK || !*(short *)((u8 *)pvars + 0x40))) {
            if (!*(int *)((u8 *)pvars + 0x10) && shot_slot==&g_player_slot_flag_other) { g_charged_shot_screen_effect.enabled=1; g_charged_shot_screen_effect.color=0xFFFF00; }
            charge=IntToFloat(++*(int *)((u8 *)pvars + 0x10))*0.033333335f;
            if(charge>1.0f) charge=1.0f;
            if(*(short *)((u8 *)pvars + 0x40)) charge *= charge*10.0f;
            else charge *= charge*5.0f;
            { int i; for(i=0;i<FloatToInt(charge);i++) {
                int r, g, b;
                u32 color;
                frame.velocity.q=0;
                frame.velocity.f[0]=math_random_float_range(-1.0f,1.0f);
                frame.velocity.f[1]=math_random_float_range(-1.0f,1.0f);
                frame.velocity.f[2]=math_random_float_range(-1.0f,1.0f);
                frame.point.q=frame.velocity.q;
                if(*(short *)((u8 *)pvars + 0x40)) {r=79;g=175;b=255;} else {r=111;g=31;b=15;}
                g=math_random_int_range(r,g); b=math_random_int_range(r,b);
                if(b>255)b=255; if(g>255)g=255;
                vec_scale_to_length(&frame.point,&frame.point,math_random_float_range(15.0f,30.0f));
                add_vectors(&frame.velocity,&frame.point,moby->position);
                color=((u32)g<<8)|0x7F000000;
                part_spawn_homing_trail(((u32)b<<16|color)|r,&frame.point,moby);
            } }
            if(*(int *)((u8 *)pvars + 0x10)<50) {
                int alpha=g_charged_shot_screen_effect.color>>24;
                if(!g_charged_shot_screen_effect.command && alpha==255) alpha=37;
                g_charged_shot_screen_effect.command=0x1F00000042ULL;
                { int previous=alpha; alpha++; if (previous>=36) alpha=37; }
                g_charged_shot_screen_effect.color=(g_charged_shot_screen_effect.color&0xFFFF00)|(alpha<<24);
            } else g_charged_shot_screen_effect.color |= 0xFF000000;
            if(*(short *)((u8 *)pvars + 0x2C)!=-1) {
                Effect *effects=g_effect_l22_light_table; char *lights,*light;
                effects[*(short *)((u8 *)pvars + 0x2C)].position[0]=*(float *)((u8 *)moby + 0x10);
                effects[*(short *)((u8 *)pvars + 0x2C)].position[1]=*(float *)((u8 *)moby + 0x14);
                effects[*(short *)((u8 *)pvars + 0x2C)].position[2]=*(float *)((u8 *)moby + 0x18);
                count=*(int *)((u8 *)pvars + 0x10); if(count>50)count=50; if(count<0)count=0;
                effects[*(short *)((u8 *)pvars + 0x2C)].radius=IntToFloat(count)*0.14f;
                light_intensity=IntToFloat(*(int *)((u8 *)pvars + 0x10))*0.033333335f; if(light_intensity>1.0f)light_intensity=1.0f;
                lights=(char *)effects->position; light=lights+*(short *)((u8 *)pvars + 0x2C)*32;
                r=math_random_int_range(15,47)&255;g=math_random_int_range(47,63)&255;b=math_random_int_range(63,127)&255;
                part_spawn_glow_record(light,r,g,b,20,light_intensity*840000.0f,0.0f);
                effects[*(short *)((u8 *)pvars + 0x2C)].size=math_random_float_range(effects[*(short *)((u8 *)pvars + 0x2C)].size*0.8f,effects[*(short *)((u8 *)pvars + 0x2C)].radius*2.0f*0.14285715f);
                light_size=effects[*(short *)((u8 *)pvars + 0x2C)].size;
                {
                    float secondary=effects[*(short *)((u8 *)pvars + 0x2C)].secondary*0.8f;
                    effects[*(short *)((u8 *)pvars + 0x2C)].secondary=math_random_float_range(secondary>light_size?light_size:secondary,light_size);
                }
            } else if(!(g_frame_l22_counter&3)) *(short *)((u8 *)pvars + 0x2C)=gfx_add_point_light(moby->position,0.0f,0.0f,0);
        } else {
            g_charged_shot_active=0; g_charged_shot_screen_effect.enabled=0;*(int *)((u8 *)pvars + 0x10)=0;
            snd_start_in_slot(22,0,0);
            if(*(short *)((u8 *)pvars + 0x40)) { if(g_charge_voice_player!=-1) {snd_stop_voice(g_charge_voice_player);g_charge_voice_player=snd_start_in_slot(21,0,0);} }
            else if(g_charge_voice_other!=-1) {snd_stop_voice(g_charge_voice_other);g_charge_voice_other=snd_start_in_slot(21,0,0);}
            if(!g_hero_flag_a) {
                *(float *)((u8 *)pvars + 0)=FastCos(g_hero.motion.rot[2])*0.6666667f;
                *(float *)((u8 *)pvars + 4)=FastSin(g_hero.motion.rot[2])*0.6666667f;*(float *)((u8 *)pvars + 8)=0.0f;*(unsigned char *)((u8 *)moby + 0x20)=1;
            } else {FastVecScale(pvars,moby->rot_rows,2.0f);*(unsigned char *)((u8 *)moby + 0x20)=1;}
            *(int *)((u8 *)pvars + 0x14)=0;
        }
    } break;
    case 1: {
        hit_radius=IntToFloat(*(int *)((u8 *)pvars + 0x14))*0.33333334f+1.3f;
        (*(int *)((u8 *)pvars + 0x14))++;effect_scale=hit_radius+3.5f;hit_radius*=0.5f;
        gravity_get_up_direction(moby->position,&frame.ground,1);
        if (*(short *)((u8 *)pvars + 0x40)) vec_scale_to_length(&frame.motion,moby->rot_rows,2.0f);
        else vec_scale_to_length(&frame.motion,moby->rot_rows,g_charged_shot_speed);
        vec_scale_to_length(&frame.direction,&frame.ground,1.0f);
        FastVecCross(&frame.rotation,moby->rot_rows[2],&frame.direction);
        turn_rate=*(short *)((u8 *)pvars + 0x40)?g_charged_shot_turn_alt:g_charged_shot_turn_normal;
        FastVecScale(&frame.rotation,&frame.rotation,turn_rate);
        rotation_length=FastVecLength(&frame.rotation);
        frame.rotation.f[3]=-square_root(1.0f-rotation_length*rotation_length);
        quaternion_to_rotation_basis(&frame.rotation,frame.matrix);
        multiply_matrix3x3(moby->rot_rows,frame.matrix,moby->rot_rows);
        if(*(short *)((u8 *)pvars + 0x40)) {
            if(fast_vec_dist((Vec4 *)g_hero.motion.pos,moby->position)<g_charged_shot_hero_range) { *(int *)((u8 *)pvars + 0x44)=0;*(short *)((u8 *)pvars + 0x42)=0; }
        } else {FastVecScale(&frame.motion,pvars+0x50,1.0f);vec_scale_to_length(&frame.scratch,&frame.motion,1.0f);qcopy(moby->rot_rows,&frame.scratch);}
        if(*(int *)((u8 *)pvars + 0x44) && *(short *)((u8 *)pvars + 0x40) && *(short *)((u8 *)pvars + 0x42) && *(int *)((u8 *)pvars + 0x14)>=6) {
            FastVecSub(&frame.scratch,moby->position,*(char **)(pvars+0x44)+0x10);
            if(FastVecDot(&frame.scratch,&frame.motion)<0.0f) {
                FastVecScale(&frame.predicted,*(char **)(pvars+0x44)+0xE0,g_charged_shot_vec_scale);
                FastVecAdd(&frame.result,*(char **)(pvars+0x44)+0x10,&frame.predicted);
                vec_turn_toward_target(moby->position,moby->rot_rows,&frame.result,pvars+0x48,g_charged_shot_turn_arg,g_charged_shot_turn_limit,0.0f,&frame.ground,0.0f,&frame.intercept);
                vec_scale_to_length(moby->rot_rows,moby->rot_rows,1.0f);FastVecScale(&frame.motion,moby->rot_rows,2.0f);
            }
        }
        *(VecQuad *)pvars=frame.motion.q;
        if(*(short *)((u8 *)pvars + 0x2C)!=-1) {
            Effect *effects=g_effect_l22_light_table;
            effects[*(short *)((u8 *)pvars + 0x2C)].radius*=0.39999998f;
            if(effects[*(short *)((u8 *)pvars + 0x2C)].radius<0.0001f) {gfx_free_point_light(*(short *)((u8 *)pvars + 0x2C));*(short *)((u8 *)pvars + 0x2C)=-1;}
        }
        if(*(int *)((u8 *)pvars + 0x14)>50 || g_hero.vehicle_mode!=HERO_AS_GIANT_CLANK) {
            if(*(int *)((u8 *)moby + 0xB8)==(int)g_hero.moby) {if(g_charge_voice_player!=-1){snd_stop_voice(g_charge_voice_player);g_charge_voice_player=-1;}}
            else if(g_charge_voice_other!=-1){snd_stop_voice(g_charge_voice_other);g_charge_voice_other=-1;}
            DeleteMoby(*shot_slot);*shot_slot=0;return;
        }
        add_vectors(&frame.ground,moby->position,pvars);
        if(!*(short *)((u8 *)pvars + 0x40) && gravity_get_center_distance(moby->position)-g_planet_radius<1.3f) arena_push_point_out(moby->position,1.3f);
        if(*(float *)((u8 *)moby + 0x10)<2.0f || *(float *)((u8 *)moby + 0x10)>1021.0f || *(float *)((u8 *)moby + 0x14)<2.0f || *(float *)((u8 *)moby + 0x14)>1021.0f || *(float *)((u8 *)moby + 0x18)<2.0f || *(float *)((u8 *)moby + 0x18)>1021.0f) {
            if(*(int *)((u8 *)moby + 0xB8)==(int)g_hero.moby) {if(g_charge_voice_player!=-1){snd_stop_voice(g_charge_voice_player);g_charge_voice_player=-1;}}
            else if(g_charge_voice_other!=-1){snd_stop_voice(g_charge_voice_other);g_charge_voice_other=-1;}
            DeleteMoby(*shot_slot);*shot_slot=0;return;
        }
        if(*(short *)((u8 *)pvars + 0x40)) {
            int count,i; float particle_size; char *particle;
            hit=coll_process_hit(moby->position,16,moby,0,hit_radius);
            frame.ground.q=*(VecQuad *)moby->position;
            moby_queue_knockback_for_nodes(moby,&frame.ground,g_hit_l22_moby_list,hit,0,0x8B0000,2,1,g_space_ship_param_z,1.0f,1.0f);
            if(hit)SpawnExplosion(moby->position,0,25,20,1.0f,20.0f,20,20,45,1,1,0,0,0);
            count=50-*(int *)((u8 *)pvars + 0x14);if(count>5)count=5;
            particle_size=effect_scale*105000.0f;
            { int r=math_random_int_range(63,127),g=math_random_int_range(47,63),b=math_random_int_range(15,47);
            u32 x=(u32)g<<8|0x4F000000; SpawnJointFollowParticle(moby,((u32)r<<16|x)|b,count,-1,particle_size); }
            part_spawn_random_direction_effect(&frame.point,effect_scale*0.016666668f,(effect_scale+effect_scale)*0.016666668f);
            { int r=math_random_int_range(63,127),g=math_random_int_range(47,63),b=math_random_int_range(15,47); u32 x=(u32)g<<8|0x7F000000;
            part_spawn_spark(moby->position,&frame.point,((u32)r<<16|x)|b,0x4F7F4F2F,210000.0f,45,1,*g_spark_texture,-1,0); }
            for(i=5;i>=0;i--) {
                part_spawn_random_direction_effect(&frame.point,effect_scale*0.016666668f,(effect_scale+effect_scale)*0.016666668f);
                part_spawn_random_direction_effect(&frame.velocity,0.0f,effect_scale*0.5f);
                add_vectors(&frame.ground,&frame.velocity,moby->position);
                particle=part_spawn_short_lived(&frame.velocity,&frame.point,127,moby);
                if(particle)*(float *)((u8 *)particle + 0xC)=math_random_float_range(6000.0f,32000.0f)*effect_scale*0.4f;
            }
            for(i=0;i<8;i++) {
                particle=part_spawn_short_lived(moby->position,g_effect_position_params,127,moby);
                if(particle) {
                    ParticleTail *tail=(ParticleTail *)(particle+0x20);
                    if(i==2 && !math_random_int_below(8))*(float *)((u8 *)particle + 0xC)=180000.0f;
                    else *(float *)((u8 *)particle + 0xC)=math_random_float_range(80000.0f,120000.0f);
                    *(float *)((u8 *)particle + 0xC)*=effect_scale;*(short *)((u8 *)particle + 0xA)=2;
                    { int color=0x7F7F7F; float inverse=1.0f/IntToFloat(2); tail->kind=3;tail->color=color;tail->inverse=inverse; }
                }
            }
        } else {
            int count; float particle_size;
            hit=coll_process_hit(moby->position,16,moby->parent,0,hit_radius);
            frame.ground.q=*(VecQuad *)moby->position;
            moby_queue_knockback_for_nodes(moby,&frame.ground,g_hit_l22_moby_list,hit,0,0x8B0007,2,1,g_space_ship_param_z,1.0f,1.0f);
            if(hit)SpawnExplosion(moby->position,0,25,20,1.0f,20.0f,20,20,45,1,1,0,0,0);
            count=50-*(int *)((u8 *)pvars + 0x14);if(count>5)count=5;
            particle_size=effect_scale*105000.0f;
            { int r=math_random_int_range(15,47),g=math_random_int_range(47,63),b=math_random_int_range(63,127);
            u32 x=(u32)g<<8|0x4F000000; SpawnJointFollowParticle(moby,((u32)r<<16|x)|b,count,-1,particle_size); }
            part_spawn_random_direction_effect(&frame.point,effect_scale*0.016666668f,(effect_scale+effect_scale)*0.016666668f);
            { int r=math_random_int_range(15,47),g=math_random_int_range(31,47),b=math_random_int_range(63,127); u32 x=(u32)g<<8|0x7F000000;
            part_spawn_spark(moby->position,&frame.point,((u32)r<<16|x)|b,0x4F1F1F7F,210000.0f,45,1,*g_spark_texture,-1,0); }
        }
    } break;
    default: break;
    }
    if(g_hero_flag_a) {gravity_get_up_direction(moby->position,pvars+0x30,0);vec_negate_and_forward(moby->rot_rows,pvars+0x30,0);}
    *(short *)((u8 *)pvars + 0x2E)=0;
}
