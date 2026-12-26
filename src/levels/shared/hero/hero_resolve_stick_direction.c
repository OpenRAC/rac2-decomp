#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int InputQuad __attribute__((mode(TI)));

typedef struct {char pad[0x158];float angle;char gap[0x370-0x15c];char matrix[64];} InputCamera;
extern InputCamera g_camera_l00_state;
extern unsigned char g_cheat_flags[] __attribute__((sda));
extern float math_fabs(float);
extern float vec_length_xy(void *);
extern void divide_vector_xyz(void *,void *,float);
extern float hero_compute_aim_angle(void);
extern void matrix_mul_vec3(void *,void *,void *);
extern float fast_arc_tan(float,float);
extern float FastDiffRots(float,float);
extern float FastAddRotations(float,float);

/* Resolve stick input into a camera-relative movement direction and target speed. */
void hero_resolve_stick_direction(int mode,float scale) {
    struct { float x,y,z,w; } stick __attribute__((aligned(16)));
    float z[4] __attribute__((aligned(16)));
    float angle,y;
    int dir;
    stick.y=g_hero.stick_y;stick.x=g_hero.stick_x;
    if(mode==1) {
        if(math_fabs(stick.y)>0.7f && math_fabs(stick.x)<0.12f) stick.x=0.0f;
        if(math_fabs(stick.x)>0.7f && math_fabs(stick.y)<0.12f) stick.y=0.0f;
    }
    {float length=vec_length_xy(&stick);if(length>1.0f) divide_vector_xyz(&stick,&stick,length);}
    y=stick.y;
    if(stick.x==0.0f && y==0.0f) {
        g_hero.target_speed=0.0f;
        if(g_hero.gravity_mode) g_hero.motion.move_yaw=hero_compute_aim_angle();else g_hero.motion.move_yaw=g_hero.motion.rot[2];
        *(InputQuad *)z=0;z[0]=1.0f;
        matrix_mul_vec3(g_hero.motion.move_dir,z,g_hero.moby->rot_rows);
    } else {
        g_hero.motion.move_yaw=fast_arc_tan(-y,-stick.x);
        if(g_hero.locked_on) {
            angle=fast_arc_tan(g_hero.stick_x,g_hero.stick_y);dir=2;
            if(FastDiffRots(angle,1.5707964897155762f)<0.7853982448577881f) dir=3;
            else if(FastDiffRots(angle,0.0f)<0.7853982448577881f) dir=1;
            else if(FastDiffRots(angle,3.1415929794311523f)<0.7853982448577881f) dir=0;
            g_hero.strafe_anim_state=dir;
            if(dir==3 && g_hero.stick_magnitude>0.15f) g_hero.lock_no_strafe=1;else g_hero.lock_no_strafe=0;
        }
        g_hero.motion.move_yaw=FastAddRotations(g_hero.motion.move_yaw,g_camera_l00_state.angle);
        {float x=stick.x,y=stick.y;stick.y=-x;stick.x=-y;stick.z=stick.w=0.0f;if(g_cheat_flags[0]) stick.y=x;}
        matrix_mul_vec3(g_hero.motion.move_dir,&stick,g_camera_l00_state.matrix);
        g_hero.target_speed=scale*vec_length_xy(&stick);
    }
}
