#ifndef GAME_ANIMATION_H
#define GAME_ANIMATION_H

/* Starting and stepping the animations of mobys. */

#include "common.h"

struct Moby;
struct UiKeyframes;
struct MoveController;

extern void AdvanceAndDecodeAnimationFrames(void *, void *state);
extern void SetCamera5Pose(void *position, void *rotation, int mode, int duration, int flags);
extern int anim_copy_entry_data(struct Moby *source, int row_index, int entry_index, void *dest);
extern void anim_sample_key_track(float time, float step, void *track, void *key_index, void *fraction, void *result);
extern void anim_start_blended(struct Moby *object, int animation, int frame, int rate);
extern void anim_start_blended_with_flags(void *m, int anim, int f41, int frames, int flags);
extern void anim_start_immediate(void *moby, int animation, int frame);
extern void anim_start_startup_animations(void);
extern void joint_turn_set_cheat_scale(void *, void *, int, int, float);
extern void joint_turn_update(void *, void *, int, float, float);
extern void keyframes_set_tangents(struct UiKeyframes *widget, int index, float first, float second);
extern void anim_choose_next(struct Moby *obj);
extern void anim_start_object_at_frame(int seq, int frame);
extern void anim_sync_second_to_main(void);
extern void anim_update_foot_tilt_angles(struct Moby *self, struct MoveController *ctl, float x);
extern void companion_update_carry_anim(void);

#endif /* GAME_ANIMATION_H */
