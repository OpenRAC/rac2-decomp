#include "common.h"
/* Local vector transfers retain all four components. */
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_arc_effect_count;
extern int g_explode_skip_flag __attribute__((sda));
extern float g_explode_piece_lifetimes[8] SDATA(D_L03_001B1B30) __attribute__((sda)), g_explode_piece_spin[2] SDATA(D_L03_001B1B28) __attribute__((sda)), g_explode_piece_speeds[2] SDATA(D_L03_001B1B20) __attribute__((sda));
extern void FastVecScale(void *,void *,float);
extern void *part_spawn_object_following_effect(void *,void *,int,float,int,int,float,int,int,int);
extern void *part_find_owned_effect_slot(void *,u32,int);
extern void moby_set_state(void *,int,int);
extern void part_explode_object_into_pieces(void *,float *,float *,float *,int,int,int,int,int,u8,void *);
extern void *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern int PlayMobySound(int,int,void *);
extern char *moby_l00_spawn_child(void *,int,int);
extern int flag_set_first_pending(void *);
extern void SpawnParticleBurst(void *,void *,void *,void *,void *,int,int);
extern void lerp_vector(void *,void *,void *,float);
extern int math_fast_float_d(void *);
extern void moby_mark_spawned(void *);

typedef struct { int enabled; void *handle; int timer; } DestructionState;

/* Waits for a hit, then explodes with a burst of sparks and debris. */
void UpdateDestructibleObjectEffects(u8 *moby) {
    DestructionState *vars=*(DestructionState **)(moby+0x68);
    Vec effect_offset, offset_min_start,offset_max_start,offset_min_end,offset_max_end,velocity_min_start,velocity_max_start,velocity_min_end,velocity_max_end,offset_min,offset_max,velocity_min,velocity_max;
    effect_offset.q=0; effect_offset.f[2]=-8.0f;
    switch(moby[0x20]) {
    case 0:
        FastVecScale(&effect_offset,&effect_offset,*(float *)(moby+0x2c));
        vars->handle=part_spawn_object_following_effect(&effect_offset,moby,0x40202080,*(float *)(moby+0x2c)*4200000.0f,-1,1,1.5f,-1,0,-1);
        moby_set_state(moby,1,-1);
        if (vars->enabled) g_arc_effect_count--;
        break;
    case 1:
        if(part_find_owned_effect_slot(moby,0x4010000,0) && !vars->enabled) {
            g_arc_effect_count--; moby_set_state(moby,2,-1);
        }
        moby[0xa8]=255;
        break;
    case 2: {
        int flag_bit = g_explode_skip_flag;
        part_explode_object_into_pieces(moby,g_explode_piece_lifetimes,g_explode_piece_spin,g_explode_piece_speeds,63,0,flag_bit,0,65535,255,0);
        PlayMobySound(0,0,moby);
        SpawnExplosion(moby+0x10,0,25,20,20,20,45,1,0.75f,20.0f,1,1,0,0);
        { u16 *flags=(u16 *)(moby+0x34);
          *flags |= 0x41;
          vars->timer=30; }
        moby_l00_spawn_child(moby,0xf40,0);
        moby_set_state(moby,3,-1);
        break;
    }
    /* For 30 frames the particle box, probably position and velocity ranges, slides from its
       start values to its end values. */
    case 3:
        offset_min_start.q=0; offset_max_start.q=0; offset_min_end.q=0; offset_max_end.q=0; velocity_min_start.q=0; velocity_max_start.q=0; velocity_min_end.q=0; velocity_max_end.q=0;
        offset_min_start.f[0]=-1; offset_min_start.f[1]=-1; offset_min_start.f[2]=-7;
        offset_max_start.f[0]=1; offset_max_start.f[1]=1; offset_max_start.f[2]=-5;
        offset_min_end.f[0]=-3; offset_min_end.f[1]=-1; offset_min_end.f[2]=-6.5f;
        offset_max_end.f[0]=-1; offset_max_end.f[1]=1; offset_max_end.f[2]=-4.5f;
        velocity_min_start.f[0]=-5; velocity_min_start.f[1]=-5; velocity_min_start.f[2]=-25;
        velocity_max_start.f[0]=5; velocity_max_start.f[1]=5; velocity_max_start.f[2]=-7;
        velocity_min_end.f[0]=-15; velocity_min_end.f[1]=-5; velocity_min_end.f[2]=-10;
        velocity_max_end.f[0]=-7; velocity_max_end.f[1]=5;
        if(flag_set_first_pending(moby)) SpawnParticleBurst(moby,&offset_min_start,&offset_max_start,&velocity_min_start,&velocity_max_start,40,1);
        lerp_vector(&velocity_min,&velocity_min_start,&velocity_min_end,1.0f-(float)vars->timer*0.033333335f);
        lerp_vector(&velocity_max,&velocity_max_start,&velocity_max_end,1.0f-(float)vars->timer*0.033333335f);
        lerp_vector(&offset_min,&offset_min_start,&offset_min_end,1.0f-(float)vars->timer*0.033333335f);
        lerp_vector(&offset_max,&offset_max_start,&offset_max_end,1.0f-(float)vars->timer*0.033333335f);
        SpawnParticleBurst(moby,&offset_min,&offset_max,&velocity_min,&velocity_max,3,1);
        if(math_fast_float_d(&vars->timer)) moby_mark_spawned(moby);
        break;
    }
}
