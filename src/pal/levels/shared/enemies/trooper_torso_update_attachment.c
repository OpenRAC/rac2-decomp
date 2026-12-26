#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
extern void level_apply_colour_tint(char *);
extern void moby_copy_color(char *, char *);
extern void trooper_draw_flame_sprays_pal(char *);
extern f32 math_approach_target_with_direction_mode(void *, void *, int, float, float,float, float);
extern void FastVecSub(void *, void *,void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(char *,void *, int, float, float);
extern float math_random_float_range(float, float);

/* Keeps the trooper's torso attached to its legs: copies colour, aims the arms and spawns flame sprays (PAL). */
void trooper_torso_update_attachment_pal(Moby *object)
{
    TrooperVars *data=object->pvars;

    float v[4] __attribute__((aligned(16)));
    int i;
    float angle;
    level_apply_colour_tint(object);
    {
        char *partner = data->torso;
        if (!partner || *(short *)(partner + 0xAA) != 0xD0E ||
            *(unsigned char *)(partner + 0x20) == 254 || *(unsigned char *)(partner + 0x20) == 253)
            return;
        moby_copy_color(object, partner);
    }
    level_apply_colour_tint(data->torso);
    moby_transform_joint_to_world(object,0,data->torso->position);
    math_approach_target_with_direction_mode(&data->torso->rot[2],&data->torso_turn_velocity,0,data->torso_yaw,data->move.turn_accel,data->move.turn_braking,data->move.max_turn_speed);
    data->torso->anim_speed=object->anim_speed;
    if ((unsigned)(object->state-1)<3 || object->state==16) trooper_draw_flame_sprays_pal(object);
    if (data->aim.found==1 && !data->is_blind) {
        moby_transform_joint_to_world(data->torso,4,v);
        FastVecSub(v,data->aim.position,v);
        angle=vec_length_xy(v);
        angle=-fast_arc_tan(angle,v[2]);
        data->torso_turn.goal[1]=fast_subtract_rotations(angle,data->torso->rot[1]);
        angle=fast_arc_tan(v[0],v[1]);
        data->torso_turn.goal[2]=fast_subtract_rotations(angle,data->torso->rot[2]);
    }
    moby_update_eased_node(data->torso,&data->torso_turn,3,0.028800001f,0.43200004f);
    if (!data->is_blind && (unsigned)data->torso->seq>=8 && (unsigned)data->torso->seq<11) {
        for(i=0;i<2;i++) {
            char *part=(u8 *)data+i*0x80;
            if ((data->torso->parts_left>>(i+4))&1) {
                moby_transform_joint_to_world(data->torso,i,v);
                FastVecSub(v,data->aim.position,v);
                angle=vec_length_xy(v);
                *(float *)(part + 0x384)=-fast_arc_tan(angle,v[2]);
                angle=fast_arc_tan(v[0],v[1]);
                *(float *)(part + 0x388)=fast_subtract_rotations(angle,data->torso->rot[2]);
                if (i) {
                    if (*(float *)(part + 0x388) > 0.087266475f)
                        *(float *)(part + 0x388) = 0.087266475f;
                } else {
                    if (data->arm_turns[0].goal[2] < -0.087266475f)
                        data->arm_turns[0].goal[2] = -0.087266475f;
                }
            }
        }
    } else if (data->is_blind) {
        char *part=data;
        for(i=1;i>=0;i--,part+=0x80) {
            *(float *)(part + 0x384)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
            *(float *)(part + 0x388)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
        }
    }
    for(i=0;i<2;i++)
        moby_update_eased_node(data->torso,(u8 *)data+0x320+i*0x80,i+7,0.028800001f,0.43200004f);
}
