#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/homing_shot.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "structs/moby_blocks.h"
extern CameraSystem g_camera_l00;
extern unsigned char g_kilonoid_weapon_index;
extern CollisionHit g_collision_hit_l00;
extern void moby_pulse_axis_scale(void *);

/* Allocate a projectile and initialize its position, velocity and random phases. */
/* Creates a homing shot and sets its start place, speed and target. */
char *homing_l00_shot_spawn(char *position, Moby *source, Moby *target)
{
    Vec4 scratch_a,scratch_b,scratch_c,scratch_d;
    Moby *object = CreateMoby(MOBY_CLASS_HOMING_SHOT_3);
    HomingShotVars *state;
    TargetInfo *info;
    float speed;
    if (object) {
        object->update_dist = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = source;
        object->state = 0;
        state = object->pvars;
        speed = (&g_weapon_table_l00[g_kilonoid_weapon_index])->shot_speed * PER_SEC(1);
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
            qcopy(object->position,(char *)g_camera_l00.pos);
            FastVecScale((char *)&scratch_a,(char *)g_camera_l00.matrix[2],-0.5f);
            FastVecAdd(object->position,object->position,&scratch_a);
            FastVecScale((char *)&scratch_b,(char *)g_camera_l00.matrix[1],-0.25f);
            FastVecAdd(object->position,object->position,&scratch_b);
            FastVecScale((char *)&scratch_c,(char *)g_camera_l00.matrix[0],0.1f);
            FastVecAdd(object->position,object->position,&scratch_c);
            FastVecScale((char *)&scratch_d,(char *)g_camera_l00.matrix[0],20.0f);
            FastVecAdd(&scratch_d,(char *)g_camera_l00.pos,&scratch_d);
            if(CollLine((char *)g_camera_l00.pos,&scratch_d,0,g_hero.moby,0)) qcopy(&scratch_d,(char *)g_collision_hit_l00.point.i);
            FastVecSub(state->velocity,&scratch_d,object->position);
            vec_scale_to_length(state->velocity,state->velocity,speed);
        } else {
            if (g_hero.item_near_wall==1) {
                vec_scale_to_length(state->velocity,source->rot_rows[1],-speed);
                qcopy(object->position,position);
            } else {
                if(target) {
                    qcopy(&scratch_a,target->position);
                    info=moby_get_target_info(target);
                    if(info) {
                        gravity_get_up_direction(target->position,&scratch_b,1);
                        FastVecScale((char *)&scratch_b,(char *)&scratch_b,info->aim_height);
                        FastVecAdd(&scratch_a,&scratch_a,&scratch_b);
                    }
                    FastVecSub(state->velocity,&scratch_a,position);
                    vec_scale_to_length(state->velocity,state->velocity,speed);
                } else vec_scale_to_length(state->velocity,source->rot_rows,speed);
                qcopy(object->position,position);
            }
        }
        state->velocity[3]=speed;
        vec_add_transformed_or_copy(state->velocity,state->velocity,position);
        moby_pulse_axis_scale(object);
        state->timer=FloatToInt(20.0f);
        { float duration = IntToFloat(state->timer);
            state->life_step=1.0f/duration; }
        object->scale=object->pclass->scale*6.0f;
        object->state=0;
        state->target=target;
        if(target) {
            info=moby_get_target_info(target);
            if(info) info->unk_1E|=0x80;
        }
        state->speed=0.0f;
        state->alpha=1.0f;
        speed=state->speed;
        state->roll_speed=math_random_float_range(speed,DEG(4));
        state->pitch_speed=math_random_float_range(speed,DEG(8));
        state->yaw_speed=math_random_float_range(speed,DEG(16));
        object->rot[0]=math_random_angle();
        object->rot[1]=math_random_angle();
        object->rot[2]=math_random_angle();
        state->angle=math_random_angle();
        state->angle_2=math_random_angle();
        state->angle_3=math_random_angle();
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
