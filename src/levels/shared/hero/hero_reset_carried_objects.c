/* func_L02_002B5F50: func_L02_002B5F50 behind a reset of the hero's carried objects. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));


extern void menu_init_panel_layout(char *);

extern void weapon_wheel_update_select(char *);

extern int weapon_wheel_draw(char *);

extern char g_str_carried_object_a[];

extern char g_str_carried_object_b[];

extern int g_area_start_mode;

extern void attachment_reset_all(void);

extern void DeleteMoby(void *);

extern int hud_set_slot_contents(int, int, void (*)(char *), void (*)(char *), int (*)(char *), int, int);

extern int level_run_slot_callback(u32 a0);

extern void hero_clear_tracked_slots(void);

extern void hero_clear_queued_anim(void);

extern int anim_copy_entry_data(char *a0, int a1, int a2, char *a3);

extern s32 hero_l00_set_move_state(int a0, int a1);

/* Clears the hero's carried objects and state, then restores the normal setup. */
void hero_reset_carried_objects(void) {
    Hero *hero;
    char *hero_moby;
    int handle;

    hero = &g_hero;
    if (hero->vehicle_mode == HERO_AS_CLANK) {
        hero->health.vehicle_mode_hp = hero->health.hp;
        hero->health.hp = hero->health.saved_hp;
        if (*(char * *)((char *)(u8 *)hero + 0x1860) != 0) {
            DeleteMoby(*(char * *)((char *)(u8 *)hero + 0x1860));
            *(char * *)((char *)(u8 *)hero + 0x1860) = 0;
        }
        if (hero->antenna_moby != 0) {
            DeleteMoby(hero->antenna_moby);
            hero->antenna_moby = 0;
        }
    }
    attachment_reset_all();
    g_hero.vehicle_mode = HERO_AS_RATCHET;
    hero = &g_hero;
    hud_set_slot_contents(0x23, 0, menu_init_panel_layout, weapon_wheel_update_select, weapon_wheel_draw, 0, 0);
    level_run_slot_callback(3);
    {
        char *oldActor = hero->vehicle_moby;
        if (oldActor != 0)
            *(u16 *)(oldActor + 0x34) &= 0xFFF9;
    }
    *(int *)&hero->vehicle_moby = 0;
    hero_clear_tracked_slots();
    {
        char *actor = hero->own_moby;
        hero->moby = actor;
        qcopy(actor + 0x10, hero->motion.pos);
        *(int *)(actor + 0x9C) = 0;
    }
    hero->anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    hero_moby = hero->moby;
    if (*(unsigned char *)((char *)hero_moby + 0x42) != 0xFF) {
        handle = anim_copy_entry_data(hero_moby, *(unsigned char *)((char *)hero_moby + 0x42),
                              *(unsigned char *)((char *)hero_moby + 0x40), g_str_carried_object_a);
        *(int *)&hero->moby->cur_frame_data = handle;
    }
    hero_moby = hero->moby;
    handle = anim_copy_entry_data(hero_moby, *(unsigned char *)((char *)hero_moby + 0x43),
                          *(unsigned char *)((char *)hero_moby + 0x41), g_str_carried_object_b);
    *(int *)&hero->moby->next_frame_data = handle;
    if (hero->state.current != HERO_STATE_CUTSCENE ||
        (g_area_start_mode != 2 && g_area_start_mode != 6))
        hero_l00_set_move_state(HERO_STATE_IDLE, 1);
}
