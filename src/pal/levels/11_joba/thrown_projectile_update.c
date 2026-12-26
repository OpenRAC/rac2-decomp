#include "names.h"
/* func_PAL_L11_00439ADC, the PAL copy of func_L11_00434580: the same C, where the spin step 1
 * becomes 1.2f (also the distance test), 0.06666667f becomes 0.080000006f, 1.66666675f becomes
 * 2.0000002f and the particle counts 15, 10, 20 become 12, 8, 17 (the 50 Hz scale of each).
 */
#include "common.h"
#include "structs/moby.h"
#include "pvars/thrown_projectile.h"

typedef int Quadword __attribute__((mode(TI)));
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float vec_distance_xy(void *,void *);
extern void make_hit_descriptor(void *,void *,int,void *,float);
extern int CollLine(void *,void *,int,void *,void *);
extern int flag_is_third_pending_set(void *);
extern void part_l11_spawn_impact_burst_pal(float *,int);
extern void moby_set_flag_bit(void *,int);
extern void DeleteMoby(void *);
extern float math_random_float_range(float,float);
extern int math_random_int_range(int,int);
extern void *part_spawn_ground_effect(void *,int,float,float,unsigned int,int,int,void *,float,int);
extern void gfx_add_draw_callback_third(void *,void *);
extern char g_aim_position[];
extern char g_identity_l11_matrix[16] MACRO_ADDR;
extern unsigned int g_thrown_projectile_spark_color_a __attribute__((sda));
extern unsigned int g_thrown_projectile_spark_color_b __attribute__((sda));
extern unsigned int g_thrown_projectile_spark_color_c __attribute__((sda));
extern unsigned int g_thrown_projectile_spark_color_d __attribute__((sda));
extern void projectile_run_trail_steps(char *);
/* Moves a thrown projectile each frame, spawns its trail, and bursts into pieces when it hits
   something or runs out of time (PAL: 50 Hz timings). */
void thrown_l11_projectile_update_pal(Moby *moby) {
    float velocity[4]; char collision[48]; float pos[4],pos2[4];
    ThrownProjectileVars *vars=moby->pvars;
    float scale=vars->unk_3C;
    float *impact;
    vars->unk_38+=1;
    if (vars->unk_38<25) {
        float size; int sign;
        vars->unk_34+=1.2f;
        vec_scale_to_length(&vars->unk_10,vars->unk_20,vars->unk_34);
        vec_scale_to_length(velocity,vars->unk_20,0.080000006f);
        make_hit_descriptor(collision,moby,0x10001,velocity,scale);
        *(unsigned short *)(collision+0x1A)=(u16)moby->oclass;
        FastVecAdd(&vars->unk_10,vars,&vars->unk_10);
        if(CollLine(vars,&vars->unk_10,0,moby,collision)) {
            impact=(float *)g_aim_position;
            *(Quadword *)&vars->unk_10=*(Quadword *)impact;
            if(!flag_is_third_pending_set(moby)) {
                part_l11_spawn_impact_burst_pal(impact,6);
                moby_set_flag_bit(moby,1);
            }
            DeleteMoby(moby); return;
        }
        size=math_random_float_range(1,4);
        sign=math_random_int_range(25,35); if(!sign) sign--;
        qcopy(pos,&vars->unk_10); pos[2]-=0.1f;
        part_spawn_ground_effect(pos,12,size*0.3f,size,g_thrown_projectile_spark_color_a,0,sign,g_identity_l11_matrix,0.0f,0);
        sign = -sign;
        part_spawn_ground_effect(vars,8,size*0.3f,size,g_thrown_projectile_spark_color_b,0,sign,g_identity_l11_matrix,0.0f,0);
        part_spawn_ground_effect(vars,8,size*0.04f,size*0.4f,g_thrown_projectile_spark_color_c,1,-sign,g_identity_l11_matrix,0.0f,0);
        gfx_add_draw_callback_third(projectile_run_trail_steps,moby);
        return;
    } else if (vars->unk_38>=25 && vars->unk_38<34) {
        if(vec_distance_xy(vars,&vars->unk_10)>1.2f) {
            float size; int sign;
            vars->unk_34+=1.2f;
            vec_scale_to_length(&vars->unk_10,vars->unk_20,vars->unk_34);
            vec_scale_to_length(velocity,vars->unk_20,0.080000006f);
            make_hit_descriptor(collision,moby,0x10001,velocity,scale);
            *(unsigned short *)(collision+0x1A)=(u16)moby->oclass;
            FastVecAdd(&vars->unk_10,vars,&vars->unk_10);
            if(CollLine(vars,&vars->unk_10,0,moby,collision)) {
                impact=(float *)g_aim_position;
            *(Quadword *)&vars->unk_10=*(Quadword *)impact;
                if(!flag_is_third_pending_set(moby)) {
                    part_l11_spawn_impact_burst_pal(impact,3);
                    moby_set_flag_bit(moby,1);
                }
                DeleteMoby(moby); return;
            }
            vec_scale_to_length(pos,vars->unk_20,2.0000002f);
            FastVecAdd(vars,vars,pos);
            size=math_random_float_range(1,4);
            sign=math_random_int_range(25,35); if(!sign) sign--;
            qcopy(pos2,&vars->unk_10); pos2[2]-=0.1f;
            part_spawn_ground_effect(pos2,12,size*0.3f,size,g_thrown_projectile_spark_color_a,0,sign,g_identity_l11_matrix,0.0f,0);
            part_spawn_ground_effect(pos2,17,size*0.4f,size*0.2f,g_thrown_projectile_spark_color_d,1,-sign,g_identity_l11_matrix,0.0f,0);
            gfx_add_draw_callback_third(projectile_run_trail_steps,moby);
            return;

        }
        return;
    }
    DeleteMoby(moby);
}
