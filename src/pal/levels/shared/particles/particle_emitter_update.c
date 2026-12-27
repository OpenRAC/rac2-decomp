#include "names.h"
#include "structs/cuboid.h"
/* particle_emitter_update_l04_pal, the PAL copy of particle_emitter_update_l04: the same C, where 0.00416667f becomes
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
#include "game/render.h"
#include "game/hero.h"
#include "pvars/particle_emitter.h"
#include "structs/particles/fading_puff.h"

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
extern char *SpawnSpinningSparkParticle_pal(float,void *,int,float,void *,float,int,float,int);
extern void DrawEmitterParticles_pal(void *);
typedef struct { short first,count; int matrix; char pad08[0x40]; float radius; } EmitterView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} ParticleEmitterUpdateData;

/* Runs a particle emitter: sets up its particles on the first update, then spawns sparks near the player and registers the render callback (PAL: 50 Hz timings). */
void particle_emitter_update_l04_pal(Moby *moby)
{
    Vec4 bound, velocity, position;
    ParticleEmitterVars *emitter = moby->pvars;
    Cuboid *box;
    int i,end,color,spin_speed;
    float size,link_radius;
    ParticleEmitterUpdateData *data;
    Particle *particle;
    FadingPuff *puff;

    switch (moby->state) {
    case 0:
        moby->state=1; moby->update_dist=255;
        if (((EmitterView *)emitter)->matrix==-1) { DeleteMoby(moby); return; }
        ((EmitterView *)emitter)->radius=FastVecLength(g_cuboids_l04[((EmitterView *)emitter)->matrix].axes[1]);
        link_radius=FastVecLength(&g_cuboids_l04[((EmitterView *)emitter)->matrix]);
        if (((EmitterView *)emitter)->radius<link_radius) ((EmitterView *)emitter)->radius=link_radius;
        *(float *)(((u8 *)emitter) + 0x44)=emitter->simple_count ? ((EmitterView *)emitter)->radius : 3.0f;
        emitter->unk_50=FastVecLength(g_cuboids_l04[((EmitterView *)emitter)->matrix].axes[2])*0.5f;
        emitter->first=math_add_to_running_total(emitter->count+emitter->simple_count);
        end=emitter->first+emitter->count;
        for(i=emitter->first;i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_from_ranges(moby,i);
            g_particle_fade_in_timers[i]=0;
        }
        { int start=end; end+=emitter->simple_count;
        for(i=start;i<end;i++) {
            g_particle_mirror_flags[i]=math_random_int_below(2);
            g_particle_positions[i].f[3]=1.0f;
            part_init_simple(moby,i);
        }
        }
        g_cuboids_l04[((EmitterView *)emitter)->matrix].position[3]=1.0f;
        emitter->color=(emitter->blue<<16)|(emitter->green<<8)|emitter->unk_3C;
        break;
    case 1: {
        int j;
        box=&g_cuboids_l04[((EmitterView *)emitter)->matrix];
        qcopy(&bound,box->position);
        bound.f[2]+=9.0f; bound.f[3]=10.0f;
        if (fast_bsphere_check(&bound,g_spark_bound_radius)<0) return;
        if (emitter->makes_sparks && vec_distance_xy((char *)g_camera_l04.pos,moby->position)<128.0f) {
            for(j=0;j<g_spark_particle_count;j++) {
                velocity.f[0]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[1]=math_random_signed_float_range(0.0f,1.0f);
                velocity.f[2]=1.0f; velocity.f[3]=1.0f;
                transform_vector(&position,&velocity,box);
                position.f[2]+=0.5f;
                velocity.f[0]=math_random_signed_float_range(0.0f,PAL_SPEED(PER_SEC_SQ(15)));
                velocity.f[1]=math_random_signed_float_range(0.0f,PAL_SPEED(PER_SEC_SQ(15)));
                velocity.f[2]=emitter->spark_speed*PAL_SPEED(PER_SEC(1));
                size=math_random_float_range(emitter->spark_size_min,emitter->spark_size_max);
                color=(math_random_int_range(emitter->spark_alpha_min,emitter->spark_alpha_max)<<24)|g_spark_color_rgb;
                spin_speed=math_random_int_range(g_spark_spin_speed_min,g_spark_spin_speed_max);
                particle=SpawnSpinningSparkParticle_pal(g_spark_particle_param_a,&position,spin_speed,1.0f,&velocity,g_spark_particle_param_b,color,size,0);
                if (particle) {
                    data=particle->data;
                    particle->timer=PAL_FRAMES(math_random_int_range(emitter->spark_life_min,emitter->spark_life_max));
                    data->unk_04=3; data->unk_0A=color>>24; data->unk_0B=particle->timer;
                    if(math_random_int_below(2)) particle->blend=PARTICLE_BLENDS;
                }
            }
        }
        gfx_register_overlay_draw_callback(DrawEmitterParticles_pal, moby);
        break;
    }
    }
}
