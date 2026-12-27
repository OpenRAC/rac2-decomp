#include "common.h"
#include "structs/camera.h"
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
extern int g_current_game_mode_l00 MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ u8 *unk_30;
    /* 0x34 */ s16 frames;
    /* 0x36 */ s16 unk_36;
} PredictMineImpactMotion;

/* Steps a thrown object's arc until it lands and records the impact point;
   RAC1's predict_mine_impact (overlays/shared/bolts_and_wrench.c) is the same routine. */
int PredictMineImpact_pal(PredictMineImpactMotion *motion, Moby *object, int mode)
{
    ArcVector position;
    ArcVector velocity;
    ArcVector previous;
    ArcVector probe;
    int timer;
    int i;
    char *vars;

    if (g_hero.state.current == HERO_STATE_STAND_STILL)
        return 0;
    if (g_current_game_mode_l00 != GAME_MODE_PLAY)
        return 0;
    qcopy(previous, object->position);
    if (object->state == 1) {
        position[0] = FastCos(FastAddRotations(-0.361968f, fast_arc_tan(g_hero.facing[0], g_hero.facing[1]))) * 0.859039f;
        position[1] = FastSin(FastAddRotations(-0.361968f, fast_arc_tan(g_hero.facing[0], g_hero.facing[1]))) * 0.859039f;
        position[2] = 0;
        FastVecAdd(position, position, g_hero.motion.pos);
        position[2] = position[2] + 0.49082f;
        qcopy(velocity, motion);
        if (g_hero.ground_moby != 0 && moby_get_ride(g_hero.ground_moby) != 0 && mode != 0) {
            FastVecAdd(velocity, velocity, g_hero.motion.displacement);
        }
        timer = 100;
    } else {
        vars = *(char **)(motion->unk_30 + 0x68);
        qcopy(position, object->position);
        qcopy(velocity, motion);
        {
            short frames = motion->frames;
            int flag = *(int *)(vars + 0x50);

            timer = frames;
            if (flag != 0)
                motion->unk_36 = 1;
        }
    }
    {
        Moby *moby = g_hero.moby;

        vec_copy(probe, moby->position);
        probe[2] = position[2];
        if (CollLine(probe, position, 0x10, moby, 0) != 0) {
            if (GetCollHitMaterial() != 0 && g_collision_hit_l00.surface > 0) {
                qcopy((u8 *)motion + 0x10, g_collision_hit_l00.point.f);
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
        if (g_collision_hit_l00.surface > 0) {
            qcopy((u8 *)motion + 0x10, g_collision_hit_l00.point.f);
            break;
        }
    }
    if (timer != 0) {
        if (mode == 0) {
            if ((char *)g_collision_hit_l00.moby == 0)
                return 0;
            if (moby_get_ride(g_collision_hit_l00.moby) == 0)
                return 0;
        }
        if (mode != 2 || (char *)g_collision_hit_l00.moby == 0 || moby_get_ride(g_collision_hit_l00.moby) == 0) {
            gfx_add_draw_callback_first(gfx_draw_spinning_quad_pair, object);
        }
        {
            float *camera = g_camera_l00.pos;
            char *impact = (u8 *)motion + 0x10;

            vec_copy((u8 *)motion + 0x20, g_collision_hit_l00.normal.f);
            FastVecSub(previous, impact, camera);
            FastVecScale(previous, previous, 0.95f);
            FastVecAdd(impact, previous, camera);
        }
        return 1;
    }
    return 0;
}
