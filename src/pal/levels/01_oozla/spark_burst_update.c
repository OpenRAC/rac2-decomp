#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/spark_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern s32 g_spark_burst_flag_bit __attribute__((sda));
extern u8 g_spark_piece_params_a[8] __attribute__((sda));
extern u8 g_spark_piece_params_b[8] __attribute__((sda));
extern u8 g_spark_piece_params_c[8] __attribute__((sda));
extern void *part_spawn_object_following_effect(void *,void *,s32,s32,s32,s32,s32,s32,f32,f32);
extern void part_explode_object_into_pieces_pal(void *,void *,void *,void *,s32,s32,s32,s32,s32,s32,s32);
extern void part_spawn_scaled_bolts_pal(void *,s32,f32);
extern char *SpawnExplosion_pal(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32);
extern void SpawnExplosionEffects_pal(void *,void *,void *,f32,f32,s32,s32,s32,f32,f32,f32,f32,s32,f32,s32,s32,s32,s32,s32);
extern void part_spawn_glow_fade_effects_pal(void *,void *,f32,s32,s32,void *,f32,u32,s32,f32,f32);

/* Spark burst object: shows sparkle effects, then on a hit explodes into pieces, bolts and sparks (PAL copy). */
void spark_burst_update_l01_pal(void *moby_arg) {
    Vec4 offset, tmp, up;
    f32 direction[4] __attribute__((aligned(16)));
    Moby *obj=moby_arg;
    SparkBurstVars *vars=obj->pvars;
    s32 i;
    tmp.q=0;
    tmp.f[2]=21.5f * obj->scale;
    offset.q=(VecQuad)tmp.q;
    switch(obj->state) {
    case 0:
        part_spawn_object_following_effect(&offset,obj,0x28806020,-1,0,-1,0,0x60,409500.0f,0.0f);
        part_spawn_object_following_effect(&offset,obj,0x20806020,-1,1,-1,0,0x60,262500.0f,0.75f);
        moby_set_state(obj,1,-1);
        break;
    case 1:
        if(moby_get_hit(obj,0x4010000,0) && !vars->unbreakable) moby_set_state(obj,2,-1);
        obj->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(obj,g_spark_piece_params_a,g_spark_piece_params_b,g_spark_piece_params_c,65535,0,g_spark_burst_flag_bit,1,0xC7F,255,0);
        part_spawn_scaled_bolts_pal(obj,3,1.1f);
        up.q=0; up.f[2]=0.20000002f;
        moby_compute_local_point(obj,&tmp,offset.f[0],offset.f[1],offset.f[2]);
        SpawnExplosion_pal(&tmp,0,2,2,2,2,2,0,1,0,0,0,obj->scale,20.0f);
        SpawnExplosionEffects_pal(obj,&up,&tmp,0,0,20,1,1,0,0,9.0f,0.75f,-1,0,0,0,-1,0,0x810001);
        for(i=0;i<4;i++) {
            direction[0]=(i/2*2-1)*(0.040000003f);
            direction[1]=(i%2*2-1)*(0.040000003f);
            direction[2]=0.080000006f;
            matrix_mul_vec3(direction,direction,obj->rot_rows);
            part_spawn_glow_fade_effects_pal(obj,&tmp,0.25f,3,1,direction,5.0f,0x4080FF00,0,0.75f,1.25f);
        }
        if(g_spark_burst_flag_bit>=0) {
            obj->parts_left=(1<<g_spark_burst_flag_bit)|0x8000;
            moby_set_state(obj,3,-1);
        } else DeleteMoby(obj);
        break;
    }
}
