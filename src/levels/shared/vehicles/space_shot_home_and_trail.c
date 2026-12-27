#include "common.h"
#include "structs/flight_motion.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/particle.h"
#include "pvars/space_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);

extern float g_turn_rate __attribute__((sda));
extern float g_turn_l05_limit __attribute__((sda));
extern float g_collision_radius_normal __attribute__((sda));
extern float g_collision_radius_alt __attribute__((sda));
extern CollisionHit g_collision_hit_l05;
/* Trail particles use byte 7 of texture record 97. */
extern u8 *g_particle_texture_table_l05[] NOT_SDA;
extern void moby_build_timer_vectors_from_matrix(void *,void *,void *,void *,float,float,float);
extern void space_shot_apply_hit(void *,void *,void *);
/* Steers the projectile, tests its lifetime and collisions, and emits its trail. */
/* Steers the shot toward its target, checks hits and lifetime, and leaves a glowing trail. */
void space_shot_home_and_trail(Moby *obj)
{
    Vec4 old, temp, delta, velocity;
    SpaceShotVars *data = obj->pvars;
    int collision, i;
    float length;
    qcopy(&old, obj->position);
    if ((void *)data->target && moby_get_motion_data(data->target)->is_active==1) {
        if (data->timer<FloatToInt(1.0f / data->step)-4) {
            length=FastVecLength(data);
            FastVecSub(data,data->target->position,obj->position);
            vec_scale_to_length(data,data,length);
        } else {
            float turn = g_turn_rate;
            if (data->is_large) {
                FastVecSub(&temp, data->target->position, obj->position);
                length = FastVecLength(data);
                vec_scale_to_length(data, &temp, length);
            } else {
                moby_build_timer_vectors_from_matrix(obj->position, data, data->target,
                                   &data->turn_velocity, turn, g_turn_l05_limit, 0.0f);
            }
        }
        temp.q = 0;
        temp.f[2] = 1.0f;
        vec_scale_to_length(obj->rot_rows, data, 1.0f);
        FastVecCross(obj->rot_rows[1], obj->rot_rows, &temp);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], 1.0f);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows);
    }
    FastVecAdd(obj->position,obj->position,data);
    if (data->is_large) {
        obj->scale+=0.025f;
        if (obj->scale>obj->pclass->scale*0.75f)
            obj->scale=obj->pclass->scale*0.75f;
    } else {
        obj->scale+=0.05f;
        if (obj->scale>obj->pclass->scale)
            obj->scale=obj->pclass->scale;
    }
    if (fast_dec_word_timer(&data->timer)) goto destroy;
    {
        if (obj->position[0]<2.0f || obj->position[0]>1021.0f ||
            obj->position[1]<2.0f || obj->position[1]>1021.0f ||
            obj->position[2]<2.0f || obj->position[2]>1021.0f) goto destroy;
        if (GetCollHitMaterial()!=6) {
            collision = 0;
            if (coll_test_point(obj->position,16,data->owner,data->is_large?g_collision_radius_alt:g_collision_radius_normal)) {
                collision = 1;
                qcopy(obj->position, g_collision_hit_l05.pushed.i);
            }
            if (collision || CollLine(&old,obj->position,16,data->owner,0)) goto impact;
        }
    }
    goto emit;
impact:
    {
        space_shot_apply_hit(obj,data,obj->position);
        snd_play_from_class_bank(7,0,obj,0xfbf);
        qcopy(obj->position,(char *)g_collision_hit_l05.point.i);
destroy:
        DeleteMoby(obj);
        return;
    }
emit:
    qcopy(&temp,&old);
    FastVecSub(&delta,obj->position,&old);
    FastVecScale(&delta,&delta,0.333f);
    for (i=3;i>=0;i--) {
        float a, b;
        Particle *effect;
        FastVecAdd(&temp,&temp,&delta);
        a = math_random_angle();
        b = math_random_angle();
        vec_build_spherical_offset(&velocity,PER_SEC(0.75f),a,b);
        if (data->is_large) {
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4fff0040,0x1fff0040,10,1,30000.0f);
            if (effect)
                effect->texture = g_particle_texture_table_l05[97][7];
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4fff2040,0x1fff2040,10,1,15000.0f);
        } else {
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4f00ffff,0x1f00ffff,10,1,30000.0f);
            if (effect)
                effect->texture = g_particle_texture_table_l05[97][7];
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4f20ffff,0x1f20ffff,10,1,15000.0f);
        }
        if (effect)
            effect->texture = g_particle_texture_table_l05[97][7];
    }
}
