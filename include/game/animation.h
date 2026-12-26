#ifndef GAME_ANIMATION_H
#define GAME_ANIMATION_H

/* Starting and stepping the animations of mobys. */

#include "common.h"

struct Moby;

extern void AdvanceAndDecodeAnimationFrames(void *, void *state);
extern void SetCamera5Pose(void *position, void *rotation, int mode, int duration, int flags);
extern void anim_sample_key_track(float time, float step, void *track, void *key_index, void *fraction, void *result);
extern void anim_start_blended(struct Moby *object, int animation, int frame, int rate);
extern void anim_start_blended_with_flags(void *m, int anim, int f41, int frames, int flags);
extern void anim_start_immediate(void *moby, int animation, int frame);
extern void anim_start_startup_animations(void);
extern void joint_turn_update(void *, void *, int, float, float);

#endif /* GAME_ANIMATION_H */
