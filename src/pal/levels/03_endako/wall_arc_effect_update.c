#include "common.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/wall_arc.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_arc_effect_count;
extern int g_wall_arc_flag_bit __attribute__((sda));
extern float g_wall_arc_piece_lifetimes[8] SDATA(D_L03_001B1AF0) __attribute__((sda)), g_wall_arc_piece_spin[2] SDATA(D_L03_001B1AE8) __attribute__((sda)), g_wall_arc_piece_speeds[2] SDATA(D_L03_001B1AE0) __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *,void *,void *,void *,int,int,int,int,int,u8,void *);
extern char *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void part_spawn_particle_burst_l03_pal(void *,void *,void *,void *,void *,int,int);
extern u8 *moby_create_configured(void *,void *,int,void *,int,int);
extern void part_spawn_glow_fade_effects_pal(void *,void *,int,int,float,float,float,float,void *,int,int);

/* Wall arc effect: spawns the arcs, waits for the owned effect to finish, then explodes into pieces (PAL). */
void wall_arc_effect_update_pal(Moby *moby) {
    WallArcVars *vars=moby->pvars;
    Vec4 p,a,b,burst_offset_min,burst_offset_max,burst_velocity_min,burst_velocity_max;
    switch(moby->state) {
    case 0:
        if(!vars->is_quiet) {
            vec_local_offset_to_world(moby,&a,12,-10,20);
            vec_local_offset_to_world(moby,&b,12,-25,20);
            a.f[3]=0.5f; b.f[3]=1.5f;
            moby_create_configured(&a,&b,0x50285050,moby,5,vars->has_light!=0);
            vec_local_offset_to_world(moby,&a,-12,-10,20);
            vec_local_offset_to_world(moby,&b,-12,-25,20);
            moby_create_configured(&a,&b,0x50285050,moby,5,vars->has_light!=0);
        }
        if(vars->unbreakable) g_arc_effect_count--;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(moby_get_hit(moby,0x4010000,0) && !vars->unbreakable) {
            g_arc_effect_count--; moby_set_state(moby,2,-1);
        }
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(moby,g_wall_arc_piece_lifetimes,g_wall_arc_piece_spin,g_wall_arc_piece_speeds,63,0,g_wall_arc_flag_bit,0,65535,255,0);
        vec_local_offset_to_world(moby,&p,0,0,0);
        SpawnExplosion_pal(moby->position,0,25,20,20,20,45,1,0.75f,20,1,1,0,0);
        PlayMobySound(0,0,moby);
        moby_compute_local_point(moby,&a,moby->scale*12,moby->scale*-15,moby->scale*20);
        b.f[0]=0; b.f[1]=-0.060000002f; b.f[2]=0;
        matrix_mul_vec3(&b,&b,moby->rot_rows);
        part_spawn_glow_fade_effects_pal(moby,&a,2,1,0.15f,2,0.5f,1,&b,0x50404040,0);
        moby_compute_local_point(moby,&a,moby->scale*-12,moby->scale*-15,moby->scale*20);
        part_spawn_glow_fade_effects_pal(moby,&a,2,1,0.15f,2,0.5f,1,&b,0x50404040,0);
        burst_offset_min.q=0; burst_offset_max.q=0; burst_velocity_min.q=0; burst_velocity_max.q=0;
        burst_offset_min.f[0]=12; burst_offset_min.f[1]=-12; burst_offset_min.f[2]=20;
        burst_offset_max.f[0]=12; burst_offset_max.f[1]=-12; burst_offset_max.f[2]=20;
        burst_velocity_min.f[0]=-1.5f; burst_velocity_min.f[1]=-5; burst_velocity_min.f[2]=-1.5f;
        burst_velocity_max.f[0]=1.5f; burst_velocity_max.f[1]=-15; burst_velocity_max.f[2]=1.5f;
        part_spawn_particle_burst_l03_pal(moby,&burst_offset_min,&burst_offset_max,&burst_velocity_min,&burst_velocity_max,15,0); burst_offset_min.f[0]=-12;
        burst_offset_max.f[0]=-12;
        part_spawn_particle_burst_l03_pal(moby,&burst_offset_min,&burst_offset_max,&burst_velocity_min,&burst_velocity_max,15,0);
        if(g_wall_arc_flag_bit>=0) {
            moby->parts_left=(1<<g_wall_arc_flag_bit)|0x8000;
            moby_set_state(moby,3,-1);
        } else DeleteMoby(moby);
        break;
    }
}
