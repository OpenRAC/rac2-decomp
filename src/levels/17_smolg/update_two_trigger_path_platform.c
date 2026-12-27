#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/two_trigger_platform.h"
#include "game/collision.h"



extern int g_level_frame_count_l17;
extern char *g_paths_l17[];
extern Moby *g_moby_pool_start_l17;
extern float g_platform_move_seconds_a __attribute__((sda));
extern float g_platform_move_seconds_b __attribute__((sda));
extern float g_platform_wait_seconds __attribute__((sda));
extern float g_platform_speed_step __attribute__((sda));
extern CollisionHit g_collision_hit_l17 NOT_SDA;
extern void platform_move_along_path_by_timer(void *, void *, void *, float);

/* Pulses the colour, then runs the two controllers: timed travel along each path, and for the
 * second one a hold, a fall and a landing. */
void UpdateTwoTriggerPathPlatform(Moby *object)
{
    Vec4 old, delta, lower, upper;
    TwoTriggerPlatformVars *state = object->pvars;
    float angle = (float)(g_level_frame_count_l17 % 150) * 0.006666667f * 2.0f * PI;

    if (angle > PI)
        angle -= 2 * PI;
    object->glow_color = FastTweenColor(0x80464646, 0x80828282, (FastSin(angle) + 1.0f) * 0.5f);
    old.q = *(VecQuad *)object->position;
    if (object->state == 0) {
        object->state = 1;
        if (state->path1 != -1)
            vec_copy(object->position, g_paths_l17[state->path1] + 16);
        else if (state->path2 != -1)
            vec_copy(object->position, g_paths_l17[state->path2] + 16);
    }
    if (state->trigger1 != -1 && state->path1 != -1) {
        Moby *trigger = &g_moby_pool_start_l17[state->trigger1];
        char *path = g_paths_l17[state->path1];

        switch (state->needs_hero) {
        case 0:
            if (!trigger || trigger->state == MOBY_FREE || trigger->state == MOBY_DELETED ||
                trigger->state == state->target) {
                state->phase = 0;
                state->needs_hero = 1;
            }
            break;
        case 1:
            state->phase += 1.0f;
            if (state->phase >= g_platform_move_seconds_a * 60.0f)
                state->phase = g_platform_move_seconds_a * 60.0f;
            platform_move_along_path_by_timer(object, path, &old, g_platform_move_seconds_a);
            if (state->phase >= g_platform_move_seconds_a * 60.0f) {
                state->wait = 0;
                state->needs_hero = 2;
            }
            break;
        case 2:
            if (state->unk_BC)
                break;
            state->wait += 1.0f;
            if (state->wait >= g_platform_wait_seconds * 60.0f) {
                state->needs_hero = 3;
                trigger->command = 0;
                state->phase = g_platform_move_seconds_a * 60.0f;
            }
            break;
        case 3:
            state->phase -= 1.0f;
            if (state->phase <= 0.0f)
                state->phase = 0;
            platform_move_along_path_by_timer(object, path, &old, g_platform_move_seconds_a);
            if (state->phase <= 0.0f)
                state->needs_hero = 0;
            break;
        }
    }
    if (state->trigger2 != -1 && state->path2 != -1) {
        char *path = g_paths_l17[state->path2];
        Moby *trigger = &g_moby_pool_start_l17[state->trigger2];
        int allow;
        float height;

        switch (state->unk_BC) {
        case 0:
            allow = 0;
            if (state->trigger1 == -1 || state->needs_hero == 2)
                allow = 1;
            if (allow) {
                int index = state->gate;

                if (index != -1 && g_moby_pool_start_l17[index].state != 3)
                    allow = 0;
                if (allow && (!trigger || trigger->state == MOBY_FREE || trigger->state == MOBY_DELETED ||
                              trigger->state == state->target)) {
                    state->phase = 0;
                    state->unk_BC = 1;
                }
            }
            break;
        case 1:
            state->phase += 1.0f;
            if (state->phase >= g_platform_move_seconds_b * 60.0f)
                state->phase = g_platform_move_seconds_b * 60.0f;
            platform_move_along_path_by_timer(object, path, &old, g_platform_move_seconds_b);
            if (state->phase >= g_platform_move_seconds_b * 60.0f) {
                state->wait = 0;
                state->unk_BC = 2;
            }
            break;
        case 2:
            state->wait += 1.0f;
            if (state->wait >= g_platform_wait_seconds * 60.0f) {
                if (!IsPointInCuboid(g_hero.motion.pos, state->cuboid)) {
                    state->unk_BC = 3;
                    snd_play_from_class_bank(1, 0, object, 0x93b);
                    trigger->command = 0;
                    state->unk_C4 = 0;
                } else {
                    state->unk_C4 -= 1.0f;
                }
            }
            break;
        case 3:
            qcopy(&lower, object->position);
            lower.f[2] -= 20.01f;
            qcopy(&upper, object->position);
            upper.f[2] += 0.5f;
            if (CollLine(&upper, &lower, 2, object, 0))
                height = g_collision_hit_l17.point.f[2];
            else
                height = 0.0f;
            if (height < object->position[2]) {
                state->unk_C4 += g_platform_speed_step * PER_SEC_SQ(1);
                object->position[2] -= state->unk_C4;
            } else {
                state->unk_C4 = 0;
                object->position[2] = height;
                state->unk_BC = 0;
                PlayMobySound(0, 0, object);
            }
            break;
        }
    }
    FastVecSub(&delta, object->position, &old);
    moby_ride_from_poses(state->ride.turn, &delta, object->rot, object->rot);
}
