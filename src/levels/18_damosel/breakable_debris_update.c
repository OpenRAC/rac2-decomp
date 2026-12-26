#include "common.h"
#include "pvars/breakable_debris4486.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,int,int,int,int,int,unsigned char,int);
extern void DeleteMoby(void *);
extern int g_debris_piece_lifetime __attribute__((sda));
extern int g_debris_piece_spread_range __attribute__((sda));
extern int g_debris_piece_speed_range __attribute__((sda));
extern int g_debris_piece_offset __attribute__((sda));
extern int math_random_int_below(int);
extern void moby_compute_local_point(void *, void *, float, float, float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void *part_spawn_spark_moby(void *,void *,void *,int,float,float);
/* Updates a breakable object (moby class 4486): when it is hit, it spawns a handful of debris pieces and disappears. */
void breakable_l18_debris_update(Moby *moby) {
    u8 *vars=moby->pvars, *hit;
    int n, i;
    float point_a[4] __attribute__((aligned(16))), point_b[4] __attribute__((aligned(16)));
    float spread[4] __attribute__((aligned(16)));
    switch(moby->state) {
    case 0: moby_set_state(moby,1,-1); break;
    case 1:
        hit=moby_get_hit(moby,0x4010000,0);
        if(hit && !((BreakableDebris4486Vars *)vars)->unk_00) {
            *(VecQuad *)spread=0;
            spread[0]=3.0f;
            spread[1]=3.0f;
            *(float *)(hit+0x18)=0.75f;
            FastVecScale(point_a,hit+0x10,math_random_float_range(6.0f,8.0f));
            qcopy(point_b,point_a);
            FastVecSub(point_a,point_a,spread);
            FastVecAdd(point_b,point_b,spread);
            part_explode_object_into_pieces(moby,point_a,&g_debris_piece_spread_range,&g_debris_piece_speed_range,65535,-1,g_debris_piece_lifetime,9,2,255,0);
            moby_set_state(moby,2,-1);
        }
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby,&g_debris_piece_offset,&g_debris_piece_spread_range,&g_debris_piece_speed_range,65535,0,g_debris_piece_lifetime,6,61,255,0);
        n=math_random_int_below(5);
        moby_compute_local_point(moby,point_a,0.35f,0.0f,1.8f);
        for(i=0;i<n;i++) {
            float x,y;
            point_b[0]=math_random_float_range(8.0f,12.0f)*(1.0f/60.0f);
            point_b[1]=(2*i-n+1)*(1.0f/15.0f);
            point_b[2]=math_random_float_range(0.0f,2.0f)*(1.0f/60.0f);
            matrix_mul_vec3(point_b,point_b,moby->rot_rows);
            x=math_random_float_range(0.75f,1.25f);
            y=math_random_float_range(0.75f,1.25f);
            part_spawn_spark_moby(moby,point_a,point_b,1,x,y);
        }
        DeleteMoby(moby);
        break;
    }
}
