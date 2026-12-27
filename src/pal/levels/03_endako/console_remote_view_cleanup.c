#include "common.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/clank_scene.h"

extern void hero_reset_position_and_direction_pal(char *a0, char *a1, s32 a2, s32 a3);
extern u8   g_remote_view_done_flag;
extern u8 *g_moby_pool_start_l03[] __attribute__((sda));

/* Cleans up after the remote view: resets the hero and carried objects, marks the linked mobys as
   spawned, queues the follow-up script request and saves the game. */
void console_remote_view_cleanup_pal(char *moby)
{
    Moby *self = moby;
    ClankSceneVars *vars = self->pvars;
    Moby *linked;

    hero_reset_carried_objects(0);
    g_hero.pack_disabled = 0;
    moby_mark_table_entry_flagged(self->mission);
    g_remote_view_done_flag = 1;
    /* Resident bytes shared by all programs, written at their constant addresses
       (retail's lui $at,0x1A; sb form), as in two_toggle_a_update.c. */
    *(u8 *)0x1A7BBA = 1;
    *(u8 *)0x1A7B83 = 1;
    *(u8 *)0x1A7BBB = 1;
    *(u8 *)0x1A7B84 = 1;
    *(u8 *)0x1A7BBC = 1;
    *(u8 *)0x1A7B82 = 1;
    hero_reset_position_and_direction_pal(self->position, self->rot, 0, 1);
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
