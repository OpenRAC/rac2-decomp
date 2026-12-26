#include "names.h"
/* func_PAL_L11_00466178, the PAL copy of func_L00_00402E50: the same C, where rename func_003320F0 becomes func_PAL_00333CD8; rename func_002A7470 becomes func_PAL_002A7E68; scale func_002A7820(400,600); scale func_002A7820(180,360); scale func_002A7820(120,600); scale func_002A7820(400,600). */
/* func_PAL_L11_00466178 is the level programs' copy of func_00331800
 * (src/game/gameplay/wandering_creature_update.c). It has its own unit for its jump table and
 * -frac2-hazard-labels, without which it does not match.
 *
 * func_002A7CA0 is void (see src/game/gameplay/creature_update_target_seeking.c). With a float
 * declaration the call sets F0, which ends the F12 copy's dependence on the
 * later calls, and sched2 issues that copy after F14/F15, A0 and A1.
 * The arguments interleave by bank; each bank keeps its order. */
#include "common.h"
#include "structs/moby.h"

extern struct { char pad[0x80]; float pos[4]; char gap[0x2200]; int surface; } g_hero_state;
extern struct { char pad[0x18]; int surface; int gap; float point[4]; } g_collision_result;
extern int g_active_tether_object;
extern int g_hero_locked_flag, g_hero_action_blocked_flag;
extern void copy_matrix_rotation(void *,void *);
extern void mat_get_euler_angles(void *,void *);
extern int moby_transform_point_and_rotation_by_parent(void *,int,void *,void *,void *,void *);
extern void euler_rotation_basis(void *,void *);
extern void *moby_get_hit(void *,int,int);
extern void explosion_effect_update_pal(void *);
extern float fast_arc_tan(float,float);
extern void part_queue_ground_shadow(void *,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float math_random_float_range(float,float);
extern float vec_distance_xy(void *,void *);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float FastAddRotations(float,float);
extern void MobySpringTurn(float,void *,void *,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int moby_move_over_ground(void *,void *,void *,float,float,float,float,int);
extern int coll_test_point(void *,int,void *,float);
extern void moby_forward_position_call(void *,void *,int);
extern int CollLine(void *,void *,int,void *,int);
extern int GetCollHitMaterial(void);
extern float coll_probe_ground_height_below(void *,int,float);

#define AI_F(p,n) (*(float *)((char *)(p)+(n)))
#define AI_I(p,n) (*(int *)((char *)(p)+(n)))
#define AI_B(p,n) (*(unsigned char *)((char *)(p)+(n)))

/* Per-frame update of a Sheep (moby class 3709) in level 11: it idles, wanders over the ground and reacts when the player comes near (PAL: 50 Hz timings). */
void sheep_update_l11_pal(Moby *moby)
{
    float dest[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    union { float matrix[16]; struct { float vector[4]; float far[4]; float near[4]; } v; } work __attribute__((aligned(16)));
    char *vars = moby->pvars;
    float roll;
    float heading;
    char *pos;
    float *saved_pos;
    int material;

    if (AI_B(moby,0x20) && g_active_tether_object) {
        copy_matrix_rotation(work.matrix,moby->rot_rows);
        mat_get_euler_angles(work.matrix,dest);
        moby_transform_point_and_rotation_by_parent(moby,g_active_tether_object,moby->position,dest,moby->position,temp);
        euler_rotation_basis(moby->rot_rows,temp);
        qcopy(moby->rot,temp);
    }
    if (moby_get_hit(moby,0x4010000,0)) explosion_effect_update_pal(moby);
    fast_arc_tan(AI_F(moby,0x10)-g_hero_state.pos[0],AI_F(moby,0x14)-g_hero_state.pos[1]);
    part_queue_ground_shadow(moby,0.5f);
    switch (AI_B(moby,0x20)) {
    case 0:
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (AI_B(moby,0x60)&2) {
            roll=math_random_float_range(0,100);
            if (roll>=0 && roll<20) anim_start_blended_pal(moby,0,0,8);
            if (roll>=20 && roll<50) anim_start_blended_pal(moby,4,0,8);
            if (roll>=50 && roll<100) anim_start_blended_pal(moby,1,0,8);
        }
        if (vec_distance_xy(moby->position,g_hero_state.pos)<2 && !g_hero_action_blocked_flag && !g_hero_locked_flag) {
            moby_set_state(moby,2,-1);
            anim_start_blended_pal(moby,2,0,8);
            AI_F(moby,0x48)=0.75f;
        }
        if (fast_dec_word_timer(vars+0x70)) {
            if (g_hero_action_blocked_flag) return;
            if (!g_hero_locked_flag) {
                if (math_random_int_below(2)) {
                    moby_set_state(moby,5,-1);
                    AI_I(vars,0x70)=(((int)(math_random_int_range(400,600)) * 5 + 2) / 6);
                    anim_start_blended_pal(moby,2,0,8);
                    AI_F(moby,0x48)=0.75f;
                } else {
                    moby_set_state(moby,6,-1);
                    AI_I(vars,0x70)=(((int)(math_random_int_range(180,360)) * 5 + 2) / 6);
                    anim_start_blended_pal(moby,3,0,8);
                }
            }
        }
        break;
    case 6:
        if (AI_B(moby,0x60)&2) anim_start_blended_pal(moby,3,0,8);
        if (fast_dec_word_timer(vars+0x70)) {
            moby_set_state(moby,1,-1);
            AI_I(vars,0x70)=(((int)(math_random_int_range(120,600)) * 5 + 2) / 6);
            anim_start_blended_pal(moby,math_random_int_below(2),0,8);
        }
        break;
    case 5:
        if (AI_B(moby,0x60)&2) {
            anim_start_blended_pal(moby,2,0,8);
            AI_F(moby,0x48)=0.75f;
        }
        pos=moby->position;
        if (vec_distance_xy(pos,g_hero_state.pos)<2) {
            moby_set_state(moby,2,-1);
            AI_F(moby,0x48)=0.1f;
            anim_start_blended_pal(moby,2,0,8);
        }
        if (fast_dec_word_timer(vars+0x70)) {
            moby_set_state(moby,1,-1);
            AI_I(vars,0x70)=(((int)(math_random_int_range(400,600)) * 5 + 2) / 6);
        }
        heading=FastAddRotations(AI_F(moby,0xf8),math_random_float_range(-30,30)*0.017453294f);
        MobySpringTurn(heading,moby,vars+0x58,0.00020943955f,0.00062831864f,0.015707966f);
        vec_scale_to_length(temp,moby->rot_rows,0.0050000004f);
        FastVecAdd(dest,pos,temp);
        saved_pos=work.matrix;
        qcopy_nc(saved_pos,pos);
        if (moby_move_over_ground(moby,pos,dest,0.1f,0.7f,0.25f,0.52359885f,2)) {
            if (coll_test_point(pos,1,moby,0.5f) && g_collision_result.surface) qcopy(pos,saved_pos);
        } else {
            heading=FastAddRotations(AI_F(moby,0xf8),math_random_float_range(20,135)*0.017453294f);
            MobySpringTurn(heading,moby,vars+0x58,6.9813184e-05f,0.00062831864f,0.015707966f);
        }
        break;
    case 2:
        pos=moby->position;
        if (vec_distance_xy(pos,g_hero_state.pos)<2) {
            heading=FastAddRotations(AI_F(moby,0xf8),math_random_float_range(-30,30)*0.017453294f);
            MobySpringTurn(heading,moby,vars+0x58,0.00020943955f,0.00062831864f,0.015707966f);
            vec_scale_to_length(temp,moby->rot_rows,0.0050000004f);
            FastVecAdd(dest,pos,temp);
            saved_pos=work.matrix;
            qcopy_nc(saved_pos,pos);
            if (moby_move_over_ground(moby,pos,dest,0.5f,0.7f,0.25f,0.52359885f,2)) {
                if (coll_test_point(pos,1,moby,0.5f) && g_collision_result.surface) qcopy(pos,saved_pos);
            } else {
                heading=FastAddRotations(AI_F(moby,0xf8),math_random_float_range(-90,-10)*0.017453294f);
                MobySpringTurn(heading,moby,vars+0x58,8.377582e-05f,0.00062831864f,0.015707966f);
            }
        } else {
            AI_F(moby,0x48)=1;
            moby_set_state(moby,1,-1);
        }
        break;
    case 4:
        moby_forward_position_call(moby,work.matrix,0);
        vec_scale_to_length(work.matrix,work.matrix,4);
        FastVecAdd(work.v.far,moby->position,work.matrix);
        vec_scale_to_length(work.matrix,work.matrix,-1);
        FastVecAdd(work.v.near,moby->position,work.matrix);
        if (CollLine(work.v.near,work.v.far,0,moby,0)) {
            if (g_collision_result.surface!=g_hero_state.surface) qcopy(moby->position,g_collision_result.point);
        }
        material=GetCollHitMaterial();
        if (material>0 && material!=10 && !g_hero_action_blocked_flag) {explosion_effect_update_pal(moby);return;}
        moby_set_state(moby,0,-1);
        break;
    case 3:
        break;
    }
    if (!g_hero_action_blocked_flag && !g_hero_locked_flag) {
        qcopy(work.matrix,moby->position);
        work.matrix[2]+=0.5f;
        AI_F(moby,0x18)=coll_probe_ground_height_below(work.matrix,0,0.5f);
    }
}
