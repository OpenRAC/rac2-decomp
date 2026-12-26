
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WallArcVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} WallArcVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern int g_arc_effect_count;
extern int g_wall_arc_flag_bit __attribute__((sda));
extern float g_wall_arc_piece_lifetimes[8] SDATA(D_L03_001B1AF0) __attribute__((sda)), g_wall_arc_piece_spin[2] SDATA(D_L03_001B1AE8) __attribute__((sda)), g_wall_arc_piece_speeds[2] SDATA(D_L03_001B1AE0) __attribute__((sda));
extern void *moby_get_hit(void *,int,int);
extern void moby_set_state(void *,int,int);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,int,int,int,int,int,u8,void *);
extern char *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern int PlayMobySound(int,int,void *);
extern void SpawnParticleBurst(void *,void *,void *,void *,void *,int,int);
extern void DeleteMoby(void *);
extern void vec_local_offset_to_world(void *,void *,float,float,float);
extern u8 *moby_create_configured(void *,void *,int,void *,int,int);
extern void moby_compute_local_point(void *,void *,float,float,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void SpawnTintedEffects(void *,void *,int,int,float,float,float,float,void *,int,int);

/* Per-frame update of a wall arc effect moby: lays down light beams, then smoke and sparks, then waits to be removed. */
void wall_arc_effect_update(Moby *moby) {
    WallArcVars *vars=moby->pvars;
    Vec p,a,b,burst_offset_min,burst_offset_max,burst_velocity_min,burst_velocity_max;
    switch(moby->state) {
    case 0:
        if(!vars->unk_04) {
            /* One beam on each side; a and b are its two ends. */
            vec_local_offset_to_world(moby,&a,12,-10,20);
            vec_local_offset_to_world(moby,&b,12,-25,20);
            a.f[3]=0.5f; b.f[3]=1.5f;
            moby_create_configured(&a,&b,0x50285050,moby,5,vars->unk_08!=0);
            vec_local_offset_to_world(moby,&a,-12,-10,20);
            vec_local_offset_to_world(moby,&b,-12,-25,20);
            moby_create_configured(&a,&b,0x50285050,moby,5,vars->unk_08!=0);
        }
        if(*(int *)vars) g_arc_effect_count--;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(moby_get_hit(moby,0x4010000,0) && !*(int *)vars) {
            g_arc_effect_count--; moby_set_state(moby,2,-1);
        }
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby,g_wall_arc_piece_lifetimes,g_wall_arc_piece_spin,g_wall_arc_piece_speeds,63,0,g_wall_arc_flag_bit,0,65535,255,0);
        vec_local_offset_to_world(moby,&p,0,0,0);
        SpawnExplosion(moby->position,0,25,20,20,20,45,1,0.75f,20,1,1,0,0);
        PlayMobySound(0,0,moby);
        moby_compute_local_point(moby,&a,moby->scale*12,moby->scale*-15,moby->scale*20);
        b.f[0]=0; b.f[1]=-0.050000004f; b.f[2]=0;
        matrix_mul_vec3(&b,&b,moby->rot_rows);
        SpawnTintedEffects(moby,&a,2,1,0.15f,2,0.5f,1,&b,0x50404040,0);
        moby_compute_local_point(moby,&a,moby->scale*-12,moby->scale*-15,moby->scale*20);
        SpawnTintedEffects(moby,&a,2,1,0.15f,2,0.5f,1,&b,0x50404040,0);
        burst_offset_min.q=0; burst_offset_max.q=0; burst_velocity_min.q=0; burst_velocity_max.q=0;
        burst_offset_min.f[0]=12; burst_offset_min.f[1]=-12; burst_offset_min.f[2]=20;
        burst_offset_max.f[0]=12; burst_offset_max.f[1]=-12; burst_offset_max.f[2]=20;
        burst_velocity_min.f[0]=-1.5f; burst_velocity_min.f[1]=-5; burst_velocity_min.f[2]=-1.5f;
        burst_velocity_max.f[0]=1.5f; burst_velocity_max.f[1]=-15; burst_velocity_max.f[2]=1.5f;
        SpawnParticleBurst(moby,&burst_offset_min,&burst_offset_max,&burst_velocity_min,&burst_velocity_max,15,0); burst_offset_min.f[0]=-12;
        burst_offset_max.f[0]=-12;
        SpawnParticleBurst(moby,&burst_offset_min,&burst_offset_max,&burst_velocity_min,&burst_velocity_max,15,0);
        if(g_wall_arc_flag_bit>=0) {
            moby->parts_left=(1<<g_wall_arc_flag_bit)|0x8000;
            moby_set_state(moby,3,-1);
        } else DeleteMoby(moby);
        break;
    }
}
