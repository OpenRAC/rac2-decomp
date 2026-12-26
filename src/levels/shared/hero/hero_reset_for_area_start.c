/* func_L01_002B35E8 in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));


extern void menu_init_panel_layout(char *);

extern void weapon_wheel_update_select(char *);

extern int weapon_wheel_draw(char *);

extern char g_hero_buffer_a[];

extern char g_hero_buffer_b[];

extern int g_area_start_mode;

extern void attachment_reset_all(void);

extern int hud_set_slot_contents(int, int, void (*)(char *), void (*)(char *), int (*)(char *), int, int);

extern int level_run_slot_callback(u32 a0);

extern void hero_clear_tracked_slots(void);

extern void hero_clear_queued_anim(void);

extern int anim_copy_entry_data(char *a0, int a1, int a2, char *a3);

extern s32 SetHeroMoveState(int a0, int a1);

/* Resets the hero when a new area starts: clears the old target, copies the spawn position from the spawn object and sets up the two attached objects. */
void hero_reset_for_area_start(void) {
    Hero *hero;
    char *hero_moby;
    int attached_item;

    attachment_reset_all();
    hero = &g_hero;
    hero->vehicle_mode = HERO_AS_RATCHET;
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
        attached_item = anim_copy_entry_data(hero_moby, *(unsigned char *)((char *)hero_moby + 0x42),
                              *(unsigned char *)((char *)hero_moby + 0x40), g_hero_buffer_a);
        *(int *)&hero->moby->cur_frame_data = attached_item;
    }
    hero_moby = hero->moby;
    attached_item = anim_copy_entry_data(hero_moby, *(unsigned char *)((char *)hero_moby + 0x43),
                          *(unsigned char *)((char *)hero_moby + 0x41), g_hero_buffer_b);
    *(int *)&hero->moby->next_frame_data = attached_item;
    if (hero->state.current != HERO_STATE_CUTSCENE ||
        (g_area_start_mode != 2 && g_area_start_mode != 6))
        SetHeroMoveState(0, 1);
}
