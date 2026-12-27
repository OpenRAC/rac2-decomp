#include "common.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "structs/vector.h"
#include "structs/flight_motion.h"
#include "game/gameplay.h"
extern CameraSystem g_camera;
extern void follower_clamp_range_spawn_sparks_pal(unsigned char *);
extern void follower_check_hazard_contact_pal(unsigned char *);
extern void follower_move_toward_target(unsigned char *);
extern s64 follower_try_place_at_saved_spot(unsigned char *);
extern void follower_start_random_push_pal(unsigned char *);
extern void follower_start_push_from_target_pal(unsigned char *);

/* Per-frame follower movement: applies velocity, clamps, then steers toward its target by state
   (PAL: 50 Hz timings). */
void follower_update_l05_pal(Moby *owner)
{
    Vec4 move_vec, extra, frame[3], zero, up, basis[3], test, rotated;
    FlightMotion *vars = moby_get_motion_data(owner);
    Camera *cam;
    unsigned char *target;
    float sign;
    if (!vars) return;
    zero.q = 0;
    up.q = 0;
    zero.f[2] = 1.0f;
    up.f[0] = 1.0f;
    qcopy(vars->last_position,owner->position);
    if (follower_get_state(owner) != 8)
        FastVecAdd(owner->position,vars->velocity,owner->position);
    follower_clamp_range_spawn_sparks_pal(owner);
    follower_check_hazard_contact_pal(owner);
    follower_move_toward_target(owner);
    follower_limit_speed(owner);
    UpdateBankedOrientation(owner);
    cam = g_camera.current;
    switch(follower_get_state(owner)) {
    case 7:
        vec_scale_to_length(&move_vec,*(unsigned char **)(&vars->target)+0xC0,-50.0f);
        FastVecAdd(&move_vec,*(unsigned char **)(&vars->target)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) {
            follower_set_state(owner,8);
            vars->state_timer=750;
            sign = (rand()&1) ? -1.0f : 1.0f;
            vars->circle_direction=sign;
            vars->circle_angle=sign < 0.0f ? 1.5707964f : -1.5707964f;
            vars->circle_radius=math_random_float_range(5.0f,15.0f);
        }
        break;
    case 8:
        move_vec.f[2]=0.0f;
        move_vec.f[0]=FastSin(vars->circle_angle)*vars->circle_radius;
        move_vec.f[1]=-FastCos(vars->circle_angle)*vars->circle_radius;
        move_vec.f[3]=0.0f;
        vars->circle_angle=FastAddRotations(vars->circle_angle,vars->circle_direction*0.015707966f);
        qcopy(&basis[2],cam->basis[2]);
        FastVecCross(&basis[1],&up,&basis[2]);
        vec_scale_to_length(&basis[1],&basis[1],1.0f);
        FastVecCross(basis,&basis[2],&basis[1]);
        matrix_mul_vec3(&move_vec,&move_vec,basis);
        FastVecAdd(owner->position,*(unsigned char **)(&vars->target)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_try_place_at_saved_spot(owner)) follower_set_state(owner,9);
        if(!follower_has_reached_target(owner)) break;
        qcopy(&test,owner->position);
        test.f[3]=5.0f;
        if(fast_bsphere_check(&test,256.0f)==-1) {
            moby_release_motion_slot(owner);
            follower_set_state(owner,1);
        }
        break;
    case 9:
        qcopy(&test,owner->position);
        test.f[3]=5.0f;
        if(fast_bsphere_check(&test,256.0f)==-1) {
            moby_release_motion_slot(owner);
            follower_set_state(owner,1);
        }
        break;
    case 4:
        if (!*(unsigned char **)(&vars->target)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(&vars->target)+0xC0,25.0f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(&rotated,vars->side_offset,*(unsigned char **)(&vars->target)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,*(unsigned char **)(&vars->target)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if (follower_has_reached_target(owner)) {
            follower_set_state(owner,5);
            vars->state_timer=PAL_FRAMES(math_random_int_range(300,600));
        }
        break;
    case 5:
        if (!*(unsigned char **)(&vars->target)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(&vars->target)+0xC0,5.0f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(&rotated,vars->side_offset,*(unsigned char **)(&vars->target)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,*(unsigned char **)(&vars->target)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) { moby_release_motion_slot(owner); follower_set_state(owner,1); }
        break;
    case 6:
        if (!*(unsigned char **)(&vars->target)) { moby_release_motion_slot(owner); follower_set_state(owner,1); break; }
        vec_scale_to_length(&move_vec,*(unsigned char **)(&vars->target)+0xC0,10.0f);
        vec_scale_to_length(&extra,*(unsigned char **)(&vars->target)+0xE0,0.05f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(&rotated,vars->side_offset,*(unsigned char **)(&vars->target)+0xC0);
            FastVecAdd(&move_vec,&rotated,&move_vec);
        }
        FastVecAdd(&move_vec,&extra,&move_vec);
        FastVecAdd(&move_vec,*(unsigned char **)(&vars->target)+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        if(follower_has_reached_target(owner)) { moby_release_motion_slot(owner); follower_set_state(owner,1); }
        break;
    case 3:
        target=*(unsigned char **)(&vars->leader);
        qcopy(frame,target+0xC0);
        FastVecCross(&frame[1],frame,&zero);
        vec_scale_to_length(&frame[1],&frame[1],1.0f);
        FastVecCross(&frame[2],&frame[1],frame);
        matrix_mul_vec3(&move_vec,vars,frame);
        FastVecAdd(&move_vec,target+0x10,&move_vec);
        follower_set_push_vector(owner,&move_vec);
        break;
    case 1:
        if(follower_has_reached_target(owner)) follower_start_random_push_pal(owner);
        break;
    case 13:
        if(follower_has_reached_target(owner)) follower_start_push_from_target_pal(owner);
        break;
    }
}
