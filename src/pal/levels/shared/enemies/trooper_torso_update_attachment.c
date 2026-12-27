#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "pvars/trooper.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x384];
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
} TrooperTorsoUpdateAttachmentPart;

extern void guard_spray_flame_sprites_l09_pal(char *);
extern f32 math_approach_target_with_direction_mode(void *, void *, int, float, float,float, float);

/* Keeps the trooper's torso attached to its legs: copies colour, aims the arms and spawns flame sprays (PAL). */
void trooper_torso_update_attachment_pal(Moby *object)
{
    TrooperVars *data=object->pvars;

    float point[4] __attribute__((aligned(16)));
    int i;
    float angle;
    level_apply_colour_tint(object);
    {
        Moby *partner = data->torso;
        if (!partner || partner->oclass != MOBY_CLASS_MEGACORP_TROOPER_TORSO ||
            partner->state == MOBY_FREE || partner->state == MOBY_DELETED)
            return;
        moby_copy_color(object, partner);
    }
    level_apply_colour_tint(data->torso);
    moby_transform_joint_to_world(object,0,data->torso->position);
    math_approach_target_with_direction_mode(&data->torso->rot[2],&data->torso_turn_velocity,0,data->torso_yaw,data->move.turn_accel,data->move.turn_braking,data->move.max_turn_speed);
    data->torso->anim_speed=object->anim_speed;
    if ((unsigned)(object->state-1)<3 || object->state==16) guard_spray_flame_sprites_l09_pal(object);
    if (data->aim.found==1 && !data->is_blind) {
        moby_transform_joint_to_world(data->torso,4,point);
        FastVecSub(point,data->aim.position,point);
        angle=vec_length_xy(point);
        angle=-fast_arc_tan(angle,point[2]);
        data->torso_turn.goal[1]=fast_subtract_rotations(angle,data->torso->rot[1]);
        angle=fast_arc_tan(point[0],point[1]);
        data->torso_turn.goal[2]=fast_subtract_rotations(angle,data->torso->rot[2]);
    }
    joint_turn_update(data->torso,&data->torso_turn,3,PAL_ACCEL(0.02f),PAL_ACCEL(0.3f));
    if (!data->is_blind && (unsigned)data->torso->seq>=8 && (unsigned)data->torso->seq<11) {
        for(i=0;i<2;i++) {
            char *part=(u8 *)data+i*0x80;
            if ((data->torso->parts_left>>(i+4))&1) {
                moby_transform_joint_to_world(data->torso,i,point);
                FastVecSub(point,data->aim.position,point);
                angle=vec_length_xy(point);
                ((TrooperTorsoUpdateAttachmentPart *)part)->unk_384=-fast_arc_tan(angle,point[2]);
                angle=fast_arc_tan(point[0],point[1]);
                ((TrooperTorsoUpdateAttachmentPart *)part)->unk_388=fast_subtract_rotations(angle,data->torso->rot[2]);
                if (i) {
                    if (((TrooperTorsoUpdateAttachmentPart *)part)->unk_388 > DEG(5))
                        ((TrooperTorsoUpdateAttachmentPart *)part)->unk_388 = 0.087266475f;
                } else {
                    if (data->arm_turns[0].goal[2] < -DEG(5))
                        data->arm_turns[0].goal[2] = -DEG(5);
                }
            }
        }
    } else if (data->is_blind) {
        char *part=data;
        for(i=1;i>=0;i--,part+=0x80) {
            ((TrooperTorsoUpdateAttachmentPart *)part)->unk_384=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
            ((TrooperTorsoUpdateAttachmentPart *)part)->unk_388=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
        }
    }
    for(i=0;i<2;i++)
        joint_turn_update(data->torso,(u8 *)data+0x320+i*0x80,i+7,PAL_ACCEL(0.02f),PAL_ACCEL(0.3f));
}
