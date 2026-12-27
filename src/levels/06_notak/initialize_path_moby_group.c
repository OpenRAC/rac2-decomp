#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "vector_math.h"
#include "game/particles.h"
#include "globals/moby_entry_data.h"
/* Path group setup, motion and spacing update. This unit needs -g for division padding. */
#include "pvars/group_switch.h"
#include "structs/moby.h"
#include "pvars/path_group_member.h"

extern float g_bob_l06_amplitude __attribute__((sda));

extern unsigned short *g_moby_group_lists_l06[];
extern MobyEntryData *g_moby_pool_start_l06;
extern LevelPath *g_paths_l06[];
/* Tuning ranges, read only here. The upper bounds are read-only declarations: retail schedules
   their loads ahead of the stores before them and keeps them absolute; the lower bounds go to
   the call slots, where the assembler addresses them through $gp. */
extern int g_spawn_timer_min;
extern const int g_spawn_timer_max;
extern float g_spawn_spin_min;
extern const float g_spawn_spin_max;

/* Space the group's objects around a path and initialize their movement. */
void InitializePathMobyGroup(int group)
{
    unsigned short *entry = g_moby_group_lists_l06[group];
    LevelPath *path;
    char *last;
    GroupSwitchVars *state;
    float reciprocal, pathLength;
    int count, reverse, closed;
    if (!entry)
        return;
    state = g_moby_pool_start_l06[*entry & 0x7FFF].state;
    path = (char *)g_paths_l06[*(int *)state];
    count = 0;
    reciprocal = fast_vec_dist((char *)path->points, &path->points[1]);
    reciprocal = 1.0f / reciprocal;
    pathLength = (float)path->count;
    closed = 1;
    if (!(fast_vec_dist((char *)path->points, (char *)((u8 *)path + (path->count) * 16)) < 5.0f))
        closed = 0;
    do {
        last = (char *)&g_moby_pool_start_l06[*entry & 0x7FFF];
        count++;
    } while ((short)*entry++ >= 0);
    entry = g_moby_group_lists_l06[group];
    reverse = count - 1;
    do {
        Moby *moby = (char *)&g_moby_pool_start_l06[*entry & 0x7FFF];
        float position;
        state = moby->pvars;
        state->speed = (reciprocal * (1.0f / 60.0f)) *
                                  math_random_float_range(state->random_min, state->random_max);
        state->deceleration = (reciprocal * PER_SEC_SQ(1)) *
                                  (state->random_max - state->random_min);
        position = IntToFloat(reverse);
        reverse--;
        position = position / IntToFloat(count);
        position *= pathLength;
        state->neighbour = last;
        state->target_speed = reciprocal;
        state->path = path;
        state->loop = closed;
        state->next_speed = state->speed;
        state->start_speed = state->speed;
        state->margin = reciprocal * 3.5f;
        state->path_position = position;
        vec_clear_128((char *)state + 0x20);
        *(float *)((char *)state + 0x20) = math_random_signed_float_range(0.0f, *(float *)((char *)state + 4));
        *(float *)((char *)state + 0x28) = math_random_signed_float_range(0.0f, *(float *)((char *)state + 4));
        state->delay_length = math_random_int_range(g_spawn_timer_min, g_spawn_timer_max);
        *(float *)((char *)state + 0x4C) = math_random_angle();
        state->phase_speed = math_random_signed_float_range(g_spawn_spin_min, g_spawn_spin_max) * DEG_PER_SEC(1);
        moby->state = 1;
        moby->draw_dist = 0xFF;
        state->sound = -1;
        last = moby;
    } while ((short)*entry++ >= 0);
}

/* Advance a moving object's path and keep its spacing from the next object. */
void UpdatePathMobySpacing(Moby *moby)
{
    GroupSwitchVars *state = moby->pvars;
    Moby *next;
    float phase, pathPosition;
    int length;
    path_sample_position(state->path, state->loop,
                 moby->position, moby->rot, 0, state->path_position);
    phase = FastAddRotations(state->phase, state->phase_speed);
    state->phase = phase;
    moby->position[2] += g_bob_l06_amplitude * FastSin(phase);
    length = *((int *)state->path);
    pathPosition = state->path_position + state->speed;
    state->path_position = pathPosition;
    if ((float)length <= pathPosition)
        state->path_position = pathPosition - (float)length;
    if (state->speed > state->next_speed)
        state->speed -= state->deceleration;
    else
        state->speed += state->deceleration;
    next = state->neighbour;
    if (next && next != moby) {
        PathGroupMemberVars *other = next->pvars;
        float nextSpeed;
        float gap = other->path_position - state->path_position;
        float ownSpeed;
        if (gap < 0.0f)
            gap += (float)*((int *)state->path);
        nextSpeed = other->speed;
        ownSpeed = state->next_speed;
        if (nextSpeed < ownSpeed) {
            float difference = ownSpeed - nextSpeed;
            float deceleration = state->deceleration;
            float nextMargin = other->margin;
            float ownMargin = state->margin;
            deceleration += deceleration;
            /* The shared source line preserves the measured debug-label padding. */
            difference *= difference; if (gap < difference / deceleration + nextMargin + ownMargin) {
                other->speed = ownSpeed;
                state->next_speed = nextSpeed;
            }
        }
        if (*(unsigned char *)((state->neighbour) + 0x20) == 2 &&
            gap < state->margin * 3.0f) {
            state->start_speed = state->next_speed;
            state->next_speed = 0;
        }
        if (*(unsigned char *)((state->neighbour) + 0x20) == 3) {
            state->next_speed = state->start_speed;
            state->neighbour = *(char **)(&other->neighbour);
        }
        if (state->next_speed != 0.0f)
            return;
        if (other->speed == 0.0f)
            return;
        state->next_speed = other->speed;
    } else {
        float random = math_random_float_range(state->random_min, state->random_max);
        state->next_speed = (state->target_speed * (1.0f / 60.0f)) * random;
    }
}
