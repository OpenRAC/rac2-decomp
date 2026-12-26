#include "common.h"
#include "structs/moby.h"
typedef int ProjectileQuad __attribute__((mode(TI)));
typedef union {
    ProjectileQuad q;
    float f[4];
} ProjectileVector;
extern float g_turn_rate __attribute__((sda));
extern float g_turn_l05_limit __attribute__((sda));
extern float g_collision_radius_normal __attribute__((sda));
extern float g_collision_radius_alt __attribute__((sda));
extern char g_projectile_pos_scratch[], g_projectile_target_pos[];
/* Trail particles use byte 7 of texture record 97. */
extern u8 *g_part_tex_l05_by_type[] NOT_SDA;
extern char *moby_get_motion_data(void *);
extern int FloatToInt(float);
extern float FastVecLength(void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern int fast_dec_word_timer(void *);
extern int GetCollHitMaterial(void);
extern int coll_test_point(void *, int, void *, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_build_timer_vectors_from_matrix(void *,void *,void *,void *,float,float,float);
extern void space_shot_apply_hit(void *,void *,void *);
extern int snd_play_from_class_bank(int,int,void *,int);
extern void DeleteMoby(void *);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *,float,float,float);
extern char *part_spawn_trailing_spark(void *,void *,int,int,int,int,float);
/* Steers the projectile, tests its lifetime and collisions, and emits its trail. */
/* Steers the shot toward its target, checks hits and lifetime, and leaves a glowing trail. */
void space_shot_home_and_trail(Moby *obj)
{
    ProjectileVector old, temp, delta, velocity;
    char *data = obj->pvars;
    int collision, i;
    float length;
    qcopy(&old, obj->position);
    if (*(char **)(data+0x10) && *(int *)(moby_get_motion_data(*(char **)(data+0x10))+0x110)==1) {
        if (*(int *)(data+0x18)<FloatToInt(1.0f / *(float *)(data+0x1c))-4) {
            length=FastVecLength(data);
            FastVecSub(data,*(char **)(data+0x10)+0x10,obj->position);
            vec_scale_to_length(data,data,length);
        } else {
            float turn = g_turn_rate;
            if (*(int *)(data+0x24)) {
                FastVecSub(&temp, *(char **)(data + 0x10) + 0x10, obj->position);
                length = FastVecLength(data);
                vec_scale_to_length(data, &temp, length);
            } else {
                moby_build_timer_vectors_from_matrix(obj->position, data, *(char **)(data + 0x10),
                                   data + 0x14, turn, g_turn_l05_limit, 0.0f);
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
    if (*(int *)(data+0x24)) {
        obj->scale+=0.025f;
        if (obj->scale>*(float *)(obj->pclass+0x24)*0.75f)
            obj->scale=*(float *)(obj->pclass+0x24)*0.75f;
    } else {
        obj->scale+=0.05f;
        if (obj->scale>*(float *)(obj->pclass+0x24))
            obj->scale=*(float *)(obj->pclass+0x24);
    }
    if (fast_dec_word_timer(data+0x18)) goto destroy;
    {
        if (obj->position[0]<2.0f || obj->position[0]>1021.0f ||
            obj->position[1]<2.0f || obj->position[1]>1021.0f ||
            obj->position[2]<2.0f || obj->position[2]>1021.0f) goto destroy;
        if (GetCollHitMaterial()!=6) {
            collision = 0;
            if (coll_test_point(obj->position,16,*(void **)(data+0x20),*(int *)(data+0x24)?g_collision_radius_alt:g_collision_radius_normal)) {
                collision = 1;
                qcopy(obj->position, g_projectile_pos_scratch);
            }
            if (collision || CollLine(&old,obj->position,16,*(void **)(data+0x20),0)) goto impact;
        }
    }
    goto emit;
impact:
    {
        space_shot_apply_hit(obj,data,obj->position);
        snd_play_from_class_bank(7,0,obj,0xfbf);
        qcopy(obj->position,g_projectile_target_pos);
destroy:
        DeleteMoby(obj);
        return;
    }
emit:
    qcopy(&temp,&old);
    FastVecSub(&delta,obj->position,&old);
    FastVecScale(&delta,&delta,0.3330000042915344f);
    for (i=3;i>=0;i--) {
        float a, b;
        char *effect;
        FastVecAdd(&temp,&temp,&delta);
        a = math_random_angle();
        b = math_random_angle();
        vec_build_spherical_offset(&velocity,0.01250000111758709f,a,b);
        if (*(int *)(data+0x24)) {
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4fff0040,0x1fff0040,10,1,30000.0f);
            if (effect)
                effect[2] = g_part_tex_l05_by_type[97][7];
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4fff2040,0x1fff2040,10,1,15000.0f);
        } else {
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4f00ffff,0x1f00ffff,10,1,30000.0f);
            if (effect)
                effect[2] = g_part_tex_l05_by_type[97][7];
            effect=part_spawn_trailing_spark(&temp,&velocity,0x4f20ffff,0x1f20ffff,10,1,15000.0f);
        }
        if (effect)
            effect[2] = g_part_tex_l05_by_type[97][7];
    }
}
