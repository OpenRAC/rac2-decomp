/* eased_mover_moby_update_pal, the PAL copy of UpdateEasedMoverMoby: the same C, where rename glow_flicker_update becomes glow_flicker_update_pal; scale state- becomes returnWait; scale state- becomes returnWait; wrap state- becomes nextWait (((int)({e}) * 5 + 2) / 6). */
#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"

typedef struct {
    u8 pad00[0x10];
    float pos[4];
    u8 mode;
    u8 index;
    u8 pad22[2];
    u8 *info;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    struct MoverState *state;
    u8 pad6C[0x2C];
    int timer;
    u8 pad9C[0x20];
    u8 triggered;
    u8 padBD[0x33];
    float rot[4];
} MoverObject;

typedef struct MoverState {
    u8 pad00[0x20];
    float motion[0x10];
    float homePos[4];
    float homeRot[4];
    int target;
    int waitDuration;
    float moveTime;
    int nextWait;
    u8 pad90[4];
    int returnWait;
    int cycles;
    float t;
    int wait;
    int cycleWait;
    int sound;
    u8 tailAC[1];
} MoverState;

typedef struct {
    u8 pad00[0x30];
    float pos[4];
    u8 pad40[0x30];
    float rot[4];
} MoverTarget;

extern u8 g_sound_state[];
extern MoverTarget *g_swamp_patrol_positions __attribute__((sda));
extern void glow_flicker_update_pal(void *, void *, int);

#define CLEAR_SOUND() { \
    int id = state->sound; \
    if (id != -1) { \
        u8 *slot = g_sound_state + id * 0x70; \
        if (*(MoverObject **)(slot + 0x88) == moby && slot[0x74]) \
            snd_stop_voice(id); \
    } \
    state->sound = -1; \
}

#define KEEP_SOUND() { \
    u8 *slot = g_sound_state + state->sound * 0x70; \
    if (*(MoverObject **)(slot + 0x88) != moby || !slot[0x74]) \
        state->sound = snd_play_from_class_bank(0, 4, moby, 0x9EA); \
}

#define INTERPOLATE() { \
    weight = 1.0f - FastCos(state->t * 3.1415927f); \
    weight *= 0.5f; \
    FastVecSub(delta, g_swamp_patrol_positions[state->target].pos, state->homePos); \
    FastVecScale(delta, delta, weight); \
    FastVecAdd(moby->pos, state->homePos, delta); \
    moby->rot[2] = math_move_angle_toward_target(state->homeRot[2], g_swamp_patrol_positions[state->target].rot[2], weight); \
    moby->rot[1] = math_move_angle_toward_target(state->homeRot[1], g_swamp_patrol_positions[state->target].rot[1], weight); \
    moby->rot[0] = math_move_angle_toward_target(state->homeRot[0], g_swamp_patrol_positions[state->target].rot[0], weight); \
}

/* Moves a platform between its home spot and a target spot. It waits, glides there, waits again and glides back, with a sound while it moves (PAL: 50 Hz timings). */
void eased_mover_moby_update_pal(MoverObject *moby)
{
    float old_pos[4] __attribute__((aligned(16)));
    float old_rot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    MoverState *state = moby->state;
    float weight;

    qcopy(old_pos, moby->pos);
    qcopy(old_rot, moby->rot);
    switch (moby->mode) {
    case 0:
        moby->flags |= 0x2000;
        state->sound = -1;
        qcopy(state->homePos, moby->pos);
        qcopy(state->homeRot, moby->rot);
        moby_set_state(moby, 1, -1);
        moby->timer = 0;
        break;
    case 1:
        CLEAR_SOUND()
        if (moby->triggered) {
            state->cycleWait = state->cycles;
            state->wait = state->waitDuration;
            moby_set_state(moby, 2, -1);
            moby->timer = *(int *)(moby->info + 0x10);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&state->wait)) {
            state->t = 0.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        state->t += 1.0f / state->moveTime;
        if (state->t > 1.0f)
            state->t = 1.0f;
        INTERPOLATE()
        if (state->t >= 1.0f) {
            if (state->nextWait == -1) {
                moby_set_state(moby, 5, -1);
            } else {
                state->wait = (((int)(state->nextWait) * 5 + 2) / 6);
                moby_set_state(moby, 4, -1);
            }
        }
        KEEP_SOUND()
        break;
    case 4:
        CLEAR_SOUND()
        if (fast_dec_word_timer(&state->wait)) {
            state->t = 1.0f;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        CLEAR_SOUND()
        if (moby->triggered) {
            state->wait = state->waitDuration;
            moby->triggered = 0;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        state->t -= 1.0f / state->moveTime;
        if (state->t < 0.0f)
            state->t = 0.0f;
        INTERPOLATE()
        if (state->t <= 0.0f) {
            if (state->cycles == -1) {
                state->wait = (((int)(state->returnWait) * 5 + 2) / 6);
                moby_set_state(moby, 7, -1);
            } else if (fast_dec_word_timer(&state->cycleWait)) {
                moby_set_byte_on_group(moby->index, 0);
                moby_set_state(moby, 1, -1);
                moby->timer = 0;
            } else {
                state->wait = (((int)(state->returnWait) * 5 + 2) / 6);
                moby_set_state(moby, 7, -1);
            }
        }
        KEEP_SOUND()
        break;
    case 7:
        CLEAR_SOUND()
        if (fast_dec_word_timer(&state->wait)) {
            state->t = 0.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    moby->triggered = 0;
    if (moby->mode < 8) {
        FastVecSub(delta, moby->pos, old_pos);
        moby_ride_from_poses(state->motion, delta, old_rot, moby->rot);
    }
    glow_flicker_update_pal(moby, state->tailAC, moby->mode >= 2);
}
