#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/grulch.h"
#include "structs/vector.h"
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
    GrulchVars *state=obj->pvars;
    Moby *target;
    float ground, angle, frame;
    int frames;
    if(obj->state==4 && obj->seq==9) {
        target=(void *)state->target_408;
        angle=fast_arc_tan(target->position[0]-obj->position[0],target->position[1]-obj->position[1]);
        angle=FastAddRotations(angle,state->angle);
        MobySpringTurn(obj,&state->turn_velocity,angle,0.05f,0.3f,0.12566373f);
        frames=FloatToInt(g_grulch_frame_scalar*1024.0f);
        frame=g_grulch_frame_scalar;
        state->frames=frames;
        state->frame=frame;
        coll_probe_ahead_of_moby_pal(obj,&state->frames);
        if(state->push_path!=-1) path_push_point_away(state->push_path,obj->position,obj->position,g_grulch_frame_scalar);
    } else if(obj->state==5) {
        target=(void *)state->target_408;
        angle=fast_arc_tan(target->position[0]-obj->position[0],target->position[1]-obj->position[1]);
        angle=FastAddRotations(angle,state->angle);
        MobySpringTurn(obj,&state->turn_velocity,angle,0.05f,0.3f,0.12566373f);
    }
    if(state->ground_moby) {
        *(VecQuad *)rot_out=0;
        moby_transform_point_and_rotation_by_parent(obj,(void *)state->ground_moby,obj->position,obj->rot,obj->position,rot_out);
        obj->rot[2]=rot_out[2];
    }
    state->fall_velocity+=0.008f;
    obj->position[2]-=state->fall_velocity-2.0f;
    ground=coll_probe_ground_height_below(obj->position,0,0.5f);
    obj->position[2]-=2.0f;
    if(obj->position[2]<ground) {
        if(g_collision_l17_result.object && moby_get_private_value_2(g_collision_l17_result.object)) state->ground_moby=(int)g_collision_l17_result.object;
        else if(state->ground_moby) state->ground_moby=0;
        obj->position[2]=ground; state->fall_velocity=0;
        if(state->ground_moby) {
            *(VecQuad *)rot=*(VecQuad *)obj->rot; *(VecQuad *)rot_out=*(VecQuad *)(g_rotation_template_quad);
            mat_build_axis_angle_rotation(rot_out,rot,obj->rot[2]);
        }
    }
}
