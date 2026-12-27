#include "common.h"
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

extern char g_sound_state[];
extern char g_str_object_debug_state[];
extern Cuboid *g_cuboids_l09;
extern CollisionHit g_collision_hit_l09 NOT_SDA;
extern float g_hit_test_radius __attribute__((sda));
extern void STUB_printf(void *, int, int);
extern void parts_turn_to_target_angles(void *);
extern void part_spawn_below_object(void *);
typedef struct { char pad[0x74]; u8 active; char gap[0x13]; char *owner; } SoundSlot;
#define SLOT(i) (g_sound_state + (i)*0x70)
#define SOUND_SLOT(i) ((SoundSlot *)SLOT(i))

/* Moves to the selected waypoint while ridden, then returns to its starting position. */
/* Update for moby class 3716, a moving platform. (Moves to the chosen waypoint while ridden and returns afterwards.) */
void UpdateReturningWaypointMover(Moby *object)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    char *slot;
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
                slot = SLOT(state->sound);
                if (*(char **)(slot+0x88) == object && *(u8 *)((u8 *)slot + 0x74))
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = SLOT(state->sound);
        if (*(char **)(slot+0x88) != object || !*(u8 *)((u8 *)slot + 0x74))
            state->sound = PlayMobySound(1,4,object);
        if (state->goal_cuboid != -1 && g_hero.ground_moby==object && g_hero.grounded_frames)
            moby_set_state(object,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                slot = SLOT(state->sound);
                if (*(char **)(slot+0x88) == object && *(u8 *)((u8 *)slot + 0x74))
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = SLOT(state->sound);
        if (*(char **)(slot+0x88) != object || !*(u8 *)((u8 *)slot + 0x74))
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
                slot = SLOT(state->sound);
                if (*(char **)(slot+0x88) == object && *(u8 *)((u8 *)slot + 0x74))
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        slot = SLOT(state->sound);
        if (*(char **)(slot+0x88) != object || !*(u8 *)((u8 *)slot + 0x74))
            state->sound = PlayMobySound(1,4,object);
        if (g_hero.ground_moby!=object)
            moby_set_state(object,4,-1);
        break;
    case 4: {
        if (flag_set_first_pending(object)) {
            if (state->sound != -1) {
                if (SOUND_SLOT(state->sound)->owner == object && SOUND_SLOT(state->sound)->active)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
        if (coll_test_point(object->position,0x10,object,g_hit_test_radius) && (Moby *)g_collision_hit_l09.moby)
            break;
        if (SOUND_SLOT(state->sound)->owner != object || !SOUND_SLOT(state->sound)->active)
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
