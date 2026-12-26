#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
/* museum_firing_gadget_update has a unit of its own (-O2 -G8 -ffunction-sections -Wa,-G32 in
 * config/cflags.txt): the assembler's -G32 makes the two 16-byte sda vectors $gp-relative.
 * The saved home position/rotation and the vector zeroed in state 0 are sda incomplete arrays: cc1
 * keeps their addresses whole and the assembler builds them absolute (lui/addiu, lui $at for
 * the store of its z), while the boot vector g_hero_position is split into %hi/%lo. */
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
extern void euler_rotation_basis(void *,void *);
extern void SpawnTintedEffects(void *, void *, float, int, int, void *, float, float, unsigned, float, int);
extern void cam_moby_init_tracking(void *,int,int,void *,void *,int,float);
/* Updates a museum gadget (moby class 3142). When triggered it fires an effect from a fixed spot, waits for it to end, then fades and returns to its home place. */
void museum_firing_gadget_update(Moby *obj) {
    struct { float v[4], axis[4], up[4], pos[4]; } f;
    switch(obj->state) {
    case 0:
        obj->update_dist=255; moby_set_state(obj,1,-1);
        obj->flags|=MOBY_OWN_MATRIX;
        qcopy(g_gadget_position,obj->position); qcopy(g_gadget_rotation,obj->rot);
        vec_clear_128(g_gadget_aim_offset); g_gadget_aim_offset[2]=0.4f;
        break;
    case 1:
        if(moby_get_hit(obj,0x10000,0)) {
            float frameTime=PER_SEC(1);
            float angleScale;
            FastVecSub(f.v,obj->position,g_hero.motion.pos);
            angleScale=DEG_PER_SEC(1);
            vec_set_length_xy(f.v,f.v,g_museum_gadget_move_scale*frameTime);
            f.v[2]=g_museum_gadget_lift_speed*frameTime;
            set_vector_unit_z(f.up);
            FastVecCross(f.axis,f.v,f.up);
            vec_scale_to_length(f.axis,f.axis,FastSin(-g_museum_gadget_angle_scale*angleScale));
            f.axis[3]=FastCos(g_museum_gadget_angle_scale*angleScale);
            matrix_mul_vec3(f.pos,g_museum_gadget_muzzle_offset,obj->rot_rows);
            FastVecAdd(f.pos,f.pos,obj->position);
            SpawnTintedEffects(obj, f.pos, g_museum_gadget_fx_scale, g_museum_gadget_fx_count, g_museum_gadget_fx_life, g_museum_gadget_effect_vec, g_museum_gadget_fx_speed, g_museum_gadget_fx_spread, 0x50404040, g_museum_gadget_fx_fade, 0);
            cam_moby_init_tracking(obj,0,-1,f.v,f.axis,255,15.0f);
            obj->collision=0; moby_set_state(obj,2,-1);
        }
        break;
    case 2: if(cam_moby_update(obj)) moby_set_state(obj,3,-1); break;
    case 3:
        if(obj->alpha<2) {
            qcopy(obj->position,g_gadget_position); euler_rotation_basis(obj->rot_rows,g_gadget_rotation);
            obj->alpha=128; obj->collision=obj->pclass->collision; moby_set_state(obj,1,-1);
        } else obj->alpha-=2;
        break;
    }
    obj->hit_slot=MOBY_NO_HIT;
}
