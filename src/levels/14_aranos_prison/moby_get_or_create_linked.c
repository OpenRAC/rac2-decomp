#include "common.h"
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
#include "pvars/item_seller.h"
#include "structs/moby.h"
#include "game/moby.h"

/* Returns the helper moby linked to this one, creating a new one (class 4418) if it is missing or dead. */
s8 *moby_get_or_create_linked(Moby *self) {
    ItemSellerVars *vars;
    s8 *existing;
    s8 *created;
    u8 state;

    vars = self->pvars;
    existing = ((s8 *)vars->existing);
    if (existing != 0) {
        state = (*(u8 *)((s8 *)existing + 0x20));
        if (state != 0xFE) {
            if (state != 0xFD) {
                return existing;
            }
        }
    }
    created = CreateMoby(0x1142 /* moby class 4418 */);
    ((s8 *)vars->existing) = created;
    if (created != 0) {
        (*(u16 *)((s8 *)created + 0x32)) = ((u16)self->draw_dist);
        (((Moby *)(s8 *)(((s8 *)vars->existing)))->update_dist) = self->update_dist;
        (((Moby *)(s8 *)(((s8 *)vars->existing)))->light) = ((s64)self->light);
        (((Moby *)(s8 *)(((s8 *)vars->existing)))->in_view) = 1;
        moby_copy_joint_transform_to_object(self, ((s8 *)vars->existing), 2, 0);
    }
    return ((s8 *)vars->existing);
}
