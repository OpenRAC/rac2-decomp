#include "common.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "game/collision.h"
/* PredictMineImpact_pal, the PAL copy of PredictMineImpact: the same C, where 120 becomes 100;
   0.0027222224f becomes 0.00392f. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"

typedef float ArcVector[4] __attribute__((aligned(16)));
extern int g_game_l00_mode MACRO_ADDR;
extern CollisionHit g_collision_result;
extern float g_camera_l00_position[];
extern void gfx_draw_spinning_quad_pair(void *);

/* Steps a thrown object's arc until it lands and records the impact point;
   RAC1's predict_mine_impact (overlays/shared/bolts_and_wrench.c) is the same routine. */
int PredictMineImpact_pal(char *motion, Moby *object, int mode)
{
    ArcVector position;
    ArcVector velocity;
    ArcVector previous;
    ArcVector probe;
    int timer;
    Hero *hero = &g_hero;
    int i;
    char *vars;

    if (((Hero *)hero)->state.current == HERO_STATE_STAND_STILL)
        return 0;
    if (g_game_l00_mode != GAME_MODE_PLAY)
        return 0;
    qcopy(previous, object->position);
    if (object->state == 1) {
        position[0] = FastCos(FastAddRotations(-0.36196801f, fast_arc_tan(((Hero *)hero)->facing[0], ((Hero *)hero)->facing[1]))) * 0.859039f;
        position[1] = FastSin(FastAddRotations(-0.36196801f, fast_arc_tan(((Hero *)hero)->facing[0], ((Hero *)hero)->facing[1]))) * 0.859039f;
        *(int *)&position[2] = 0;
        FastVecAdd(position, position, ((Hero *)hero)->motion.pos);
        position[2] = position[2] + 0.49082f;
        qcopy(velocity, motion);
        if (((Hero *)hero)->ground_moby != 0 && moby_get_ride(((Hero *)hero)->ground_moby) != 0 && mode != 0) {
            FastVecAdd(velocity, velocity, ((Hero *)hero)->motion.displacement);
        }
        timer = 100;
    } else {
        vars = *(char **)(*(char **)(motion + 0x30) + 0x68);
        qcopy(position, object->position);
        qcopy(velocity, motion);
        {
            short frames = *(short *)(motion + 0x34);
            int flag = *(int *)(vars + 0x50);

            timer = frames;
            if (flag != 0)
                *(short *)(motion + 0x36) = 1;
        }
    }
    {
        Hero *player = &g_hero;
        Moby *moby = ((Hero *)player)->moby;

        *(VecQuad *)probe = *(VecQuad *)moby->position;
        probe[2] = position[2];
        if (CollLine(probe, position, 0x10, moby, 0) != 0) {
            if (GetCollHitMaterial() != 0 && g_collision_result.surface > 0) {
                qcopy(motion + 0x10, g_collision_result.point.f);
            }
        }
    }
    while (fast_dec_word_timer(&timer) == 0) {
        qcopy(previous, position);
        i = 9;
        do {
            FastVecAdd(position, position, velocity);
            velocity[2] = velocity[2] - 0.00392f;
        } while (--i >= 0);
        if (CollLine(previous, position, 0x12, object, 0) == 0)
            continue;
        if (GetCollHitMaterial() == 0 && 0.0f < velocity[2])
            continue;
        if (g_collision_result.surface > 0) {
            qcopy(motion + 0x10, g_collision_result.point.f);
            break;
        }
    }
    if (timer != 0) {
        if (mode == 0) {
            if ((char *)g_collision_result.moby == 0)
                return 0;
            if (moby_get_ride((char *)g_collision_result.moby) == 0)
                return 0;
        }
        if (mode != 2 || (char *)g_collision_result.moby == 0 || moby_get_ride((char *)g_collision_result.moby) == 0) {
            gfx_add_draw_callback_first(gfx_draw_spinning_quad_pair, object);
        }
        {
            float *camera = g_camera_l00_position;
            char *impact = motion + 0x10;

            *(VecQuad *)(motion + 0x20) = *(VecQuad *)g_collision_result.normal.f;
            FastVecSub(previous, impact, camera);
            FastVecScale(previous, previous, 0.95f);
            FastVecAdd(impact, previous, camera);
        }
        return 1;
    }
    return 0;
}
