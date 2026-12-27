#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

extern float g_trooper_arm_shot_speed __attribute__((sda));
extern float g_trooper_attack_range __attribute__((sda));
extern int g_trooper_anim_period __attribute__((sda));
extern int enemy_check_line_of_sight(void *, int, int, int);
extern char *moby_spawn_aimed_effect(void *, void *, float, void *);

typedef struct { char gap[0x2F0]; char *parts[2]; } Parts9708;

/* Fire from a valid linked part after its timer and parent flags permit it. */
/* Fires a shot from one of the arm parts when its timer is ready. */
void trooper_fire_arm_shot(Moby *obj)
{
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    TrooperVars *state = obj->pvars;
    Moby *part;
    int close = 1;
    int side, shift;
    if (!(vec_distance_xy(obj->position, state->aim.moby->position) < g_trooper_attack_range))
        close = 0;
    if (!(int)state->torso || !FastDecTimer(&state->shot_timer))
        return;
    side = (obj->state_time / g_trooper_anim_period) & 1;
    shift = side ? 5 : 4;
    if ((state->torso->parts_left >> shift) & 1) {
        if (!enemy_check_line_of_sight(obj, 1, 0, state->shoots_up != 0))
            return;
        part = ((Parts9708 *)state)->parts[side];
        if (!part || part->oclass != MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2)
            return;
        if (part->state == MOBY_FREE)
            return;
        if (part->state == MOBY_DELETED)
            return;
        {
            state->shot_timer = g_trooper_anim_period;
            moby_transform_joint_to_world(((Parts9708 *)state)->parts[side], 0, pos);
            FastVecSub(dir, state->aim.position, pos);
            vec_scale_to_length(dir, dir, g_trooper_arm_shot_speed * PER_SEC(1));
            if (!close && !state->shoots_up) {
                if (dir[2] > PER_SEC(2))
                    dir[2] = PER_SEC(2);
                else if (dir[2] < -PER_SEC(2))
                    dir[2] = -PER_SEC(2);
            }
            vec_scale_to_length(dir, dir, g_trooper_arm_shot_speed * PER_SEC(1));
            PlayMobySound(1, 0, state->torso);
            moby_spawn_aimed_effect(obj, dir, (float)state->info.damage, pos);
        }
        return;
    }
    state->shot_timer = g_trooper_anim_period;
}
