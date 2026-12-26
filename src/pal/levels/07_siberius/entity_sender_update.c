#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/siberius_entity_sender.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern float coll_get_ground_distance_below(void *, void *, void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern unsigned char *entity_find_last_idle_member(int, int *);
extern int coll_test_point(void *, float, int, void *);
extern void entity_send_and_shrink(void *, void *, void *, int);
extern void gfx_add_draw_callback_first(void (*)(char *), void *);
extern void entity_draw_glow_disc(char *);
extern void *part_spawn_hero_relative(void *, void *, int, float, int, int, int);
typedef struct Collision1310 { char pad[0x18]; void *object; } Collision1310;
extern Collision1310 g_collision_l07_result;
extern float g_sender_delta_param __attribute__((sda));
extern int g_sender_color_pair[] __attribute__((sda));
extern int D_L07_001B0A48_gp[] SDATA(D_L07_001B0A48);
extern float g_sender_size_range[] __attribute__((sda));

/* Update the launcher state, dispatch its target effect and emit particles. */
void entity_sender_update_pal(Moby *moby)
{
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float particle_pos[4] __attribute__((aligned(16)));
    float particle_vel[4] __attribute__((aligned(16)));
    int count;
    SiberiusEntitySenderVars *vars = moby->pvars;
    unsigned char *target;
    float angle, size, speed;
    const float lift = 0.05f;
    const float turn = 0.0003490659f;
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
        if (g_collision_l07_result.object && moby_get_ride(g_collision_l07_result.object))
            vars->platform=(int)g_collision_l07_result.object;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index) || flag_is_third_pending_set(moby)) moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby) && moby->next_seq!=1) anim_start_blended_pal(moby,1,0,17);
        if (fast_dec_word_timer(&vars->timer)) {
            target=entity_find_last_idle_member(vars->group,&count);
            if (target) {
                *(VecQuad *)point_a=0;
                point_a[2]=0.7f;
                matrix_mul_vec3(point_a,point_a,moby->rot_rows);
                FastVecAdd(point_a,point_a,moby->position);
                if (!coll_test_point(point_a,0.5f,0,moby)) {
                    *(VecQuad *)point_b=0;
                    point_b[2]=0.5f;
                    FastVecAdd(point_b,point_b,moby->position);
                    entity_send_and_shrink(target,moby->position,point_b,vars->platform);
                    PlayMobySound(0,0,moby);
                    vars->timer=50;
                }
            } else if (!count) moby_set_state(moby,3,-1);
        }
        ApproachValue(&vars->fade,1.0f,0.060000002f);
        {
            float delta = g_sender_delta_param;
            delta = turn * delta;
            vars->spin = FastAddRotations(vars->spin, delta);
        }
        gfx_add_draw_callback_first(entity_draw_glow_disc,moby);
        if (moby->in_view && !math_random_int_below(5)) {
            qzero_nc(point_b); qzero_nc(point_a);
            if ((void *)vars->platform) {
                moby_transform_point_and_rotation_by_parent(moby,(void *)vars->platform,moby->position,point_a,point_b,point_a);
                FastVecSub(point_b,point_b,moby->position);
            }
            angle=math_random_angle();
            particle_pos[0]=FastCos(angle)*0.4f;
            particle_pos[1]=FastSin(angle)*0.4f;
            particle_pos[2]=0;
            FastVecAdd(particle_pos,particle_pos,moby->position);
            size=math_random_float_range(g_sender_size_range[0],g_sender_size_range[1]);
            color=FastTweenColor(D_L07_001B0A48_gp[0],g_sender_color_pair[1],math_random_float_range(0,1));
            speed=math_random_float_range(1,2);
            life=((s32)(math_random_int_range(30,60)) * 5 + 2) / 6;
            qcopy(particle_vel,point_b);
            particle_vel[2]=speed/IntToFloat(life);
            part_spawn_hero_relative(particle_pos,particle_vel,color,size,(unsigned char)life,(unsigned char)math_random_int_below(255),0);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended_pal(moby,0,0,17);
        ApproachValue(&vars->fade,0,0.060000002f);
        gfx_add_draw_callback_first(entity_draw_glow_disc,moby);
        if (moby->seq==moby->next_seq && vars->fade<=0) moby->flags|=MOBY_NO_UPDATE;
        break;
    }
}
