#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntitySenderVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 platform;
    /* 0x14 */ s32 timer;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} SiberiusEntitySenderVars;

typedef unsigned int u128 __attribute__((mode(TI)));
extern float coll_get_ground_distance_below(void *, void *, void *);
extern char *moby_get_private_value_2(void *);
extern int IsPointInCuboid(void *, int);
extern int flag_is_third_pending_set(void *);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void anim_start_blended(void *, int, int, int);
extern int fast_dec_word_timer(void *);
extern unsigned char *entity_find_last_idle_member(int, int *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_point(void *, float, int, void *);
extern void entity_send_and_shrink(void *, void *, void *, int);
extern int PlayMobySound(int, int, void *);
extern float ApproachValue(void *, float, float);
extern float FastAddRotations(float, float);
extern void gfx_add_draw_callback_first(void (*)(char *), void *);
extern void entity_draw_glow_disc(char *);
extern int math_random_int_below(int);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern float math_random_float_range(float, float);
extern int FastTweenColor(int, int, float);
extern int math_random_int_range(int, int);
extern float IntToFloat(int);
extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);
typedef struct Collision1310 { char pad[0x18]; void *object; } Collision1310;
extern Collision1310 g_collision_l07_result;
extern float g_sender_delta_param __attribute__((sda));
extern int g_sender_color_pair[] __attribute__((sda));
/* The first color is GP-relative; the second uses the absolute table view. */
extern int D_L07_001B0A48_gp[] SDATA(D_L07_001B0A48);
extern float g_sender_size_range[] __attribute__((sda));
/* Update the launcher state, dispatch its target effect and emit particles. */
/* Per-frame update for moby class 3356: it waits, then looks for a group member to send off
   while giving off sparks. */
void entity_sender_update(Moby *moby)
{
    float probe_pos[4] __attribute__((aligned(16)));
    float aim_pos[4] __attribute__((aligned(16)));
    float spark_pos[4] __attribute__((aligned(16)));
    float spark_vel[4] __attribute__((aligned(16)));
    int count;
    SiberiusEntitySenderVars *vars = moby->pvars;
    unsigned char *target;
    float angle, size, speed;
    const float lift = 0.05f;
    const float turn = 0.0002908882457f;
    int color, life;
    switch (moby->state) {
    case 0:
        g_collision_l07_result.object=0;
        coll_get_ground_distance_below(moby->position,moby,moby->position);
        {
            float height = moby->position[2];
            height = lift + height;
            moby->position[2] = height;
        }
        vars->unk_20=-1;
        if (g_collision_l07_result.object && moby_get_private_value_2(g_collision_l07_result.object))
            vars->platform=(int)g_collision_l07_result.object;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion,vars->cuboid_index) || flag_is_third_pending_set(moby)) moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby) && moby->next_seq!=1) anim_start_blended(moby,1,0,20);
        if (fast_dec_word_timer(&vars->timer)) {
            target=entity_find_last_idle_member(*(int *)vars,&count);
            if (target) {
                *(u128 *)probe_pos=0;
                probe_pos[2]=0.7f;
                matrix_mul_vec3(probe_pos,probe_pos,moby->rot_rows);
                FastVecAdd(probe_pos,probe_pos,moby->position);
                if (!coll_test_point(probe_pos,0.5f,0,moby)) {
                    *(u128 *)aim_pos=0;
                    aim_pos[2]=0.5f;
                    FastVecAdd(aim_pos,aim_pos,moby->position);
                    entity_send_and_shrink(target,moby->position,aim_pos,vars->platform);
                    PlayMobySound(0,0,moby);
                    vars->timer=60;
                }
            } else if (!count) moby_set_state(moby,3,-1);
        }
        ApproachValue(&vars->unk_18,1.0f,0.05000000447f);
        {
            float delta = g_sender_delta_param;
            delta = turn * delta;
            vars->unk_1C = FastAddRotations(vars->unk_1C, delta);
        }
        gfx_add_draw_callback_first(entity_draw_glow_disc,moby);
        if (moby->in_view && !math_random_int_below(5)) {
            qzero_nc(aim_pos); qzero_nc(probe_pos);
            if ((void *)vars->platform) {
                moby_transform_point_and_rotation_by_parent(moby,(void *)vars->platform,moby->position,probe_pos,aim_pos,probe_pos);
                FastVecSub(aim_pos,aim_pos,moby->position);
            }
            angle=math_random_angle();
            spark_pos[0]=FastCos(angle)*0.4f;
            spark_pos[1]=FastSin(angle)*0.4f;
            spark_pos[2]=0;
            FastVecAdd(spark_pos,spark_pos,moby->position);
            size=math_random_float_range(g_sender_size_range[0],g_sender_size_range[1]);
            color=FastTweenColor(D_L07_001B0A48_gp[0],g_sender_color_pair[1],math_random_float_range(0,1));
            speed=math_random_float_range(1,2);
            life=math_random_int_range(30,60);
            qcopy(spark_vel,aim_pos);
            spark_vel[2]=speed/IntToFloat(life);
            part_spawn_hero_relative(spark_pos,spark_vel,color,size,(unsigned char)life,(unsigned char)math_random_int_below(255),0);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended(moby,0,0,20);
        ApproachValue(&vars->unk_18,0,0.05000000447f);
        gfx_add_draw_callback_first(entity_draw_glow_disc,moby);
        if (moby->seq==moby->next_seq && vars->unk_18<=0) moby->flags|=MOBY_NO_UPDATE;
        break;
    }
}
