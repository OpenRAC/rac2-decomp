#include "common.h"
#include "game/gameplay.h"
/* Advances animation frames and decodes the current and next poses. */

typedef union AdvanceDecodeAnimationFrame {
    unsigned int word;
    unsigned char *ptr;
    float *duration;
} AdvanceDecodeAnimationFrame;
typedef struct Track {
    unsigned char pad00[0x10];
    unsigned char frames;
    unsigned char pad11[2];
    volatile unsigned char extra; /* Retail rereads this byte after testing it. */
    unsigned char pad14[8];
    AdvanceDecodeAnimationFrame data[1];
} Track;
typedef struct Model {
    unsigned char pad00[8];
    unsigned char joints;
    unsigned char pad09[0x3f];
    Track *tracks[1];
} Model;

/* Animation frame advancement and decoding. Partial views retain only fields read here. */
typedef struct AnimationState {
    short index, count;
    unsigned char active, events, currentPacked, nextPacked;
    char pad08[8];
    char *output;
    Model *model;
    unsigned char *nextModel;
    void *next;
    unsigned char currentFrame, nextFrame, currentTrack, nextTrack;
    float phase, rate, frameScale;
    char pad30[8];
    unsigned char *currentData, *nextData;
} AnimationState;
extern void level_build_data_block(AnimationState *, int, int, unsigned char *);
extern void compute_model_joint_matrices(AnimationState *);
/* Advances a moby's animation by rate times frame scale, stepping to later key frames (event
   flag 1 for a new frame, 2 for a wrap to the first one), then decodes or looks up the current
   and next poses and applies them. */
void AdvanceAndDecodeAnimationFrames(void *unused, AnimationState *state)
{
    unsigned int data;
    short duration;
    state->events = 0;
    if (state->rate != 0.0f && state->frameScale != 0.0f) {
        state->phase += state->rate * state->frameScale;
        if (state->rate > 0.0f) {
            /* Snap to exactly 1 so that rounding error does not delay the step to the next
               frame. */
            if (state->phase > 0.99f && state->phase < 1.01f)
                state->phase = 1.0f;
            while (state->phase >= 1.0f) {
                Track *nextTrack, *track;
                state->events |= 1;
                state->currentPacked = state->nextPacked;
                state->currentFrame = state->nextFrame;
                if (state->nextPacked)
                    state->currentData = state->nextData;
                state->nextFrame++;
                state->currentTrack = state->nextTrack;
                nextTrack = state->model->tracks[state->nextTrack];
                if (state->nextFrame >= nextTrack->frames) {
                    state->nextFrame = 0;
                    state->events |= 2;
                }
                state->phase = (state->phase - 1.0f) / state->frameScale;
                track = state->model->tracks[state->currentTrack];
                if (track->extra == 0xff) {
                    state->frameScale = *track->data[state->currentFrame].duration;
                } else {
                    data = track->data[state->currentFrame].word;
                    duration = *(short *)(data & 0x0fffffff);
                    if (duration == 0)
                        state->frameScale = 0.0f;
                    else
                        state->frameScale = 1.0f / duration;
                }
                state->phase *= state->frameScale;
            }
        }
    }
    if (state->currentPacked) {
        level_build_data_block(state, state->currentTrack, state->currentFrame, state->currentData);
    } else {
        Track *track = state->model->tracks[state->currentTrack];
        if (track->extra == 0xff) {
            state->currentData = track->data[state->currentFrame].ptr;
        } else {
            evaluate_moby_anim_pose((unsigned char *)(track->data + track->frames) + track->extra * 4,
                track->data[state->currentFrame].word,
                state->currentData, state->model->joints);
            FlushCache(0);
        }
    }
    if (state->nextPacked) {
        level_build_data_block(state, state->nextTrack, state->nextFrame, state->nextData);
    } else {
        Track *track = state->model->tracks[state->nextTrack];
        if (track->extra == 0xff) {
            state->nextData = track->data[state->nextFrame].ptr;
        } else {
            evaluate_moby_anim_pose((unsigned char *)(track->data + track->frames) + track->extra * 4,
                track->data[state->nextFrame].word,
                state->nextData, state->model->joints);
            FlushCache(0);
        }
    }
    compute_model_joint_matrices(state);
}
