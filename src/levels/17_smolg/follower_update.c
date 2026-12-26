#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgFollowerVars {
    /* 0x00 */ u8 pad_00[0x3E];
    /* 0x3E */ u16 unk_3E;
    /* 0x40 */ u8 pad_40[0x4C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ s32 sound;
} SmolgFollowerVars;



extern SoundVoices g_sound_state;
extern char *g_moby_l17_pool;
extern float FastCos(float);
extern float FastSin(float);
extern float math_fabs(float);
extern char *moby_get_private_value_2(void *);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);

/* Steers toward the linked object and maintains its movement sound. */
void follower_l17_update(Moby *obj)
{
    float velocity[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    SmolgFollowerVars *state = obj->pvars;

    if (!obj->state) {
        state->sound = -1;
        obj->state = 1;
    }
    state->unk_8C |= 4;
    state->unk_3E |= 8;
    velocity[0] = FastCos(obj->rot[2]) * (1.0f / 15.0f);
    velocity[1] = FastSin(obj->rot[2]) * (1.0f / 15.0f);
    velocity[2] = 0;
    mat_combine_and_store((char *)state + 0x50, velocity, obj->rot, obj->rot);

    if (state->unk_90 == -1 ||
        !moby_get_private_value_2(g_moby_l17_pool + (state->unk_90 << 8))) {
        state->unk_9C = state->unk_98 * (1.0f / 60.0f);
    } else {
        moby_transform_point_and_rotation_by_parent(obj, g_moby_l17_pool + (state->unk_90 << 8),
                      obj->position, obj->rot, target, dir);
        target[2] = 0;
        FastVecSub(delta, target, obj->position);
        *(VecQuad *)target = *(VecQuad *)delta;
        dir[0] = FastCos(obj->rot[2]);
        dir[1] = FastSin(obj->rot[2]);
        dir[2] = 0;
        state->unk_9C = FastVecDot(target, dir);
    }
    velocity[0] = FastCos(obj->rot[2]) * state->unk_9C;
    velocity[1] = FastSin(obj->rot[2]) * state->unk_9C;
    velocity[2] = 0;
    mat_combine_and_store((char *)state + 0x50, velocity, obj->rot, obj->rot);
    obj->anim_speed = state->unk_9C * 14.999999f;

    if (math_fabs(obj->anim_speed) < 0.1f) {
        if (state->sound != -1) {
            VoicePoolRow *effect = VOICE_ROW(state->sound);
            if (effect->voice.moby == obj && effect->voice.state)
                snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else {
        VoicePoolRow *effect = VOICE_ROW(state->sound);
        if (effect->voice.moby != obj || !effect->voice.state)
            state->sound = PlayMobySound(0, 4, obj);
    }
}
