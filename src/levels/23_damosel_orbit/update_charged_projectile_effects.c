#include "common.h"
typedef union { unsigned int q __attribute__((mode(TI))); struct { float x,y,z,w; } f; } V413;
typedef struct {
    V413 velocity;
    int charge, age;
    char pad18[0x14];
    short light, triggered;
    V413 orientation;
    short kind, pad42;
    int override;
    char pad48[8];
    V413 direction;
} State413;
typedef struct { float inner, outer; char pad[8]; V413 position; } Light413;
typedef struct { char pad[0x98]; float angle; char gap[0x21F4]; int owner; char gap2[0x20]; unsigned char mode; } Player413;
extern Player413 g_hero_state;
extern int g_hero_charged_shot_moby __attribute__((sda)), g_enemy_charged_shot_moby __attribute__((sda));
extern int g_hero_charge_sound_handle __attribute__((sda)), g_enemy_charge_sound_handle __attribute__((sda));
extern float g_effect_factor_default __attribute__((sda)), g_effect_factor_alt __attribute__((sda));
extern int g_hero_special_mode MACRO_ADDR;
typedef struct { int enabled; unsigned int color; unsigned long long counter; } ChargeFx413;
extern ChargeFx413 g_screen_effect[] __attribute__((sda));
extern int g_charged_shot_flag;
extern int g_frame_l23_counter;
extern float g_mothership_knockback_scale;
extern char g_hit_l23_moby_list[];
/* sda: one la macro per use, so its address is not kept across the loop. */
extern char g_zero_l23_vec[] __attribute__((sda));
/* Unsized view: read through a separate lui rather than the small-data lw macro. */
extern unsigned char *g_spark_color_ptr[];
extern Light413 g_light_effect_table[];
extern float IntToFloat(int), math_random_float_range(float,float), math_fast_sin_or_cos_a(float), math_fast_sin_or_cos_b(float);
extern int FloatToInt(float), math_random_int_range(int,int), math_random_int_below(int);
extern void vec_scale_to_length(void*,void*,float), add_vectors(void*,void*,void*);
extern void part_spawn_homing_trail(int,void*,void*);
extern void part_spawn_glow_record(void*,int,int,int,int,float,float);
extern short gfx_add_point_light(void*,int,float,float);
extern int snd_start_in_slot(int,int,int);
extern void snd_stop_voice(int), gfx_free_point_light(int), moby_mark_spawned(int);
extern void FastVecScale(void*,void*,float),cam_compute_view_direction(void*,void*,int),vec_negate_and_forward(void*,void*,int);
extern void FastVecCross(void*,void*,void*),quaternion_to_rotation_basis(void*,void*),multiply_matrix3x3(void*,void*,void*);
extern float FastVecLength(void*),square_root(float);
extern int coll_process_hit(void*,int,void*,int,float);
extern void moby_queue_knockback_for_nodes(void*,void*,void*,int,int,int,int,int,float,float,float);
extern char *SpawnExplosion(void*,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_random_direction_effect(void*,float,float);
extern void *SpawnJointFollowParticle(void*,int,int,int,float);
extern void *part_spawn_spark(void*,void*,int,int,int,int,int,int,int,float);
extern char *part_spawn_short_lived(void*,void*,int,void*);

/* Per-frame update of a charged shot. While charging it gathers sparks and light, then it
   flies forward, hurts what it touches, and disappears at the edge of the level. */
void UpdateChargedProjectileEffects(unsigned char *moby)
{
    struct { V413 velocity, random, position, scaled, matrix[3], rotation, normalized, temp; } frame;
    State413 *pvars;
    int *shot_slot = &g_enemy_charged_shot_moby;
    int i, j, hit, color;
    float radius, spread, fade, turn_rate;
    char *particle, *sub;
    if (*(int *)(moby+0xB8) == g_hero_state.owner) shot_slot=&g_hero_charged_shot_moby;
    pvars = *(State413 **)(moby+0x68);
    switch (moby[0x20]) {
    case 0: {
        float charge;
        if (pvars->triggered && (g_hero_state.mode==2 || !pvars->kind)) {
            if (!pvars->charge && shot_slot==&g_enemy_charged_shot_moby) {
                g_screen_effect[0].enabled=1;
                g_screen_effect[0].color=0xFFFF00;
            }
            charge=IntToFloat(++pvars->charge)*0.033333335f;
            if (charge>1.0f) charge=1.0f;
            charge *= charge * (pvars->kind ? 10.0f : 5.0f);
            for (j=0;j<FloatToInt(charge);j++) {
                int loop_r,loop_g,loop_b;
                frame.random.q=0;
                frame.random.f.x=math_random_float_range(-1.0f,1.0f);
                frame.random.f.y=math_random_float_range(-1.0f,1.0f);
                frame.random.f.z=math_random_float_range(-1.0f,1.0f);
                frame.velocity.q=frame.random.q;
                if (pvars->kind) { loop_r=0x4F;loop_g=0xAF;loop_b=0xFF; }
                else { loop_r=0x6F;loop_g=0x1F;loop_b=0xF; }
                loop_g=math_random_int_range(loop_r,loop_g);
                loop_b=math_random_int_range(loop_r,loop_b);
                if (loop_b>255) loop_b=255;
                if (loop_g>255) loop_g=255;
                vec_scale_to_length(&frame.velocity,&frame.velocity,math_random_float_range(15.0f,30.0f));
                add_vectors(&frame.random,&frame.velocity,moby+0x10);
                {
                    int high=(loop_g<<8)|0x7F000000;
                    part_spawn_homing_trail((loop_b<<16)|high|loop_r,&frame.velocity,moby);
                }
            }
            if (pvars->charge<50) {
                int alpha=g_screen_effect[0].color>>24;
                if (!g_screen_effect[0].counter && alpha==255) alpha=37;
                if (alpha<36) alpha++; else alpha=37;
                g_screen_effect[0].counter=0x1F00000042ULL;
                g_screen_effect[0].color=(g_screen_effect[0].color&0xFFFF00)|(alpha<<24);
            } else g_screen_effect[0].color |= 0xFF000000;
            if (pvars->light != -1) {
                float light_charge;
                float inner, outer;
                g_light_effect_table[pvars->light].position.f.x=*(float *)(moby+0x10);
                g_light_effect_table[pvars->light].position.f.y=*(float *)(moby+0x14);
                g_light_effect_table[pvars->light].position.f.z=*(float *)(moby+0x18);
                { int n=pvars->charge;
                if (n>50) n=50;
                if (n<0) n=0;
                g_light_effect_table[pvars->light].position.f.w=IntToFloat(n)*0.14f; }
                light_charge=IntToFloat(pvars->charge)*0.033333335f;
                if (light_charge>1) light_charge=1;
                part_spawn_glow_record(&g_light_effect_table[pvars->light].position,
                    math_random_int_range(15,47)&255,math_random_int_range(47,63)&255,math_random_int_range(63,127)&255,20,light_charge*840000.0f,0.0f);
                g_light_effect_table[pvars->light].inner=math_random_float_range(g_light_effect_table[pvars->light].inner*0.8f,
                    (g_light_effect_table[pvars->light].position.f.w+g_light_effect_table[pvars->light].position.f.w)*0.14285715f);
                outer=g_light_effect_table[pvars->light].outer*0.8f;
                inner=g_light_effect_table[pvars->light].inner;
                g_light_effect_table[pvars->light].outer=math_random_float_range(inner < outer ? inner : outer,inner);
            } else if (!(g_frame_l23_counter&3)) {
                pvars->light=gfx_add_point_light(moby+0x10,0,0.0f,0.0f);
            }
        } else {
            g_charged_shot_flag=0;
            g_screen_effect[0].enabled=0;
            pvars->charge=0;
            snd_start_in_slot(22,0,0);
            if (pvars->kind) {
                if (g_hero_charge_sound_handle != -1) {
                    snd_stop_voice(g_hero_charge_sound_handle);
                    g_hero_charge_sound_handle=snd_start_in_slot(21,0,0);
                }
            } else if (g_enemy_charge_sound_handle != -1) {
                snd_stop_voice(g_enemy_charge_sound_handle);
                g_enemy_charge_sound_handle=snd_start_in_slot(21,0,0);
            }
            if (!g_hero_special_mode) {
                pvars->velocity.f.x=math_fast_sin_or_cos_a(g_hero_state.angle)*0.6666667f;
                pvars->velocity.f.y=math_fast_sin_or_cos_b(g_hero_state.angle)*0.6666667f;
                pvars->velocity.f.z=0;
                moby[0x20]=1;
                pvars->age=0;
            } else {
                FastVecScale(pvars,moby+0xC0,2.0f);
                moby[0x20]=1;
                pvars->age=0;
            }
        }
    break;
    }
    case 1: {
        float extra = 3.5f;
        radius=IntToFloat(pvars->age)*0.33333334f+1.3f;
        ++pvars->age;
        cam_compute_view_direction(moby+0x10,&frame.position,1);
        spread=radius+extra;
        if (pvars->kind) vec_scale_to_length(&frame.scaled,moby+0xC0,2.0f);
        else vec_scale_to_length(&frame.scaled,moby+0xC0,extra);
        vec_scale_to_length(&frame.normalized,&frame.position,1.0f);
        FastVecCross(&frame.rotation,moby+0xE0,&frame.normalized);
        if (pvars->kind) turn_rate=g_effect_factor_alt; else turn_rate=g_effect_factor_default;
        FastVecScale(&frame.rotation,&frame.rotation,turn_rate);
        fade=FastVecLength(&frame.rotation);
        frame.rotation.f.w=-square_root(1.0f-fade*fade);
        quaternion_to_rotation_basis(&frame.rotation,frame.matrix);
        multiply_matrix3x3(moby+0xC0,frame.matrix,moby+0xC0);
        if (pvars->override) {
            if (pvars->kind) FastVecScale(&frame.scaled,&pvars->direction,0.6666667f);
            else FastVecScale(&frame.scaled,&pvars->direction,1.0f);
            vec_scale_to_length(&frame.temp,&frame.scaled,1.0f);
            qcopy(moby+0xC0, &frame.temp);
        }
        pvars->velocity.q=frame.scaled.q;
        if (pvars->light!=-1) {
            Light413 *lights = g_light_effect_table;
            lights[pvars->light].position.f.w *= 0.39999998f;
            if (lights[pvars->light].position.f.w<0.0001f) {
                gfx_free_point_light(pvars->light);
                pvars->light=-1;
            }
        }
        if (pvars->age>=51 || g_hero_state.mode!=2) {
            if (*(int *)(moby+0xB8)==g_hero_state.owner) {
                if(g_hero_charge_sound_handle!=-1) {snd_stop_voice(g_hero_charge_sound_handle);g_hero_charge_sound_handle=-1;}
            } else if(g_enemy_charge_sound_handle!=-1) {snd_stop_voice(g_enemy_charge_sound_handle);g_enemy_charge_sound_handle=-1;}
            moby_mark_spawned(*shot_slot);
            *shot_slot=0;
            return;
        } else {
            add_vectors(&frame.position,moby+0x10,pvars);
            if (*(float *)(moby+0x10)<2 || *(float *)(moby+0x10)>1021 ||
                *(float *)(moby+0x14)<2 || *(float *)(moby+0x14)>1021 ||
                *(float *)(moby+0x18)<2 || *(float *)(moby+0x18)>1021) {
                if (*(int *)(moby+0xB8)==g_hero_state.owner) {
                    if(g_hero_charge_sound_handle!=-1) {snd_stop_voice(g_hero_charge_sound_handle);g_hero_charge_sound_handle=-1;}
                } else if(g_enemy_charge_sound_handle!=-1) {snd_stop_voice(g_enemy_charge_sound_handle);g_enemy_charge_sound_handle=-1;}
                moby_mark_spawned(*shot_slot);
                *shot_slot=0;
                return;
            } else if (pvars->kind) {
                hit=coll_process_hit(moby+0x10,16,moby,0,radius);
                frame.position.q=((V413 *)(moby+0x10))->q;
                moby_queue_knockback_for_nodes(moby,&frame.position,g_hit_l23_moby_list,hit,0,0x8B0000,2,1,g_mothership_knockback_scale,1.0f,1.0f);
                if (hit) SpawnExplosion(moby+0x10,0,25,20,20,20,45,1,1,0,0,0,1.0f,20.0f);
                {
                /* Block scopes keep these local to one basic block, as retail allocates them. */
                float effect=spread*105000.0f, diameter;
                int count=50-pvars->age;
                if(count>5) count=5;
                diameter=spread+spread;
                {
                int b=math_random_int_range(63,127);
                int g=math_random_int_range(47,63);
                int r=math_random_int_range(15,47);
                int high=(g<<8)|0x4F000000;
                SpawnJointFollowParticle(moby,(b<<16)|high|r,count,-1,effect);
                }
                part_spawn_random_direction_effect(&frame.velocity,spread*0.016666668f,diameter*0.016666668f);
                {
                int b=math_random_int_range(63,127);
                int g=math_random_int_range(47,63);
                int r=math_random_int_range(15,47);
                int high=(g<<8)|0x7F000000;
                part_spawn_spark(moby+0x10,&frame.velocity,(b<<16)|high|r,0x4F7F4F2F,45,1,*g_spark_color_ptr[0],-1,0,210000.0f);
                }
                }
                i=5;
                do {
                    part_spawn_random_direction_effect(&frame.velocity,spread*0.016666668f,(spread+spread)*0.016666668f);
                    part_spawn_random_direction_effect(&frame.random,0.0f,spread*0.5f);
                    add_vectors(&frame.position,&frame.random,moby+0x10);
                    particle=part_spawn_short_lived(&frame.random,&frame.velocity,127,moby);
                    /* reorg merges the two decrements into the test's delay slot. */
                    if(particle) {
                        *(float *)(particle+12)=math_random_float_range(6000,32000)*spread*0.4f;
                        --i;
                    } else --i;
                } while(i>=0);
                for(i=0;i<8;i++) {
                    particle=part_spawn_short_lived(moby+0x10,g_zero_l23_vec,127,moby);
                    if(particle) {
                        sub=particle+0x20;
                        if(i==2 && !math_random_int_below(8)) *(float *)(particle+12)=180000;
                        else *(float *)(particle+12)=math_random_float_range(80000,120000);
                        *(short *)(particle+10)=2;
                        *(float *)(particle+12)*=spread;
                        fade=IntToFloat(2);
                        color=0x7F7F7F;
                        *(short *)(sub+0x16)=3;
                        *(int *)(sub+0x18)=color;
                        *(float *)(sub+0x10)=1.0f/fade;
                    }
                }
            } else {
                hit=coll_process_hit(moby+0x10,16,*(void **)(moby+0xB8),0,radius);
                frame.position.q=((V413 *)(moby+0x10))->q;
                moby_queue_knockback_for_nodes(moby,&frame.position,g_hit_l23_moby_list,hit,0,0x8B0007,2,1,g_mothership_knockback_scale,1,1);
                if(hit) SpawnExplosion(moby+0x10,0,25,20,20,20,45,1,1,0,0,0,1,20);
                {
                float effect=spread*105000.0f;
                int count=50-pvars->age;
                if(count>5)count=5;
                {
                int r=math_random_int_range(15,47);
                int g=math_random_int_range(47,63);
                int b=math_random_int_range(63,127);
                int high=(g<<8)|0x4F000000;
                SpawnJointFollowParticle(moby,(r<<16)|high|b,count,-1,effect);
                }
                }
                part_spawn_random_direction_effect(&frame.velocity,spread*0.016666668f,(spread+spread)*0.016666668f);
                {
                int r=math_random_int_range(15,47);
                int g=math_random_int_range(31,47);
                int b=math_random_int_range(63,127);
                int high=(g<<8)|0x7F000000;
                part_spawn_spark(moby+0x10,&frame.velocity,(r<<16)|high|b,0x4F1F1F7F,45,1,*g_spark_color_ptr[0],-1,0,210000);
                }
            }
        }
    }
    }
    if(g_hero_special_mode) {
        cam_compute_view_direction(moby+0x10,&pvars->orientation,0);
        vec_negate_and_forward(moby+0xC0,&pvars->orientation,0);
    }
    pvars->triggered=0;
}
