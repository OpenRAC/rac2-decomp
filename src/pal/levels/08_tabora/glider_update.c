#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/collision.h"

#include "pvars/glider.h"
#include "structs/moby.h"
#include "structs/hero.h"


extern u8 g_inventory_have_flags[] __attribute__((sda));
extern RequestQueue g_request_queue_l08;
extern s32 g_current_game_mode_l08[] __attribute__((sda));
extern s32 g_glider_flag_table[] __attribute__((sda));
extern Cuboid *g_cuboids_l08[] __attribute__((sda));
extern void part_spawn_sparkles_and_glow_rings_pal(u8 *);
extern void hero_reset_position_and_direction_pal(u8 *, u8 *, s32, s32);
extern void value_set_entry_by_index_pal(s32, s32);

/* Updates the Glider moby (class 3675): it rises into place, turns slowly, and when the hero is near it plays a sound and removes itself (PAL version). */
void glider_update_pal(Moby *self) {
    GliderVars *state = self->pvars;
    u8 *box_entry;

    switch (self->state) {
    case 0:
        if (g_inventory_have_flags[13] != 0) {
            DeleteMoby(self);
            break;
        }
        self->position[2] = self->position[2] + 0.75f;
        self->scale = self->pclass->scale * 1.5f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        self->rot[2] = FastAddRotations(self->rot[2], PAL_SPEED(DEG_PER_SEC(270)));
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0) {
            if (req_push_queue(&g_request_queue_l08, 0x5B) != 0) {
                req_launch_queued(&g_request_queue_l08);
                self->state = 2;
            }
        }
        if (self->in_view != 0)
            part_spawn_sparkles_and_glow_rings_pal(self);
        break;
    case 2:
        g_glider_flag_table[10] = 1;
        if (g_current_game_mode_l08[0] == 2) {
            self->in_view = 0;
            self->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two() != 0)
            break;
        g_glider_flag_table[10] = 0;
        self->in_view = 1;
        box_entry = g_cuboids_l08[0];
        self->flags &= ~MOBY_HIDDEN;
        box_entry += state->cuboid * 0x80;
        hero_reset_position_and_direction_pal(box_entry + 0x30, box_entry + 0x70, 0, 1);
        help_unlock_entry(0x15);
        value_set_entry_by_index_pal(0x122B, -1);
        MemcardSave(0, -1);
        DeleteMoby(self);
        break;
    }
}
