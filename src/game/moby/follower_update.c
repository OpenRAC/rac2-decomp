#include "common.h"
#include "structs/vector.h"
extern unsigned char *g_camera_state_ptr;
extern char *moby_get_motion_data(unsigned char *);
extern int follower_get_state(unsigned char *);
extern void follower_clamp_range_spawn_sparks(unsigned char *);
extern void follower_check_hazard_contact(unsigned char *);
extern void follower_move_toward_target(unsigned char *);
extern void follower_limit_speed(unsigned char *);
extern void UpdateBankedOrientation(unsigned char *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void follower_set_push_vector(unsigned char *,void *);
extern int follower_has_reached_target(unsigned char *);
extern s64 follower_try_place_at_saved_spot(unsigned char *);
extern void follower_set_state(unsigned char *,int);
extern int func_001163B0(void);
extern float math_random_float_range(float,float);
extern float FastSin(float);
extern float FastCos(float);
extern float FastAddRotations(float,float);
extern int fast_bsphere_check(void *,float);
extern int math_random_int_range(int,int);
extern void moby_release_motion_slot(unsigned char *);
extern void follower_start_random_push(unsigned char *);
extern void follower_start_push_from_target(unsigned char *);
/* Per-frame update of a follower object: runs its helper steps, then acts on its state (flying out, orbiting, waiting, riding its target, being collected or dying). */
void follower_update(unsigned char *owner)
{
    Vec4 move_vec, extra_vec, frame[3], zero, up, basis[3], test, rotated;
    unsigned char *vars = (unsigned char *)moby_get_motion_data(owner);
    unsigned char *cam;
    unsigned char *target;
    float spin_dir;
    if (!vars) return;
    zero.q = 0;
    up.q = 0;
    zero.f[2] = 1.0f;
    up.f[0] = 1.0f;
    qcopy(vars+0xB0,owner+0x10);
    if (follower_get_state(owner) != 8)
        FastVecAdd(owner+0x10,vars+0x90,owner+0x10);
    follower_clamp_range_spawn_sparks(owner);
    follower_check_hazard_contact(owner);
    follower_move_toward_target(owner);
    follower_limit_speed(owner);
    UpdateBankedOrientation(owner);
    cam = g_camera_state_ptr;
    switch(follower_get_state(owner)) {
    case 7:
        vec_scale_to_length(&move_vec,*(unsigned char **)(vars + 0x120)+0xC0,-50.0f);
        FastVecAdd(&move_vec,*(unsigned char **)(vars + 0x120)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) {
            follower_set_state(owner,8);
            *(int *)(vars + 0x130)=900;
            spin_dir = (func_001163B0()&1) ? -1.0f : 1.0f;
            *(float *)(vars + 0x140)=spin_dir;
            *(float *)(vars + 0x134)=spin_dir < 0.0f ? 1.5707964f : -1.5707964f;
            *(float *)(vars + 0x144)=math_random_float_range(5.0f,15.0f);
        }
        break;
    case 8:
        move_vec.f[2]=0.0f;
        move_vec.f[0]=FastSin(*(float *)(vars + 0x134))**(float *)(vars + 0x144);
        move_vec.f[1]=-FastCos(*(float *)(vars + 0x134))**(float *)(vars + 0x144);
        move_vec.f[3]=0.0f;
        *(float *)(vars + 0x134)=FastAddRotations(*(float *)(vars + 0x134),*(float *)(vars + 0x140)*0.013089972f);
        qcopy(&basis[2],cam+0x20);
        FastVecCross(&basis[1],&up,&basis[2]);
        vec_scale_to_length(&basis[1],&basis[1],1.0f);
        FastVecCross(basis,&basis[2],&basis[1]);
        matrix_mul_vec3(&move_vec,&move_vec,basis);
        FastVecAdd(owner+0x10,*(unsigned char **)(vars + 0x120)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_try_place_at_saved_spot(owner)) follower_set_state(owner,9);
        if(!follower_has_reached_target(owner)) break;
        qcopy(&test,owner+0x10);
        test.f[3]=5.0f;
        if(fast_bsphere_check(&test,256.0f)==-1) {
            moby_release_motion_slot(owner);
            follower_set_state(owner,1);
        }
        break;
    case 9:
        qcopy(&test,owner+0x10);
        test.f[3]=5.0f;
        if(fast_bsphere_check(&test,256.0f)==-1) {
            moby_release_motion_slot(owner);
            follower_set_state(owner,1);
        }
        break;
    case 4:
        if (!*(unsigned char **)(vars + 0x120)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(vars + 0x120)+0xC0,25.0f);
        if (*(int *)(vars + 0xFC)) {
            matrix_mul_vec3(&rotated,vars+0x70,*(unsigned char **)(vars + 0x120)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,*(unsigned char **)(vars + 0x120)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if (follower_has_reached_target(owner)) {
            follower_set_state(owner,5);
            *(int *)(vars + 0x130)=math_random_int_range(300,600);
        }
        break;
    case 5:
        if (!*(unsigned char **)(vars + 0x120)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(vars + 0x120)+0xC0,5.0f);
        if (*(int *)(vars + 0xFC)) {
            matrix_mul_vec3(&rotated,vars+0x70,*(unsigned char **)(vars + 0x120)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,*(unsigned char **)(vars + 0x120)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) { moby_release_motion_slot(owner); follower_set_state(owner,1); }
        break;
    case 6:
        if (!*(unsigned char **)(vars + 0x120)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(vars + 0x120)+0xC0,10.0f);
        vec_scale_to_length(&extra_vec,*(unsigned char **)(vars + 0x120)+0xE0,0.05f);
        if (*(int *)(vars + 0xFC)) {
            matrix_mul_vec3(&rotated,vars+0x70,*(unsigned char **)(vars + 0x120)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,&extra_vec,&move_vec);
        FastVecAdd(&move_vec,*(unsigned char **)(vars + 0x120)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) { moby_release_motion_slot(owner); follower_set_state(owner,1); }
        break;
    case 3:
        target=*(unsigned char **)(vars + 0x10);
        qcopy(frame,target+0xC0);
        FastVecCross(&frame[1],frame,&zero);
        vec_scale_to_length(&frame[1],&frame[1],1.0f);
        FastVecCross(&frame[2],&frame[1],frame);
        matrix_mul_vec3(&move_vec,vars,frame);
        FastVecAdd(&move_vec,target+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        break;
    case 1:
        if(follower_has_reached_target(owner)) follower_start_random_push(owner);
        break;
    case 13:
        if(follower_has_reached_target(owner)) follower_start_push_from_target(owner);
        break;
    }
}
