#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/collision.h"

#include "structs/hero.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    Vec velocity;
    Vec trail[3];
    float radius, angle, target_radius, target_z, radius_speed, spin, z_speed, base_z, pad60;
    int timer;
    int reverse;
    int *clock;
    float scale;
} ShardState;
extern int g_current_game_mode_l20;
extern CollisionHit g_collision_hit_l20;
extern int g_level_frame_count_l20;
extern float g_shard_radius_speed __attribute__((sda)), g_shard_radius_param __attribute__((sda));
extern float g_shard_spin_target __attribute__((sda)), g_shard_spin_rate __attribute__((sda));
extern float g_shard_z_speed __attribute__((sda)), g_shard_z_rate __attribute__((sda));
extern float g_shard_delta_length __attribute__((sda)), g_shard_length_rate __attribute__((sda));
extern CameraSystem g_camera_l20;
extern int coll_sweep_from_object(void *, void *, float, float, int, float, int, int, int);
extern char *part_spawn_blast_effect_moby_pal(void *, void *, void *, float);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void part_spawn_shard_pal(char *), part_add_moby_glow_trail(void *);

/* Updates moby class 4509: a glowing shard that circles in place, then flies at the player, and breaks with sparks when it hits something. */
void orbiting_shard_update_pal(Moby *obj)
{
    Vec old, delta, target;
    float speed;
    ShardState *shard = *(ShardState **)(((unsigned char *)obj) + 0x68);

    if (g_current_game_mode_l20 == 2) {
        DeleteMoby(obj);
        return;
    }
    qcopy(old, ((unsigned char *)obj) + 0x10);
    switch (((unsigned char *)obj)[0x20]) {
    case 0:
        math_step_value_toward_target(&shard->radius, &shard->radius_speed, shard->target_radius, g_shard_radius_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_shard_radius_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_shard_radius_param * PAL_SPEED(PER_SEC(1)));
        ((float *)(((unsigned char *)obj) + 0x10))[0] = FastCos(shard->angle) * shard->radius;
        ((float *)(((unsigned char *)obj) + 0x10))[1] = FastSin(shard->angle) * shard->radius;
        ((float *)(((unsigned char *)obj) + 0x10))[2] = 0.0f;
        FastVecAdd(((unsigned char *)obj) + 0x10, ((unsigned char *)obj) + 0x10, *(char **)(((unsigned char *)obj) + 0xB8) + 0x10);
        ((float *)(((unsigned char *)obj) + 0x10))[2] = old[2];
        if (math_fabs(shard->radius - shard->target_radius) < 0.5f) {
            speed = g_shard_spin_target * PAL_SPEED(DEG_PER_SEC(1));
            if (shard->reverse == 0)
                speed = -speed;
            ApproachValue(&shard->spin, speed, g_shard_spin_rate * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
            shard->angle = FastAddRotations(shard->angle, shard->spin);
            math_step_value_toward_target((float *)(((unsigned char *)obj) + 0x18), &shard->z_speed, shard->target_z, g_shard_z_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_shard_z_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_shard_z_rate * PAL_SPEED(PER_SEC(1)));
            if (math_fabs(((float *)(((unsigned char *)obj) + 0x10))[2] - shard->target_z) < 0.1f)
                shard->target_z = shard->base_z + math_random_float_range(3.0f, 8.0f);
        }
        if (fast_dec_word_timer(&shard->timer)
            && FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.pos[0] - ((float *)(((unsigned char *)obj) + 0x10))[0], g_hero.motion.pos[1] - ((float *)(((unsigned char *)obj) + 0x10))[1])) < 0.62831855f) {
            FastVecSub(shard->velocity, ((unsigned char *)obj) + 0x10, old);
            shard->velocity[2] = 0.0f;
            moby_set_state(obj, 1, -1);
        } else if (subtract_integer_with_clamp(*shard->clock - g_level_frame_count_l20) >= 6) {
            FastVecSub(shard->velocity, ((unsigned char *)obj) + 0x10, old);
            shard->velocity[2] = 0.0f;
            moby_set_state(obj, 2, -1);
        }
        break;
    case 1:
        {
            float rate;

            { float z_rate = g_shard_z_rate * PAL_SPEED(PER_SEC(1)); math_step_value_toward_target((float *)(((unsigned char *)obj) + 0x18), &shard->z_speed, shard->base_z + 1.0f, g_shard_z_speed * PAL_ACCEL(PER_SEC_SQ(1)), g_shard_z_speed * PAL_ACCEL(PER_SEC_SQ(1)), z_rate); }
            rate = g_shard_length_rate * PAL_SPEED(PER_SEC(1));
            FastVecSub(target, g_hero.motion.near_ground_point, ((unsigned char *)obj) + 0x10);
            target[2] = 0.0f;
            vec_scale_to_length(target, target, rate);
            FastVecSub(delta, target, shard->velocity);
            vec_scale_to_length(delta, delta, g_shard_delta_length * PAL_ACCEL(PER_SEC_SQ(1)));
            FastVecAdd(shard->velocity, shard->velocity, delta);
            vec_scale_to_length(shard->velocity, shard->velocity, rate);
            FastVecAdd(((unsigned char *)obj) + 0x10, ((unsigned char *)obj) + 0x10, shard->velocity);
            if (FastDiffRots(obj->rot[2], fast_arc_tan(g_hero.motion.pos[0] - ((float *)(((unsigned char *)obj) + 0x10))[0], g_hero.motion.pos[1] - ((float *)(((unsigned char *)obj) + 0x10))[1])) > (PI / 2))
                moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        {
            float length = FastVecLength(shard->velocity);

            ApproachValue(&length, g_shard_length_rate * PAL_SPEED(PER_SEC(1)), PAL_ACCEL(PER_SEC_SQ(10)));
            vec_scale_to_length(shard->velocity, shard->velocity, length);
            FastVecAdd(((unsigned char *)obj) + 0x10, ((unsigned char *)obj) + 0x10, shard->velocity);
            if (((unsigned char *)obj)[0x31] == 0) {
                DeleteMoby(obj);
                return;
            }
        }
        break;
    }
    FastVecSub(delta, ((unsigned char *)obj) + 0x10, old);
    obj->rot[2] = fast_arc_tan(delta[0], delta[1]);
    obj->rot[1] = -fast_arc_tan(vec_length_xy(delta), delta[2]);
    obj->rot[0] = FastAddRotations(obj->rot[0], PAL_SPEED(PER_SEC(DEG(180))));
    if ((g_level_frame_count_l20 & 3) == (((int)obj >> 8) & 3)) {
        int i;

        for (i = 2; i > 0; i--)
            qcopy(shard->trail[i], shard->trail[i - 1]);
        qcopy(shard->trail[0], ((unsigned char *)obj) + 0x10);
    }
    if (CollLine(old, ((unsigned char *)obj) + 0x10, 0, *(void **)(((unsigned char *)obj) + 0xB8), 0)) {
        if (g_collision_hit_l20.moby) {
            FastVecSub(target, g_camera_l20.pos, ((unsigned char *)obj) + 0x10);
            vec_scale_to_length(target, target, 1.0f);
            coll_sweep_from_object(*(void **)(((unsigned char *)obj) + 0xB8), ((unsigned char *)obj) + 0x10, 2.0f, shard->scale, 0x10001, 1.0f, 0, 1, 0);
            part_spawn_blast_effect_moby_pal(obj, ((unsigned char *)obj) + 0x10, target, 0.0f);
        } else {
            SpawnExplosion_pal(((unsigned char *)obj) + 0x10, 0, 10, 20, 20, 20, 45, 0, 0.75f, 20.0f, 1, 0, 0, 0);
        }
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        return;
    }
    if (((unsigned char *)obj)[0x31])
        part_spawn_shard_pal(obj);
    gfx_add_draw_callback_third(part_add_moby_glow_trail, obj);
}
