#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern float FastVecDot(void *,void *);
extern float FastVecLength(void *);
extern float math_fabs(float);
extern float FastDiffRots(float,float);
extern float FastNormalizeAngle(float);
extern float FastCos(float);
extern float math_random_float_range(float,float);
extern float math_random_signed_float_range(float,float);
extern float math_random_angle(void);
extern int math_random_int_below(int);
extern void vec_build_spherical_offset(float *,float,float,float);
extern char *part_spawn_ground_effect(void *,int,unsigned int,int,int,void *,int,float,float,float);
extern void moby_init_child_from_parent(void *,void *);
extern void anim_start_immediate(signed char *,int,int);
extern void moby_set_light_color(void *,int);
extern void euler_rotation_basis(void *,void *);
extern void moby_get_facing_direction(void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern float FastSin(float);
extern void quaternion_to_rotation_basis(void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);
extern void vec_clear_128(void *);
extern int slot_alloc_for_object(unsigned char *,unsigned int);
extern int part_alloc_effect_slot(void *,void *,float,float,float);
extern void DeleteMoby(void *);
extern void func_002A0F48(void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void transform_vector(void *,void *,void *);
extern int math_random_int_range(int,int);
extern unsigned long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *,void *,int);
extern void gfx_l00_init_default_block(char *);
extern void gfx_l00_init_default_block_2(char *);
extern void part_l00_draw_camera_facing_flash(void *,Vec4 *);
extern void part_l00_draw_camera_facing_flash_2(void *,Vec4 *);
extern int func_001163B0(void);
extern int fast_dec_word_timer(int *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float fast_vec_dist(void *,void *);
extern void surface_grid_build_control(void *);
extern void surface_grid_update_wave_tables(void *);
extern void surface_grid_update_heights(void *);
extern void surface_grid_update(void *);
extern void surface_grid_spawn_effect(void *);
extern void surface_grid_draw(void *);
extern void gfx_add_draw_callback_second(void (*)(void *),void *);
extern void moby_set_state(unsigned char *,unsigned char,int);
extern int flag_set_first_pending(unsigned char *);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
typedef struct { float x,y,a,b; float pad[4]; } Spark;
extern Spark g_rise_fall_sparks[];
/* Runs the five-step cycle that makes the object rise, hold, fall and rest, then redraws it. */
void rise_fall_moby_update(Moby *object)
{
    char *work=(object->pvars);
    int i,ticks;
    switch(object->state) {
    case 0:
        if((*(int *)((char *)(work)+0x1C))<=0)(*(int *)((char *)(work)+0x1C))=20;
        ticks=(*(int *)((char *)(work)+0x1C));
        (*(int *)((char *)(work)+4))=0;
        (*(float *)((char *)(work)+0x14))=((*(float *)((char *)(work)+0x18))+(*(float *)((char *)(work)+0x18)))/(float)ticks;
        (*(float *)((char *)(work)+0))=(*(float *)((char *)(work)+0x18))*4/(float)(ticks*ticks);
        surface_grid_build_control(object);
        (*(float *)((char *)(work)+0x30))=1/(*(float *)((char *)(work)+0x30));
        (*(int *)((char *)(work)+0x8C))=(*(int *)((char *)(work)+0x84));(*(int *)((char *)(work)+0x98))=-1;
        if(!(*(int *)((char *)(work)+0x40))) {
            object->update_dist=255;
            for(i=0;i<64;++i) {
                g_rise_fall_sparks[i].a=math_random_float_range(0.5f,2);
                g_rise_fall_sparks[i].b=math_random_float_range(0.002f,0.006f);
            }
        }
        moby_set_state(object,1,-1);return;
    case 1:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+8))=0;(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+0x1C));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,2,-1);
        math_step_value_toward_target((float *)(work+4),(float *)(work+8),(*(float *)((char *)(work)+0x18)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0x14)));
        break;
    case 2:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+12));(*(float *)((char *)(work)+4))=(*(float *)((char *)(work)+0x18));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+8))=0;(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+0x1C));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,4,-1);
        math_step_value_toward_target((float *)(work+4),(float *)(work+8),0,(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0)),(*(float *)((char *)(work)+0x14)));
        break;
    case 4:
        if(flag_set_first_pending(object)){(*(int *)((char *)(work)+4))=0;(*(int *)((char *)(work)+0x20))=(*(int *)((char *)(work)+16));}
        if(fast_dec_word_timer((int *)(work+0x20)))moby_set_state(object,1,-1);
        break;
    case 5:break;
    default:break;
    }
    if(!(*(int *)((char *)(work)+0x40)))surface_grid_update_wave_tables(object);
    surface_grid_update_heights(object);surface_grid_update(object);surface_grid_spawn_effect(object);
    gfx_add_draw_callback_second(surface_grid_draw,object);
}
