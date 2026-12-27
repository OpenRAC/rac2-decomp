#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"


/* The private data of the object, as far as this file uses it. */
typedef struct CamMoby2Vars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x2E];
    /* 0x5E */ u8 unk_5E;
} CamMoby2Vars;

extern void path_apply_move_step_copy(void *);
extern int moby_push_away_from_hit(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void coll_clamp_movement_vector(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float math_fabs(float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern int snd_set_voice_offset(int, char *);
extern CollisionHit g_collision_hit;

/* Moves a physical camera object that bumps into walls, slows down and plays a bump sound. */
int cam_moby_update_colliding(Moby *object)
{
    float delta[4];
    float direction[4];
    float scaled[4];
    float correction[4];
    float length;
    CamMoby2Vars *state = object->pvars;
    char *orientation;
    float distance, step, factor;
    int sound;

    path_apply_move_step_copy(object);
    if (moby_push_away_from_hit(object)) {
        orientation = (char *)state + 0x10;
        vec_scale_to_length(g_collision_hit.normal.f, g_collision_hit.normal.f, 1.0f);
        FastVecCross(delta, g_collision_hit.normal.f, state);
        coll_clamp_movement_vector(object, orientation, delta);
        gravity_get_up_direction(object->position, direction, 1);
        if (FastVecDot(direction, g_collision_hit.normal.f) > 0.7f) {
            distance = FastVecDot(state, g_collision_hit.normal.f);
            step = distance * 0.5f;
            if (math_fabs(step) < PER_SEC(2))
                step = 0.0f;
            vec_scale_to_length(scaled, g_collision_hit.normal.f, distance + step);
            FastVecSub(state, state, scaled);
            if (step == 0.0f) {
                length = FastVecLength(state);
                ApproachValue(&length, PER_SEC(2), PER_SEC_SQ(7));
                vec_scale_to_length(state, state, length);
                FastVecCross(correction, state, g_collision_hit.normal.f);
                factor = FastVecLength(correction) * -0.5f;
                factor /= state->unk_2C;
                vec_set_direction_with_complement(correction, correction, factor);
                quaternion_nlerp(orientation, orientation, correction, 0.1f);
            }
            if (math_fabs(distance) >= PER_SEC(2)) {
                if (state->unk_5E != 0xFF)
                    sound = PlayMobySound(state->unk_5E, 0, object);
                else
                    sound = snd_play_from_global_bank(8, 0, object);
                if (sound != -1)
                    snd_set_voice_offset(sound, (char *)state + 0x20);
            }
        } else {
            reflect_vector(state, state, g_collision_hit.normal.f);
        }
    }
    return 0;
}
