#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_PAL_L17_003C7A80, the PAL copy of func_L17_003C3C50: the same C, where the periods
   D * 60 become the 50 Hz (D * 300 + 2) / 6 and the cooldown 30 becomes 25.
   Built with -G8 and -frac2-gcse-unsplit-edges: gcse inserts the zero vector's shared %hi at
   the end of the speed test's block, as GCC 2.95 does, instead of splitting the edge to
   check_clear (config/cflags.txt). */

typedef unsigned int MotionQuad __attribute__((mode(TI)));
typedef union { MotionQuad q; float f[4]; } MotionVec;
typedef struct { MotionVec header, position; } MotionAnchor;
typedef struct { unsigned char pad[0xBC], marked, tail[0x43]; } MotionMoby;
typedef struct {
    char pad[0x3E];
    unsigned short flags;
    char gap[0x50];
    int source0, source1, activeState, unused;
    int destination0, destination1;
    float timer, delay;
    int once0, once1, blocked, cooldown;
    float speed;
    int direction;
} MotionState;

extern MotionAnchor *g_path_l17_table[];
/* One macro pointer: a GP load in case 1's delay slots, absolute in case 4. */
extern char *g_moby_l17_pool MACRO_ADDR;
extern float g_anchor_move_seconds __attribute__((sda)), g_anchor_delay_seconds __attribute__((sda));
extern int fast_dec_word_timer(void *);
extern void platform_place_on_path_by_timer_pal(void *, void *, void *);
extern int platform_is_point_below(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Moves the object between two anchors when their source mobys are cleared, waiting at
   the far anchor, and stops while a forward or backward probe is blocked. */
void triggered_anchor_mover_update_pal(Moby *obj)
{
    struct { MotionVec old, delta, probe1, probe2; } frame;
    MotionState *vars = obj->pvars;
    char *target;
    MotionAnchor *anchor;

    frame.old.q = *(MotionQuad *)obj->position;
    fast_dec_word_timer(&vars->cooldown);
    switch (obj->state) {
    case 0:
        vars->speed = 0;
        vars->blocked = 0;
        vars->cooldown = 0;
        obj->state = 1;
        vars->flags |= 9;
        if (vars->destination0 != -1)
            *(MotionQuad *)obj->position = g_path_l17_table[vars->destination0]->position.q;
        else if (vars->destination1 != -1)
            *(MotionQuad *)obj->position = g_path_l17_table[vars->destination1]->position.q;
        break;
    case 1:
        if (vars->source0 != -1 && vars->destination0 != -1) {
            target = g_moby_l17_pool + (vars->source0 << 8);
            if (!target || (unsigned char)target[0x20] == 254 || (unsigned char)target[0x20] == 253
                || (unsigned char)target[0x20] == vars->activeState) {
                vars->timer = 0;
                vars->direction = 0;
                obj->state = 2;
                break;
            }
        }
        if (vars->destination0 == -1 && vars->source1 != -1 && vars->destination1 != -1) {
            target = g_moby_l17_pool + (vars->source1 << 8);
            if (!target || (unsigned char)target[0x20] == 254 || (unsigned char)target[0x20] == 253
                || (unsigned char)target[0x20] == vars->activeState) {
                vars->timer = 0;
                vars->direction = 1;
                obj->state = 2;
            }
        }
        break;
    case 2:
        if (!vars->blocked)
            vars->timer += 1.0f;
        if (vars->timer >= (g_anchor_move_seconds * 300.0f + 2.0f) * 0.16666667f)
            vars->timer = (g_anchor_move_seconds * 300.0f + 2.0f) * 0.16666667f;
        if (vars->direction == 0)
            anchor = g_path_l17_table[vars->destination0];
        else
            anchor = g_path_l17_table[vars->destination1];
        platform_place_on_path_by_timer_pal(obj, anchor, &frame.old);
        if (vars->timer >= (g_anchor_move_seconds * 300.0f + 2.0f) * 0.16666667f) {
            if (vars->once0 && !vars->direction) {
                vars->destination0 = -1;
                obj->state = 1;
            } else if (vars->once1 && vars->direction == 1) {
                vars->destination1 = -1;
                obj->state = 1;
            } else {
                obj->state = 4;
                vars->delay = 0;
            }
        }
        break;
    case 3:
        if (!vars->blocked)
            vars->timer -= 1.0f;
        if (vars->timer <= 0.0f)
            vars->timer = 0.0f;
        if (vars->direction == 0)
            anchor = g_path_l17_table[vars->destination0];
        else
            anchor = g_path_l17_table[vars->destination1];
        platform_place_on_path_by_timer_pal(obj, anchor, &frame.old);
        if (vars->timer <= 0.0f)
            obj->state = 1;
        break;
    case 4:
        vars->delay += 1.0f;
        if (vars->delay >= (g_anchor_delay_seconds * 300.0f + 2.0f) * 0.16666667f) {
            MotionMoby *source_moby;
            obj->state = 3;
            if (vars->direction == 0)
                source_moby = (MotionMoby *)((vars->source0 << 8) + (unsigned int)g_moby_l17_pool);
            else if (vars->direction == 1)
                source_moby = (MotionMoby *)((vars->source1 << 8) + (unsigned int)g_moby_l17_pool);
            else
                break;
            source_moby->marked = 0;
        }
        break;
    }
    if (vars->cooldown) {
        vars->blocked = 1;
    } else if (vars->speed < 0.0f) {
        frame.probe1.q = *(MotionQuad *)&g_hero.motion;
        if (platform_is_point_below(obj, &frame.probe1)) {
            if (!vars->cooldown)
                vars->cooldown = 25;
            vars->blocked = 1;
        } else
            goto check_clear;
    } else {
check_clear:
        frame.probe2.q = *(MotionQuad *)&g_hero.motion;
        if (!platform_is_point_below(obj, &frame.probe2))
            vars->blocked = 0;
    }
    FastVecSub(&frame.delta, obj->position, &frame.old);
    mat_combine_and_store((char *)vars + 0x50, &frame.delta, obj->rot, obj->rot);
}
