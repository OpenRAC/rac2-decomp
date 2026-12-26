#ifndef PAL_FRAMES_H
#define PAL_FRAMES_H

/* The PAL game runs at 50 frames a second and not at 60. This turns a number of frames of the USA game into the same
   time in PAL frames, rounded. */
#define PAL_FRAMES(frames) (((s32)(frames) * 5 + 2) / 6)

#endif /* PAL_FRAMES_H */
