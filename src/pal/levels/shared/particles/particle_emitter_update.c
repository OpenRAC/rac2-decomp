#include "names.h"
#include "structs/cuboid.h"
/* particle_l04_emitter_update_pal, the PAL copy of particle_l04_emitter_update: the same C, where 0.00416667f becomes
 * 0.005f, 0.0166667f becomes 0.02f, and the random value stored at particle+0xA is scaled to 50 Hz. */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/particle_emitter.h"

/* Initializes an emitter and its two slot ranges, then spawns nearby particles
 * and registers its render callback on subsequent updates. */
extern Cuboid *g_cuboids_l04;
extern Vec4 g_particle_positions[];
extern u8 g_particle_mirror_flags[];
extern s16 g_particle_fade_in_timers[];
extern float g_spark_bound_radius __attribute__((sda));
extern int g_spark_particle_count __attribute__((sda));
extern int g_spark_spin_speed_min __attribute__((sda));
extern int g_spark_spin_speed_max __attribute__((sda));
extern int g_spark_color_rgb __attribute__((sda));
extern float g_spark_particle_param_a __attribute__((sda));
extern float g_spark_particle_param_b __attribute__((sda));
extern CameraSystem g_camera_l04;
extern char *part_spawn_spinning_spark_pal(float,void *,int,float,void *,float,int,float,int);
extern void ref_PAL_L04_003C7130_00(void *,void *);
extern void particle_l04_emitter_draw_pal(void *);
extern void part_init_from_ranges(void *,int);
extern void part_init_simple(void *,int);
extern u32 math_add_to_running_total(u32);
typedef struct { short first,count; int matrix; char pad08[0x40]; float radius; } EmitterView;
/* Runs a particle emitter: sets up its particles on the first update, then spawns sparks near the player and registers the render callback (PAL: 50 Hz timings). */
void particle_l04_emitter_update_pal(Moby *moby) {
    Vec4 bound, velocity, position;
    ParticleEmitterVars *vars = moby->pvars;
    Cuboid *matrix;
    int i,end,color,kind;
    float size,link_radius;
    char *data;
    Particle *particle;
    switch (moby->state) {
    case 0:
        moby->state=1; moby->update_dist=255;
        if (((EmitterView *)vars)->matrix==-1) { DeleteMoby(moby); return; }
        ((EmitterView *)vars)->radius=FastVecLength(g_cuboids_l04[((EmitterView *)vars)->matrix].axes[1]);
        link_radius=FastVecLength(&g_cuboids_l04[((EmitterView *)vars)->matrix]);
        if (((EmitterView *)vars)->radius<link_radius) ((EmitterView *)vars)->radius=link_radius;
        *(float *)(((u8 *)vars) + 0x44)=vars->simple_count ? ((EmitterView *)vars)->radius : 3.0f;
        vars->unk_50=FastVecLength(g_cuboids_l04[((EmitterView *)vars)->matrix].axes[2])*0.5f;
        vars->first=math_add_to_running_total(vars->count+vars->simple_count);
        end=vars->first+vars->count;
        for(i=vars->first;i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_from_ranges(moby,i);
            g_particle_fade_in_timers[i]=0;
        }
        { int start=end; end+=vars->simple_count;
        for(i=start;i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_simple(moby,i);
        }
        }
        g_cuboids_l04[((EmitterView *)vars)->matrix].position[3]=1.0f;
        vars->color=(vars->blue<<16)|(vars->green<<8)|vars->unk_3C;
        break;
    case 1: {
        int j;
        matrix=&g_cuboids_l04[((EmitterView *)vars)->matrix];
        qcopy(&bound,matrix->position);
        bound.f[2]+=9.0f; bound.f[3]=10.0f;
        if (fast_bsphere_check(&bound,g_spark_bound_radius)<0) return;
        if (vars->makes_sparks && vec_distance_xy((char *)g_camera_l04.pos,moby->position)<128.0f) {
            for(j=0;j<g_spark_particle_count;j++) {
                velocity.f[0]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[1]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[2]=1.0f; velocity.f[3]=1.0f;
                transform_vector(&position,&velocity,matrix);
                position.f[2]+=0.5f;
                velocity.f[0]=math_random_signed_float_range(0.0f,PAL_SPEED(PER_SEC_SQ(15)));
                velocity.f[1]=math_random_signed_float_range(0.0f,PAL_SPEED(PER_SEC_SQ(15)));
                velocity.f[2]=vars->spark_speed*PAL_SPEED(PER_SEC(1));
                size=math_random_float_range(vars->spark_size_min,vars->spark_size_max);
                color=(math_random_int_range(vars->spark_alpha_min,vars->spark_alpha_max)<<24)|g_spark_color_rgb;
                kind=math_random_int_range(g_spark_spin_speed_min,g_spark_spin_speed_max);
                particle=part_spawn_spinning_spark_pal(g_spark_particle_param_a,&position,kind,1.0f,&velocity,g_spark_particle_param_b,color,size,0);
                if (particle) {
                    data=particle->data;
                    particle->timer=PAL_FRAMES(math_random_int_range(vars->spark_life_min,vars->spark_life_max));
                    *(s32 *)((u8 *)data + 4)=3; *(u8 *)((u8 *)data + 0xA)=color>>24; *(u8 *)((u8 *)data + 0xB)=*(u8 *)((u8 *)particle + 0xA);
                    if(math_random_int_below(2)) particle->blend=0x44;
                }
            }
        }
        ref_PAL_L04_003C7130_00(particle_l04_emitter_draw_pal,moby);
        break;
    }
    }
}
