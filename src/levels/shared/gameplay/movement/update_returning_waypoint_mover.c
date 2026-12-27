#include "common.h"
#include "structs/voice.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/returning_waypoint_mover.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"

extern char g_str_object_debug_state[];
extern Cuboid *g_cuboids_l09;
extern CollisionHit g_collision_hit_l09 NOT_SDA;
extern float g_hit_test_radius __attribute__((sda));
extern void STUB_printf(void *, int, int);

/* Moves to the selected waypoint while ridden, then returns to its starting position. */
/* Update for moby class 3716, a moving platform. (Moves to the chosen waypoint while ridden and returns afterwards.) */
void UpdateReturningWaypointMover(Moby *object)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    VoicePoolRow *slot;
    ReturningWaypointMoverVars *state = object->pvars;
    qcopy(old_position, object->position);
    qcopy(old_rotation, object->rot);
    switch (object->state) {
    case 0:
        vec_copy(state->home, object->position);
        state->speed *= PER_SEC(1);
        object->scale *= 1.75f;
        if (state->goal_cuboid == -1)
            STUB_printf(g_str_object_debug_state, object->oclass, object->uid);
        state->sound = -1;
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                slot = VOICE_ROW(state->sound);
                if (slot->voice.moby == object && slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = VOICE_ROW(state->sound);
        if (slot->voice.moby != object || !slot->voice.state)
            state->sound = PlayMobySound(1,4,object);
        if (state->goal_cuboid != -1 && g_hero.ground_moby==object && g_hero.grounded_frames)
            moby_set_state(object,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                slot = VOICE_ROW(state->sound);
                if (slot->voice.moby == object && slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = VOICE_ROW(state->sound);
        if (slot->voice.moby != object || !slot->voice.state)
            state->sound = PlayMobySound(0,4,object);
        FastVecSub(delta,g_cuboids_l09[state->goal_cuboid].position,object->position);
        vec_scale_to_length(delta,delta,state->speed);
        FastVecAdd(object->position,object->position,delta);
        if (fast_vec_dist(object->position,g_cuboids_l09[state->goal_cuboid].position)<=0.88f)
            moby_set_state(object,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                slot = VOICE_ROW(state->sound);
                if (slot->voice.moby == object && slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = VOICE_ROW(state->sound);
        if (slot->voice.moby != object || !slot->voice.state)
            state->sound = PlayMobySound(1,4,object);
        if (g_hero.ground_moby!=object)
            moby_set_state(object,4,-1);
        break;
    case 4: {
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                if (VOICE_ROW(state->sound)->voice.moby == object && VOICE_ROW(state->sound)->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        if (coll_test_point(object->position,0x10,object,g_hit_test_radius) && (Moby *)g_collision_hit_l09.moby)
            break;
        if (VOICE_ROW(state->sound)->voice.moby != object || !VOICE_ROW(state->sound)->voice.state)
            state->sound = PlayMobySound(0,4,object);
        FastVecSub(delta,state->home,object->position);
        vec_scale_to_length(delta,delta,state->speed);
        FastVecAdd(object->position,object->position,delta);
        if (fast_vec_dist(object->position,state->home)<=0.88f)
            moby_set_state(object,1,-1);
        break;
    }
    }
    parts_turn_to_target_angles(object);
    part_spawn_below_object(object);
    FastVecSub(delta,object->position,old_position);
    moby_ride_from_poses(&state->ride,delta,old_rotation,object->rot);
}
