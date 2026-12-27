#include "common.h"
#include "moby_classes.h"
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
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#ifndef NULL
#define NULL 0
#endif

extern s32 g_space_ship_third_part_local_offset __attribute__((sda));

/* Keeps the three parts attached to the ship lined up with it while it is being shown at the end. */
void space_ship_align_parts_at_end(Moby *obj) {
    Moby *part ;
    u8 stack_buffer[0x10];
    u8 state1;
    u8 state2;
    u8 state3;
    void *rotated;
    SpaceShipVars *vars;

    vars = obj->pvars;
    part = ((void *)vars->child);
    if ((part != NULL) && (part->oclass == MOBY_CLASS_SPACE_SHIP_PART)) {
        state1 = part->state;
        if (state1 != MOBY_FREE) {
            if (state1 != MOBY_DELETED) {
                if (((u32)((part->next_seq) - 1) < 3) ||
                    (vars->space_ship_tilt != 0)) {
                    moby_transform_joint_to_world(obj, 1, part->position);
                } else {
                    moby_copy_joint_transform_to_object(obj, part, 1, 0);
                }
                (vars->child->anim_speed) =
                    (f32)obj->anim_speed;
            }
        }
    }

    part = vars->second_part;
    if ((part != NULL) && (part->oclass == MOBY_CLASS_SPACE_SHIP_PART_2)) {
        state2 = part->state;
        if (state2 != MOBY_FREE) {
            if (state2 != MOBY_DELETED) {
                moby_copy_joint_transform_to_object(((void *)vars->child), part, 5, 0);
            }
        }
    }

    part = vars->wreck_part;
    if ((part != NULL) && (part->oclass == MOBY_CLASS_SPACE_SHIP_PART_3)) {
        state3 = part->state;
        if (state3 != MOBY_FREE) {
            if (state3 != MOBY_DELETED) {
                if ((obj->flags ^ 1) & 1) {
                    moby_copy_joint_transform_to_object(((void *)vars->child), part, 5, 0);
                    matrix_mul_vec3(stack_buffer, &g_space_ship_third_part_local_offset,
                                  vars->wreck_part->rot_rows[0]);
                    rotated = vars->wreck_part->position;
                    FastVecAdd(rotated, rotated, stack_buffer);
                }
            }
        }
    }
}
