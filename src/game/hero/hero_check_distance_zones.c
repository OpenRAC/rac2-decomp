#include "common.h"
#include "structs/path.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/math.h"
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
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern struct { s32 w0; s32 w1; s32 w2; } g_hero_moby;
extern volatile s32 g_current_game_mode;
extern LevelPath *g_paths[];


/* Checks how close a spot is to the hero and returns 2 for the near zone, 1 for the far zone or 0 for neither. */
s32 hero_check_distance_zones(Moby *object, s32 *out_hero, s32 near_index, s32 far_index, void *pos_override, f32 near_distance, f32 far_distance) {
    VecQuad position;
    f32 distance;
    s32 hero;
    LevelPath *near_zone;
    LevelPath *far_zone;

    if (pos_override != 0) {
        position = *(VecQuad *)pos_override;
    } else {
        position = *(VecQuad *)object->position;
    }
    hero = g_hero_moby.w0;
    *out_hero = hero;
    if (g_current_game_mode != GAME_MODE_PLAY) {
        return 0;
    }
    distance = vec_distance_xy(&position, hero + 0x10);
    if (near_index != -1) {
        near_zone = g_paths[near_index];
        if (point_in_path_xy(*out_hero + 0x10, near_zone->points, near_zone->count) != 0) {
            return 2;
        }
    } else {
        if (distance < near_distance) {
            return 2;
        }
    }
    if (far_index != -1) {
        far_zone = g_paths[far_index];
        if (point_in_path_xy(*out_hero + 0x10, far_zone->points, far_zone->count) != 0) {
            return 1;
        }
    } else {
        if (distance < far_distance) {
            return 1;
        }
    }
    return 0;
}
