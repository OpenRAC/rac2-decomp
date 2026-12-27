#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */


extern CameraSystem g_camera;
#define EAR_PART 0.75f /* only this far towards what is hit */
#define COLL_NO_SHAPES 0x2 /* of mobys only triangles, not the balls and other shapes that some have instead */
#define COLL_SKIPS_OPEN 0x80 /* not the triangles marked with 0x80, which let the camera and sounds through */
#define COLL_SOUND (COLL_NO_SHAPES | COLL_SKIPS_OPEN) /* what stops a sound */

/* Tests whether something blocks the line between a sound and a listener point. */
/* rac1-decomp src/game/audio/sound.c: test_voice_occlusion() */
int snd_test_occlusion(SoundVoice *voice, void *ear) {
    float end[4];

    FastVecSub(end, &voice->position, g_camera.pos);
    FastVecScale(end, end, EAR_PART);
    clamp_vector_length(end, end, 64.0f);
    FastVecAdd(end, end, g_camera.pos);
    return CollLine(ear, end, COLL_SOUND, (int)voice->moby, 0);
}
