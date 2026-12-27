#include "common.h"
#include "structs/moby.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    Vec velocity;
    Vec trail[3];
    float radius, angle, targetRadius, targetZ, radiusSpeed, spin, zSpeed, baseZ, pad60;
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
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_shard(char *), part_add_moby_glow_trail(void *);

/* Updates moby class 4509: a glowing shard that circles in place, then flies at the player, and breaks with sparks when it hits something. */
void orbiting_shard_update(Moby *moby)
{
    Vec old, delta, target;
    float speed;
    ShardState *shard = moby->pvars;

    if (g_current_game_mode_l20 == 2) {
        DeleteMoby(moby);
        return;
    }
    qcopy(old, moby->position);
    switch (moby->state) {
    case 0:
        math_step_value_toward_target(&shard->radius, &shard->radiusSpeed, shard->targetRadius, g_shard_radius_speed * PER_SEC_SQ(1), g_shard_radius_speed * PER_SEC_SQ(1), g_shard_radius_param * PER_SEC(1));
        ((float *)moby->position)[0] = FastCos(shard->angle) * shard->radius;
        ((float *)moby->position)[1] = FastSin(shard->angle) * shard->radius;
        ((float *)moby->position)[2] = 0.0f;
        FastVecAdd(moby->position, moby->position, *(char * *)&moby->parent + 0x10);
        ((float *)moby->position)[2] = old[2];
        if (math_fabs(shard->radius - shard->targetRadius) < 0.5f) {
            speed = g_shard_spin_target * DEG_PER_SEC(1);
            if (shard->reverse == 0)
                speed = -speed;
            ApproachValue(&shard->spin, speed, g_shard_spin_rate * DEG_PER_SEC_SQ(1));
            shard->angle = FastAddRotations(shard->angle, shard->spin);
            math_step_value_toward_target((float *)&moby->position[2], &shard->zSpeed, shard->targetZ, g_shard_z_speed * PER_SEC_SQ(1), g_shard_z_speed * PER_SEC_SQ(1), g_shard_z_rate * PER_SEC(1));
            if (math_fabs(((float *)moby->position)[2] - shard->targetZ) < 0.1f)
                shard->targetZ = shard->baseZ + math_random_float_range(3.0f, 8.0f);
        }
        if (fast_dec_word_timer(&shard->timer)
            && FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - ((float *)moby->position)[0], g_hero.motion.pos[1] - ((float *)moby->position)[1])) < 0.62831855f) {
            FastVecSub(shard->velocity, moby->position, old);
            shard->velocity[2] = 0.0f;
            moby_set_state(moby, 1, -1);
        } else if (subtract_integer_with_clamp(*shard->clock - g_level_frame_count_l20) >= 6) {
            FastVecSub(shard->velocity, moby->position, old);
            shard->velocity[2] = 0.0f;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 1:
        {
            float rate;

            { float z_rate = g_shard_z_rate * PER_SEC(1); math_step_value_toward_target((float *)&moby->position[2], &shard->zSpeed, shard->baseZ + 1.0f, g_shard_z_speed * PER_SEC_SQ(1), g_shard_z_speed * PER_SEC_SQ(1), z_rate); }
            rate = g_shard_length_rate * PER_SEC(1);
            FastVecSub(target, g_hero.motion.near_ground_point, moby->position);
            target[2] = 0.0f;
            vec_scale_to_length(target, target, rate);
            FastVecSub(delta, target, shard->velocity);
            vec_scale_to_length(delta, delta, g_shard_delta_length * PER_SEC_SQ(1));
            FastVecAdd(shard->velocity, shard->velocity, delta);
            vec_scale_to_length(shard->velocity, shard->velocity, rate);
            FastVecAdd(moby->position, moby->position, shard->velocity);
            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - ((float *)moby->position)[0], g_hero.motion.pos[1] - ((float *)moby->position)[1])) > (PI / 2))
                moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        {
            float length = FastVecLength(shard->velocity);

            ApproachValue(&length, g_shard_length_rate * PER_SEC(1), PER_SEC_SQ(10));
            vec_scale_to_length(shard->velocity, shard->velocity, length);
            FastVecAdd(moby->position, moby->position, shard->velocity);
            if (moby->in_view == 0) {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    FastVecSub(delta, moby->position, old);
    moby->rot[2] = fast_arc_tan(delta[0], delta[1]);
    moby->rot[1] = -fast_arc_tan(vec_length_xy(delta), delta[2]);
    moby->rot[0] = FastAddRotations(moby->rot[0], PER_SEC(DEG(180)));
    if ((g_level_frame_count_l20 & 3) == (((int)moby >> 8) & 3)) {
        int i;

        for (i = 2; i > 0; i--)
            qcopy(shard->trail[i], shard->trail[i - 1]);
        qcopy(shard->trail[0], moby->position);
    }
    if (CollLine(old, moby->position, 0, moby->parent, 0)) {
        if (g_collision_hit_l20.moby) {
            FastVecSub(target, g_camera_l20.pos, moby->position);
            vec_scale_to_length(target, target, 1.0f);
            coll_sweep_from_object(moby->parent, moby->position, 2.0f, 0x10001, shard->scale, 1.0f, 0, 1, 0);
            part_spawn_blast_effect_moby(moby, moby->position, target, 0.0f);
        } else {
            SpawnExplosion(moby->position, 0.75f, 0, 10, 20, 20, 20, 45, 0, 1, 0, 0, 0, 20.0f);
        }
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
        return;
    }
    if (moby->in_view)
        part_spawn_shard(moby);
    gfx_add_draw_callback_third(part_add_moby_glow_trail, moby);
}
