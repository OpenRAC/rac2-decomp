#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char g_gadget_position[] __attribute__((sda));
extern char g_gadget_rotation[] __attribute__((sda));
extern float g_gadget_aim_offset[] __attribute__((sda));
extern float g_museum_gadget_move_scale __attribute__((sda));
extern float g_museum_gadget_lift_speed __attribute__((sda));
extern float g_museum_gadget_angle_scale __attribute__((sda));
extern float g_museum_gadget_fx_scale __attribute__((sda));
extern float g_museum_gadget_fx_speed __attribute__((sda));
extern float g_museum_gadget_fx_spread __attribute__((sda));
extern float g_museum_gadget_fx_fade __attribute__((sda));
extern int g_museum_gadget_fx_count __attribute__((sda));
extern int g_museum_gadget_fx_life __attribute__((sda));
extern char g_museum_gadget_muzzle_offset[16] __attribute__((sda)), g_museum_gadget_effect_vec[16] __attribute__((sda));
extern void moby_set_state(void *,int,int);
extern int cam_moby_update_pal(void *);
extern void *moby_get_hit(void *,int,int);
extern void vec_clear_128(void *),set_vector_unit_z(void *),FastVecSub(void *,void *,void *),FastVecCross(void *,void *,void *),matrix_mul_vec3(void *,void *,void *),FastVecAdd(void *,void *,void *),euler_rotation_basis(void *,void *);
extern void vec_set_length_xy(void *,void *,float),vec_scale_to_length(void *,void *,float);
extern float FastSin(float),FastCos(float);
extern void part_spawn_glow_fade_effects_pal(void *,void *,float,int,int,void *,unsigned,int,float,float,float);
extern void cam_moby_init_tracking_pal(void *,int,int,void *,void *,int,float);

/* Updates a museum gadget. When triggered it fires an effect from a fixed spot, waits for it to end, then fades and returns to its home place (PAL version). */
void museum_firing_gadget_update_pal(Moby *obj) {
    struct { float v[4], axis[4], up[4], pos[4]; } fx;
    switch(obj->state) {
    case 0:
        obj->update_dist=255; moby_set_state(obj,1,-1);
        obj->flags|=MOBY_OWN_MATRIX;
        qcopy(g_gadget_position,obj->position); qcopy(g_gadget_rotation,obj->rot);
        vec_clear_128(g_gadget_aim_offset); g_gadget_aim_offset[2]=0.4f;
        break;
    case 1:
        if(moby_get_hit(obj,0x10000,0)) {
            float frame_time=0.020000001f;
            float angle_scale;
            FastVecSub(fx.v,obj->position,g_hero.motion.pos);
            angle_scale=0.0003490659f;
            vec_set_length_xy(fx.v,fx.v,g_museum_gadget_move_scale*frame_time);
            fx.v[2]=g_museum_gadget_lift_speed*frame_time;
            set_vector_unit_z(fx.up);
            FastVecCross(fx.axis,fx.v,fx.up);
            vec_scale_to_length(fx.axis,fx.axis,FastSin(-g_museum_gadget_angle_scale*angle_scale));
            fx.axis[3]=FastCos(g_museum_gadget_angle_scale*angle_scale);
            matrix_mul_vec3(fx.pos,g_museum_gadget_muzzle_offset,obj->rot_rows);
            FastVecAdd(fx.pos,fx.pos,obj->position);
            part_spawn_glow_fade_effects_pal(obj,fx.pos,g_museum_gadget_fx_scale,g_museum_gadget_fx_count,g_museum_gadget_fx_life,g_museum_gadget_effect_vec,0x50404040,0,g_museum_gadget_fx_speed,g_museum_gadget_fx_spread,g_museum_gadget_fx_fade);
            cam_moby_init_tracking_pal(obj,0,-1,fx.v,fx.axis,255,15.0f);
            obj->collision=0; moby_set_state(obj,2,-1);
        }
        break;
    case 2: if(cam_moby_update_pal(obj)) moby_set_state(obj,3,-1); break;
    case 3:
        if(obj->alpha<2) {
            qcopy(obj->position,g_gadget_position); euler_rotation_basis(obj->rot_rows,g_gadget_rotation);
            obj->alpha=128; obj->collision=obj->pclass->collision; moby_set_state(obj,1,-1);
        } else obj->alpha-=2;
        break;
    }
    obj->hit_slot=MOBY_NO_HIT;
}
