/* chain_creature_follow_path_pal, the PAL copy of chain_creature_follow_path: the same C, where expr 0.016666668f becomes 0.020000001f; expr 0.0055555557f becomes 0.008f; rename func_3739C0 becomes snd_stop_voice. */
#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/chain_creature.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "globals/path_entry_data.h"
extern void func_32E480(char *, char *, int, float, float, float, int, int, int);

/* Retires the measured stage-46 record: clears the guard, drops the effect and re-tags the object. */
extern void IntegrateVerletChain(void *obj);
extern void chain_creature_update_segments(void *obj);
extern void chain_creature_update_linked(void *obj);

/* Advances the thirteen chain points one Verlet step: each moves by its damped displacement
   from its old position plus a small downward pull, and the old position takes the point's
   previous value. The damping blends 0.97 to 0.98 with the count at 0x378. */
void IntegrateVerletChain(void *object);

/* Builds the measured three-axis basis of the object and hands it to the three slots. */
void chain_creature_turn_to_face(char *obj, char *direction, float a, float b, float c);

/* The same records for stores, with the addition ordered as retail orders it there. */
/* Updates the positions and orthonormal bases of the ten enabled records. */
void chain_creature_update_segments(void *object);

/* Updates the single record selected by the state index at 0x358. */
void chain_creature_update_linked(void *object);

/* Follows the current path, steers toward its next point and releases the sound at the end. */
int chain_creature_follow_path_pal(Moby *object)
{
    ChainCreatureVars *state = object->pvars;
    float target[4], direction[4], aim[4], old[4];
    float speed, duration;

    if (!state->path) {
        if (state->sound != -1) {
            VoicePoolRow *entry = VOICE_ROW(state->sound);
            if ((char *)entry->voice.moby == object && entry->voice.state)
                snd_stop_voice(state->sound);
        }
        state->sound = -1;
        return 1;
    }
    {
        VoicePoolRow *entry = VOICE_ROW(state->sound);
        if ((char *)entry->voice.moby != object || !entry->voice.state)
            state->sound = PlayMobySound(0, 4, object);
    }
    qcopy(target, (char *)state->path + state->path_point * 16 + 16);
    speed = IntToFloat(state->links_hit);
    duration = IntToFloat(8);
    speed = math_lerp_float(15.0f, 20.0f, (speed - 2.0f) / duration);
    ApproachValue(&state->speed, speed * (0.020000001f), 0.008f);
    FastVecSub(direction, target, object->position);
    vec_scale_to_length(direction, direction, state->speed);
    FastVecAdd(object->position, object->position, direction);
    FastVecSub(old, state->aim.position, object->position);
    vec_scale_to_length(old, old, 1.0f);
    vec_scale_to_length(direction, direction, 1.0f);
    if (FastVecDot(direction, old) > 0.707f) {
        qcopy(aim, old);
        chain_creature_turn_to_face(object, (char *)aim, PAL_ACCEL(DEG(0.4f)),
                         PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(1440))));
    } else {
        qcopy(aim, direction);
        chain_creature_turn_to_face(object, (char *)aim, PAL_ACCEL(DEG(0.4f)),
                         PAL_ACCEL(DEG(0.4f)), PAL_SPEED(PER_SEC(DEG(1440))));
    }
    if (fast_vec_dist(object->position, target) < 4.0f)
        state->path_point++;
    if (state->path_point < *(int *)state->path - 1)
        return 0;
    state->path = 0;
    if (state->sound != -1) {
        VoicePoolRow *entry = VOICE_ROW(state->sound);
        if ((char *)entry->voice.moby == object && entry->voice.state)
            snd_stop_voice(state->sound);
    }
    state->sound = -1;
    return 1;
}

/* Picks the measured 3/4 code from the counter at 0x364 of the object at 0x68. */
extern void drone_kill_with_effects(char *);

extern void func_32E480(char *p, char *q, int a, float b, float c, float d, int e, int f, int g);

/* Spawns the object's jitter effect while its flag byte is set, then retires the state. */
void drone_kill_with_effects(char *obj);
