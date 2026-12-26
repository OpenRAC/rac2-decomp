#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int MemcardSave(s32 a0, s32 a1);
extern s32  func_32AB10(char *a0);
extern s32  func_360A80(s32 a0, s32 a1, char *a2);
extern void DeleteMoby(void *a0);
extern s32  func_312898(s32 a0, s32 a1, void *a2);
extern u8  *g_moby_record_base;
extern u8   g_clank_scene_done_flag;
extern void hero_reset_position_and_direction_pal(char *a0, char *a1, s32 a2, s32 a3);
extern void script_queue_keyed_request(s32 a0, s32 a1);
extern char g_hero_state_record[];
extern u8   g_remote_view_done_flag;
extern u8   g_barlow_hint_inside_flag;
extern u8   g_unused_byte_c;
extern u8   g_unused_byte_a;
extern u8   g_unused_byte_d;
extern u8   g_unused_byte_b;
extern u8   g_unused_byte_e;
extern void hero_reset_carried_objects(s32 a0);
extern void moby_mark_table_entry_flagged(s32 a0);
extern void level_capture_checkpoint_state(char *a0, char *a1);
extern int MemcardSave(s32 a0, s32 a1);
extern u8 *D_L03_001B2A1C_tbl[] __asm__("D_L03_001B2A1C") __attribute__((sda));

/* Cleans up after the remote view: resets the hero and carried objects, marks the linked mobys as
   spawned, queues the follow-up script request and saves the game. */
void console_remote_view_cleanup_pal(char *moby)
{
    Moby *obj = moby;
    char *vars = obj->pvars;
    char *game_state;
    void *linked;

    hero_reset_carried_objects(0);
    game_state = g_hero_state_record;
    *(u16 *)(game_state + 0x24FC) = 0;
    moby_mark_table_entry_flagged(obj->mission);
    g_remote_view_done_flag = 1;
    /* Resident bytes shared by all programs, written at their constant addresses
       (retail's lui $at,0x1A; sb form), as in 0033CB18.c. */
    *(u8 *)0x1A7BBA = 1;
    *(u8 *)0x1A7B83 = 1;
    *(u8 *)0x1A7BBB = 1;
    *(u8 *)0x1A7B84 = 1;
    *(u8 *)0x1A7BBC = 1;
    *(u8 *)0x1A7B82 = 1;
    hero_reset_position_and_direction_pal(obj->position, obj->rot, 0, 1);
    linked = *(void **)(vars + 0x2C);
    if (linked != 0) {
        DeleteMoby(linked);
    }
    DeleteMoby(D_L03_001B2A1C_tbl[0] + (*(s32 *)vars << 8));
    obj->glow_color = 0x80468CDC;
    script_queue_keyed_request(*(s32 *)(vars + 0x24), -1);
    level_capture_checkpoint_state(game_state + 0x80, game_state + 0x90);
    MemcardSave(0, -1);
}
