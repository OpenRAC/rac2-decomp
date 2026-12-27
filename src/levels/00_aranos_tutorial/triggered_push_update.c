#include "common.h"
#include "units.h"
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
#include "pvars/triggered_push.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"

typedef struct { f32 first; f32 second; s32 flag; s32 pad; } StackArgs;
/* Waits for a trigger, then pushes the object along its heading for about 100 frames and removes it. */
void triggered_push_update(Moby *object) {
    TriggeredPushVars *state  = object->pvars;
    f32 angle ;
    f32 pi ;
    f32 ratio ;
    StackArgs args;
    s32 count;
    if (object->state == 0 && IsPointInCuboid((s32)g_hero.motion.pos, state->cuboid) != 0) {
        object->state = 1;
        state->push_count = 0;
        PlayMobySound(0, 0, object);
    }
    if (object->state == 1) {
        angle = object->rot[2];
        pi = DEG(180);
        ratio = PER_SEC(25);
        args.first = FastCos(angle + pi) * ratio;
        args.second = FastSin(object->rot[2] + pi) * ratio;
        args.flag = 0;
        FastVecAdd(object->position, object->position, &args);
        count = state->push_count + 1;
        state->push_count = count;
        if (count >= 0x65) {
            DeleteMoby(object);
        }
    }
}
