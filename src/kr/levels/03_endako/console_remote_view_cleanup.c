#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/clank_scene.h"
#include "pvars/ant_ring.h"
#include "pvars/attached_effect.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"

extern u8   g_remote_view_done_flag;

extern u8 *g_moby_pool_start_l03[] __attribute__((sda));

/* Cleans up when the remote view ends: gives control back to the player and resets the camera. */
void console_remote_view_cleanup_kr(char *moby)
{
    Moby *self = moby;
    ClankSceneVars *vars = self->pvars;
    Moby *linked;

    hero_reset_carried_objects(0);
    g_hero.pack_disabled = 0;
    mission_set_done(self->mission);
    g_remote_view_done_flag = 1;
    /* Resident bytes shared by all programs, written at their constant addresses
       (retail's lui $at,0x1A; sb form), as in two_toggle_a_update.c. */
    *(u8 *)0x1A7B3A = 1;
    *(u8 *)0x1A7B03 = 1;
    *(u8 *)0x1A7B3B = 1;
    *(u8 *)0x1A7B04 = 1;
    *(u8 *)0x1A7B3C = 1;
    *(u8 *)0x1A7B02 = 1;
    hero_reset_position_and_direction(self->position, self->rot, 0, 1);
    linked = vars->spawned;
    if (linked != 0) {
        DeleteMoby(linked);
    }
    DeleteMoby(g_moby_pool_start_l03[0] + (vars->linked_moby << 8));
    self->glow_color = 0x80468CDC;
    script_queue_keyed_request(vars->request_key_24, -1);
    level_capture_checkpoint_state(&g_hero.motion, g_hero.motion.rot);
    MemcardSave(0, -1);
}
