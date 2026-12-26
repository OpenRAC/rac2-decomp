#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
extern float g_grulch_frame_scalar __attribute__((sda));
typedef struct { char pad[0x18]; void *object; } Contact;
extern Contact g_collision_l17_result;
extern char g_rotation_template_quad[];
extern float fast_arc_tan(float,float), FastAddRotations(float,float);
extern int FloatToInt(float);
extern char *moby_get_private_value_2(void *);
extern void MobySpringTurn(void *,void *,float,float,float,float), coll_probe_ahead_of_moby_pal(void *,void *);
extern int path_push_point_away(int,void *,void *,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern void mat_build_axis_angle_rotation(void *,void *,float);
extern int moby_transform_point_and_rotation_by_parent(void *,void *,void *,void *,void *,void *);

/* Turns the creature toward its target and lets gravity pull it down onto the ground (or
   onto a moving object it lands on) (PAL: other turn rates). */
void grulch_turn_and_fall_pal(Moby *obj) {
    float rot_out[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    char *state=obj->pvars;
    char *target;
    float ground, angle, frame;
    int frames;
    if(B(obj,0x20)==4 && B(obj,0x42)==9) {
        target=*(char **)(state+0x408);
        angle=fast_arc_tan(F(target,0x10)-F(obj,0x10),F(target,0x14)-F(obj,0x14));
        angle=FastAddRotations(angle,F(state,0x414));
        MobySpringTurn(obj,state+0x410,angle,0.05f,0.3f,0.12566373f);
        frames=FloatToInt(g_grulch_frame_scalar*1024.0f);
        frame=g_grulch_frame_scalar;
        I(state,0x140)=frames;
        F(state,0x144)=frame;
        coll_probe_ahead_of_moby_pal(obj,state+0x140);
        if(I(state,0x444)!=-1) path_push_point_away(I(state,0x444),obj->position,obj->position,g_grulch_frame_scalar);
    } else if(B(obj,0x20)==5) {
        target=*(char **)(state+0x408);
        angle=fast_arc_tan(F(target,0x10)-F(obj,0x10),F(target,0x14)-F(obj,0x14));
        angle=FastAddRotations(angle,F(state,0x414));
        MobySpringTurn(obj,state+0x410,angle,0.05f,0.3f,0.12566373f);
    }
    if(I(state,0x420)) {
        *(Quad *)rot_out=0;
        moby_transform_point_and_rotation_by_parent(obj,*(void **)(state+0x420),obj->position,obj->rot,obj->position,rot_out);
        F(obj,0xf8)=rot_out[2];
    }
    F(state,0x424)+=0.008f;
    F(obj,0x18)-=F(state,0x424)-2.0f;
    ground=coll_probe_ground_height_below(obj->position,0,0.5f);
    F(obj,0x18)-=2.0f;
    if(F(obj,0x18)<ground) {
        if(g_collision_l17_result.object && moby_get_private_value_2(g_collision_l17_result.object)) I(state,0x420)=(int)g_collision_l17_result.object;
        else if(I(state,0x420)) I(state,0x420)=0;
        F(obj,0x18)=ground; F(state,0x424)=0;
        if(I(state,0x420)) {
            *(Quad *)rot=*(Quad *)obj->rot; *(Quad *)rot_out=*(Quad *)(g_rotation_template_quad);
            mat_build_axis_angle_rotation(rot_out,rot,F(obj,0xf8));
        }
    }
}
