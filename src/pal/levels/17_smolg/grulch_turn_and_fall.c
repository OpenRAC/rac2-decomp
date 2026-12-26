#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "structs/collision.h"

#include "structs/moby.h"
#include "pvars/grulch.h"
#include "structs/vector.h"
extern float g_grulch_frame_scalar __attribute__((sda));
extern CollisionHit g_collision_l17_result;
extern char g_rotation_template_quad[];
extern void MobySpringTurn(void *,void *,float,float,float,float), coll_probe_ahead_of_moby_pal(void *,void *);
extern void mat_build_axis_angle_rotation(void *,void *,float);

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
        MobySpringTurn(obj,&state->turn_velocity,angle,0.05f,0.3f,PAL_SPEED(PER_SEC(DEG(360))));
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
        MobySpringTurn(obj,&state->turn_velocity,angle,0.05f,0.3f,PAL_SPEED(PER_SEC(DEG(360))));
    }
    if(state->ground_moby) {
        *(VecQuad *)rot_out=0;
        moby_transform_point_and_rotation_by_parent(obj,(void *)state->ground_moby,obj->position,obj->rot,obj->position,rot_out);
        obj->rot[2]=rot_out[2];
    }
    state->fall_velocity+=PAL_ACCEL(PER_SEC_SQ(20));
    obj->position[2]-=state->fall_velocity-2.0f;
    ground=coll_probe_ground_height_below(obj->position,0,0.5f);
    obj->position[2]-=2.0f;
    if(obj->position[2]<ground) {
        if(g_collision_l17_result.moby && moby_get_ride(g_collision_l17_result.moby)) state->ground_moby=(int)g_collision_l17_result.moby;
        else if(state->ground_moby) state->ground_moby=0;
        obj->position[2]=ground; state->fall_velocity=0;
        if(state->ground_moby) {
            vec_copy(rot, obj->rot); vec_copy(rot_out, (g_rotation_template_quad));
            mat_build_axis_angle_rotation(rot_out,rot,obj->rot[2]);
        }
    }
}
