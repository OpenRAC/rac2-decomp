#include "common.h"
#include "enums/text_id_us2.h"
#include "enums/item_id.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "structs/particle.h"
#include "pvars/glider.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/save.h"
#include "game/ui.h"
#include "globals/screen_width.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "game/particles.h"

/* the 16-byte block at Ent+0x10 the driver works on */

/* the entry's sound handle and both of the moby's own handles are released */
/* the countdown runs while the entry is flagged, then the timer field saturates */
/* EE ABI interleaving of (f32 *, f32 *, s32, f32, f32, f32, f32): each bank keeps its order. */

/* 128-bit copies reach lq/sq only through TImode. */

extern u8 g_has_levitator[] __attribute__((sda));
extern RequestQueue g_request_queue_l08;
extern s32 g_current_game_mode_l08[] __attribute__((sda));
extern s32 g_glider_flag_table[] __attribute__((sda));
extern Cuboid *g_cuboids_l08[] __attribute__((sda));

/* Updates the Glider moby (class 3675): it rises into place, turns slowly, and when the hero is near it plays a sound and removes itself. */
void glider_update_us2(Moby *self) {
    GliderVars *vars = self->pvars;
    u8 *entry;

    switch (self->state) {
    case 0:
        if (g_has_levitator[13] != 0) {
            DeleteMoby(self);
            break;
        }
        self->position[2] = self->position[2] + 0.75f;
        self->scale = self->pclass->scale * 1.5f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        self->rot[2] = FastAddRotations(self->rot[2], DEG_PER_SEC(270));
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            if (req_push_queue(&g_request_queue_l08, 0x5B) != 0) {
                req_launch_queued(&g_request_queue_l08);
                self->state = 2;
            }
        }
        if (self->in_view != 0)
            part_spawn_sparkles_and_glow_rings(self);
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
        entry = g_cuboids_l08[0];
        self->flags &= ~MOBY_HIDDEN;
        entry += vars->cuboid * 0x80;
        hero_reset_position_and_direction(entry + 0x30, entry + 0x70, 0, 1);
        give_item(ITEM_GLIDER);
        msg_box_show_short_text_id_us2(TEXT_YOU_GOT_THE_GLIDER, -1);
        MemcardSave(0, -1);
        DeleteMoby(self);
        break;
    }
}
