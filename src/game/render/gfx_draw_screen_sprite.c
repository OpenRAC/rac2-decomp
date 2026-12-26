#include "common.h"
#include "vector_math.h"
#include "structs/moby.h"
#include "structs/queued_sprite.h"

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

extern s32 GetEffectTextureDescriptor(s32);
extern void AppendRotatedSpriteQuad(f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32);

#define SPRITE_SIZE 40.0f /* pixels for a size of 1 */
#define SPRITE_TEXELS 63 /* of its texture; the last row and column are left out */
#define SPRITE_DEPTH 0xFFFFF3 /* in front of everything */

/* Draws a sprite on screen at the given position, as one image, a spread of copies, or a 2x2 tile set. */
/* rac1-decomp src/game/render/effects.c: draw_queued_sprite() */
void gfx_draw_screen_sprite(void *queued, float x, float y) {
    float scale = SPRITE_SIZE;
    QueuedSprite *sprite = (QueuedSprite *)queued;
    int texture = GetEffectTextureDescriptor(sprite->texture);
    int shape = sprite->shape;
    float angle = sprite->angle;
    float size;
    int i;

    switch (shape) {
        case SPRITE_FAN:
            for (i = 0; i < sprite->count; i++) {
                AppendRotatedSpriteQuad(x, y, scale * sprite->size, scale * sprite->size, angle, SPRITE_TEXELS,
                                           SPRITE_TEXELS, texture, SPRITE_DEPTH, sprite->color, 0, 0, 0.0f, 0.0f);
                angle = FastAddRotations(angle, sprite->angle_step);
            }
            break;
        case SPRITE_FOUR_QUARTERS: {
            float offsets[6]; /* up at 0, to the side at 4 */

            offsets[0] = FastSin(angle) * scale * sprite->size;
            offsets[1] = FastCos(angle) * scale * sprite->size;
            offsets[4] = FastCos(angle) * scale * sprite->size;
            offsets[5] = FastSin(angle) * -scale * sprite->size;

            size = sprite->size * scale;
            AppendRotatedSpriteQuad(x, y, size, size, angle, SPRITE_TEXELS, SPRITE_TEXELS, texture, SPRITE_DEPTH,
                                       sprite->color, 0, 0, 0.0f, 0.0f);

            size = sprite->size;
            size *= scale;
            AppendRotatedSpriteQuad(x + offsets[4], y + offsets[5], size, size, angle, SPRITE_TEXELS, SPRITE_TEXELS,
                                       texture, SPRITE_DEPTH, sprite->color, 1, 0, 0.0f, 0.0f);

            size = sprite->size;
            size *= scale;
            AppendRotatedSpriteQuad(x - offsets[0], y - offsets[1], size, size, angle, SPRITE_TEXELS, SPRITE_TEXELS,
                                       texture, SPRITE_DEPTH, sprite->color, 0, 1, 0.0f, 0.0f);

            size = sprite->size;
            size *= scale;
            AppendRotatedSpriteQuad(x + offsets[4] - offsets[0], y + offsets[5] - offsets[1], size, size, angle,
                                       SPRITE_TEXELS, SPRITE_TEXELS, texture, SPRITE_DEPTH, sprite->color, 1, 1, 0.0f,
                                       0.0f);
            break;
        }
        case SPRITE_ONE:
            size = sprite->size;
            size *= scale;
            AppendRotatedSpriteQuad(x, y, size, size, angle, SPRITE_TEXELS, SPRITE_TEXELS, texture, SPRITE_DEPTH,
                                       sprite->color, 0, 0, 0.5f, 0.5f);
            break;
    }
}
