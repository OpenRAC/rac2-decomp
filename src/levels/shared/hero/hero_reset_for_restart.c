#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 g_hero_mode_state[] __attribute__((sda));

extern void DeleteMoby(s32);
extern void set_animation_parameter(s32, s32);
extern void attachment_reset_all(void);
extern int hud_set_slot_contents(s32, s32, void *, void *, void *, s32, s32);
extern int level_run_slot_callback(s32);
extern void hero_clear_tracked_slots(void);
extern void hero_clear_queued_anim(void);
extern s32 anim_copy_entry_data(char *, s32, s32, char *);
extern int hero_l22_set_move_state(s32, s32);
extern char g_str_hud_slot_text_c[];
extern char g_str_hud_slot_text_b[];
extern char g_str_hud_slot_text_a[];
extern char g_hero_anim_buffer_upper[];
extern char g_hero_anim_buffer_lower[];

/* Resets the hero for a restart: drops the held objects, replays the entry sequence and rebinds the player's moby. */
void hero_reset_for_restart(void)
{
    Hero *hero = &g_hero;
    Hero *hero2;
    Hero *hero3;
    Moby *moby;
    char *from;
    s32 mode;

    if (hero->vehicle_mode == HERO_AS_CLANK) {
        hero->health.vehicle_mode_hp = hero->health.hp;
        hero->health.hp = hero->health.saved_hp;
        if (*(s32 *)((char *)(u8 *)hero + 0x1860) != 0) {
            DeleteMoby(*(s32 *)((char *)(u8 *)hero + 0x1860));
            *(s32 *)((char *)(u8 *)hero + 0x1860) = 0;
        }
        if ((s32)hero->antenna_moby != 0) {
            DeleteMoby((s32)hero->antenna_moby);
            *(s32 *)&hero->antenna_moby = 0;
        }
    }
    hero2 = &g_hero;
    if (hero2->vehicle_mode == HERO_AS_GIANT_CLANK) {
        if (*(short *)((char *)(u8 *)hero2 + 0x1878) != -1) {
            set_animation_parameter(*(short *)((char *)(u8 *)hero2 + 0x1878), 0);
            *(short *)((char *)(u8 *)hero2 + 0x1878) = -1;
        }
    }
    attachment_reset_all();
    hero3 = &g_hero;
    hero3->vehicle_mode = HERO_AS_RATCHET;
    hud_set_slot_contents(0x23, 0, g_str_hud_slot_text_c, g_str_hud_slot_text_b, g_str_hud_slot_text_a, 0, 0);
    level_run_slot_callback(3);
    if (hero3->vehicle_moby != 0)
        hero3->vehicle_moby->flags &= 0xFFF9;
    *(s32 *)&hero3->vehicle_moby = 0;
    hero_clear_tracked_slots();
    moby = hero3->own_moby;
    from = &hero3->motion;
    hero3->moby = moby;
    qcopy(moby->position, from);
    moby->ray_collision = 0;
    hero3->anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    if (hero3->moby->seq != 0xFF)
        *(s32 *)&hero3->moby->cur_frame_data = anim_copy_entry_data(hero3->moby, hero3->moby->seq, hero3->moby->frame, g_hero_anim_buffer_upper);
    *(s32 *)&hero3->moby->next_frame_data = anim_copy_entry_data(hero3->moby, hero3->moby->next_seq, hero3->moby->next_frame, g_hero_anim_buffer_lower);
    if (hero3->state.current != HERO_STATE_CUTSCENE || ((mode = g_hero_mode_state[0]) != 2 && mode != 6))
        hero_l22_set_move_state(HERO_STATE_IDLE, 1);
}
