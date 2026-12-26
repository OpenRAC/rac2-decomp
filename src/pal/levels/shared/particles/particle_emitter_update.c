/* func_PAL_L04_003C7130, the PAL copy of func_L04_003C3BA0: the same C, where 0.00416667f becomes
 * 0.005f, 0.0166667f becomes 0.02f, and the random value stored at particle+0xA is scaled to 50 Hz. */
#include "common.h"
#include "structs/moby.h"

/* Initializes an emitter and its two slot ranges, then spawns nearby particles
 * and registers its render callback on subsequent updates. */
typedef unsigned int EQ __attribute__((mode(TI)));
typedef union { EQ q; float f[4]; } EVec;
#define EB(p,o) (*(u8 *)((char *)(p)+(o)))
#define EH(p,o) (*(s16 *)((char *)(p)+(o)))
#define EI(p,o) (*(s32 *)((char *)(p)+(o)))
#define EF(p,o) (*(float *)((char *)(p)+(o)))
extern char *g_linked_record_table;
extern EVec g_particle_positions[];
extern u8 g_particle_mirror_flags[];
extern s16 g_particle_fade_in_timers[];
extern float g_spark_bound_radius __attribute__((sda));
extern int g_spark_particle_count __attribute__((sda));
extern int g_spark_spin_speed_min __attribute__((sda));
extern int g_spark_spin_speed_max __attribute__((sda));
extern int g_spark_color_rgb __attribute__((sda));
extern float g_spark_particle_param_a __attribute__((sda));
extern float g_spark_particle_param_b __attribute__((sda));
extern char g_camera_l04_position[];
extern float FastVecLength(void *);
extern int fast_bsphere_check(void *,float);
extern float vec_distance_xy(void *,void *);
extern void DeleteMoby(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float);
extern float math_random_signed_float_range(float,float);
extern void transform_vector(void *,void *,void *);
extern char *part_spawn_spinning_spark_pal(float,void *,int,float,void *,float,int,float,int);
extern void ref_PAL_L04_003C7130_00(void *,void *);
extern void particle_l04_emitter_draw_pal(void *);
extern void part_init_from_ranges(void *,int);
extern void part_init_simple(void *,int);
extern u32 math_add_to_running_total(u32);
typedef struct { short first,count; int matrix; char pad08[0x40]; float radius; } EmitterView;
/* Runs a particle emitter: sets up its particles on the first update, then spawns sparks near the player and registers the render callback (PAL: 50 Hz timings). */
void particle_l04_emitter_update_pal(Moby *moby) {
    EVec bound, velocity, position;
    char *vars = moby->pvars, *matrix;
    int i,end,color,kind;
    float size,link_radius;
    char *particle,*data;
    switch (EB(moby,0x20)) {
    case 0:
        EB(moby,0x20)=1; EB(moby,0x30)=255;
        if (((EmitterView *)vars)->matrix==-1) { DeleteMoby(moby); return; }
        ((EmitterView *)vars)->radius=FastVecLength(g_linked_record_table+((EmitterView *)vars)->matrix*128+0x10);
        link_radius=FastVecLength(g_linked_record_table+((EmitterView *)vars)->matrix*128);
        if (((EmitterView *)vars)->radius<link_radius) ((EmitterView *)vars)->radius=link_radius;
        EF(vars,0x44)=EH(vars,0x40) ? ((EmitterView *)vars)->radius : 3.0f;
        EF(vars,0x50)=FastVecLength(g_linked_record_table+((EmitterView *)vars)->matrix*128+0x20)*0.5f;
        EH(vars,0)=math_add_to_running_total(EH(vars,2)+EH(vars,0x40));
        end=EH(vars,0)+EH(vars,2);
        for(i=EH(vars,0);i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_from_ranges(moby,i);
            g_particle_fade_in_timers[i]=0;
        }
        { int start=end; end+=EH(vars,0x40);
        for(i=start;i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_simple(moby,i);
        }
        }
        EF(g_linked_record_table+((EmitterView *)vars)->matrix*128,0x3C)=1.0f;
        EI(vars,0x38)=(EB(vars,0x3E)<<16)|(EB(vars,0x3D)<<8)|EB(vars,0x3C);
        break;
    case 1: {
        int j;
        matrix=g_linked_record_table+((EmitterView *)vars)->matrix*128;
        qcopy(&bound,matrix+0x30);
        bound.f[2]+=9.0f; bound.f[3]=10.0f;
        if (fast_bsphere_check(&bound,g_spark_bound_radius)<0) return;
        if (EH(vars,0x42) && vec_distance_xy(g_camera_l04_position,moby->position)<128.0f) {
            for(j=0;j<g_spark_particle_count;j++) {
                velocity.f[0]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[1]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[2]=1.0f; velocity.f[3]=1.0f;
                transform_vector(&position,&velocity,matrix);
                position.f[2]+=0.5f;
                velocity.f[0]=math_random_signed_float_range(0.0f,0.0050000004f);
                velocity.f[1]=math_random_signed_float_range(0.0f,0.0050000004f);
                velocity.f[2]=EF(vars,0x20)*0.020000001f;
                size=math_random_float_range(EF(vars,0x24),EF(vars,0x28));
                color=(math_random_int_range(EH(vars,0x2C),EH(vars,0x2E))<<24)|g_spark_color_rgb;
                kind=math_random_int_range(g_spark_spin_speed_min,g_spark_spin_speed_max);
                particle=part_spawn_spinning_spark_pal(g_spark_particle_param_a,&position,kind,1.0f,&velocity,g_spark_particle_param_b,color,size,0);
                if (particle) {
                    data=particle+0x20;
                    EH(particle,0xA)=((s32)math_random_int_range(EI(vars,0x30),EI(vars,0x34)) * 5 + 2) / 6;
                    EI(data,4)=3; EB(data,0xA)=color>>24; EB(data,0xB)=EB(particle,0xA);
                    if(math_random_int_below(2)) EB(particle,3)=0x44;
                }
            }
        }
        ref_PAL_L04_003C7130_00(particle_l04_emitter_draw_pal,moby);
        break;
    }
    }
}
