/* Its own unit: the branch to the hazard nop at the end needs -frac2-hazard-labels. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSparkOrbVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 child_04;
    /* 0x08 */ s32 child_08;
    /* 0x0C */ s32 timer_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 timer_14;
    /* 0x18 */ f32 unk_18;
} JobaSparkOrbVars;

typedef union { struct { float x,y,z,w; } v; unsigned int quad __attribute__((mode(TI))); } SparkVector;
typedef struct { unsigned char b[8]; } OrbTable;
extern const OrbTable g_spark_orb_table_a, g_spark_orb_table_b;
extern const SparkVector g_spark_orb_bounds[2];
extern void gfx_draw_orbiting_sparks(char *);
extern void FastVecScale(void *, void *, float);
extern void *part_spawn_object_following_effect(void *, void *, int, float, int, int, float, int, int, int);
extern float math_random_float_range(float,float);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern void moby_set_state(void *,int,int);
extern void gfx_add_draw_callback_third(void (*)(char *),void *);
extern void vec_local_offset_to_world(void *,void *,float,float,float);
extern void FastVecSub(void *,void *,void *);
extern float fast_arc_tan(float,float);
extern float vec_distance_xy(void *,void *);
extern float fast_subtract_rotations(float,float);
extern float math_random_signed_float_range(float,float);
extern float fast_vec_dist(void *,void *);
extern void *moby_get_hit(void *,int,int);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,int,int,int,int,int,int,int);
extern void part_l00_spawn_spark_burst(void *,void *,float,void *,float,int,int,float,float,float);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_kill(int);
extern char *moby_l00_spawn_child(void *,int,int);
extern int fast_dec_word_timer(void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern int math_random_int_range(int,int);
extern void vec_scale_to_length(void *,void *,float);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern void vec_random_direction(void *,float,float);
/* Updates an orb with sparks circling it (moby classes 4330 and 4492): when it is hit it bursts,
   spawns a child moby (class 4331 or 4493) and the sparks drift away and fade. */
void spark_orb_update(Moby *moby) {
 OrbTable table_a = g_spark_orb_table_a, table_b = g_spark_orb_table_b;
 SparkVector bounds[2], small, offset;
 SparkVector temp, center, v, axis;
 JobaSparkOrbVars *pvars=moby->pvars;
 int child_class=0x10eb;
 float height=18;
 int none=-1;
 bounds[0].quad=g_spark_orb_bounds[0].quad; bounds[1].quad=g_spark_orb_bounds[1].quad;
 small.quad=0;small.v.z=0.1166666746f;
 if(moby->oclass==0x118c /* moby class 4492 */) {height=21;child_class=0x118d;}
 offset.quad=0;offset.v.z=height;
 switch(moby->state) {
 case 0: {
 int i;
 float a,b,c;
 pvars->unk_18=1;
 if(pvars->unk_10>8) pvars->unk_10=8;
 FastVecScale(&offset,&offset,moby->scale);
 pvars->child_04=part_spawn_object_following_effect(&offset,moby,0x1fffffff,315000.0f,-1,0,0.0f,-1,0,-1);
 pvars->child_08=part_spawn_object_following_effect(&offset,moby,0x3f106060,315000.0f,-1,1,0.0f,-1,0,-1);
 for(i=0;i<pvars->unk_10;i++) {
 SparkVector *point=(SparkVector *)((char *)pvars+0x20+i*16);
 a=math_random_float_range(0.75f,1.25f); b=math_random_angle(); c=math_random_angle();
 vec_build_spherical_offset(point,a,b,c); FastVecAdd(point,moby->position,point);
 }
 moby_set_state(moby,1,-1); break;
 }
 case 1: {
 int i;
 float a,b,c,radius;
 gfx_add_draw_callback_third(gfx_draw_orbiting_sparks,moby);
 vec_local_offset_to_world(moby,&center,0,0,height);
 for(i=0;i<pvars->unk_10;i++) {
 SparkVector *point=(SparkVector *)((char *)pvars+0x20+i*16);
 FastVecSub(&temp,moby->position,point);
 a=fast_arc_tan(point->v.x-center.v.x,point->v.y-center.v.y);
 radius=vec_distance_xy(&center,point);
 b=fast_arc_tan(radius,point->v.z-center.v.z);
 a=fast_subtract_rotations(a,0.0523598827f);
 c=math_random_signed_float_range(1,3);
 b=fast_subtract_rotations(b,c*0.0174532942f);
 if(b>1.1f)b=1.1f; if(b< -1.1f)b= -1.1f;
 radius=fast_vec_dist(&center,point);
 radius+=math_random_signed_float_range(0.0166666675f,0.0166666675f);
 if(radius>1.05f)radius=1.05f;if(radius<0.75f)radius=0.75f;
 vec_build_spherical_offset(point,radius,a,b); FastVecAdd(point,&center,point);
 }
 if(moby_get_hit(moby,0x04010000,0) && !pvars->unk_00) {
 moby_set_state(moby,2,-1);
 } moby->hit_slot=255; break;
 }
 case 2:
 part_explode_object_into_pieces(moby,bounds,&table_b,&table_a,65535,0,-1,0,65535,255,0);
 part_l00_spawn_spark_burst(moby,&offset,0.1f,&small,0.15f,80,3,1,20,1);
 temp.quad=0;
 vec_local_offset_to_world(moby,&offset,0,0,18);
 SpawnExplosionEffects(moby,&temp,&offset,0,0,10,3,5,0,1,9,0.5f,-1,0,0,0,none,0,0x810001);
 part_kill(pvars->child_04);part_kill(pvars->child_08);moby_l00_spawn_child(moby,child_class,0);
 moby->flags|=MOBY_HIDDEN;moby->collision=0;moby->in_view=0;
 pvars->timer_0C=120; pvars->timer_14=600;moby_set_state(moby,3,-1);break;
 case 3: {
 int i,n;
 float a;
 if(fast_dec_word_timer((char *)pvars+0xc) || pvars->timer_0C>=91) {
 temp.quad=0;temp.v.x=0.033333335f;temp.v.z=0.033333335f;
 matrix_mul_vec3(&temp,&temp,moby->rot_rows);
 a=19; if(moby->oclass==0x10ea /* moby class 4330 */) a=17; offset.v.z=a;
 part_l00_spawn_spark_burst(moby,&offset,0,&temp,0.033333335f,math_random_int_range(3,6),0,0.5f,15,1);
 temp.v.x=-0.033333335f;temp.v.z=0.04000000283122063f;
 matrix_mul_vec3(&temp,&temp,moby->rot_rows);
 part_l00_spawn_spark_burst(moby,&offset,0,&temp,0.033333335f,math_random_int_range(3,6),1,0.5f,15,1);
 pvars->timer_0C=math_random_int_range(45,90);
 }
 vec_local_offset_to_world(moby,&v,0,0,18);
 if(!fast_dec_word_timer(&pvars->timer_14)) {
 gfx_add_draw_callback_third(gfx_draw_orbiting_sparks,moby);
 for(i=0;i<pvars->unk_10;i++) {
 SparkVector *point=(SparkVector *)((char *)pvars+0x20+i*16);
 FastVecSub(&temp,point,moby->position);temp.v.z=0;
 vec_scale_to_length(&temp,&temp,1);
 axis.quad=0;axis.v.z=1;
 math_apply_axis_rotation_to_quat(&center,&temp,&axis,(float)pvars->timer_14*-0.002617994323372841f);
 vec_random_direction(&temp,1,1);
 a=math_random_float_range(-0.25f,0.75f); center.v.z+=a;
 FastVecAdd(&center,&temp,&center);
 a=math_random_float_range(0.0166666675f,0.0166666675f);
 vec_scale_to_length(&center,&center,a+a);FastVecAdd(point,&center,point);
 }
 }
 if(pvars->timer_14<60) pvars->unk_18=(float)pvars->timer_14*0.0166666675f;
 break;
 }
 }
}
