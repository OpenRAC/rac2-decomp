#include "common.h"
#include "structs/moby.h"

extern void SetBackgroundColor(int, int, int);
extern int request_begin_slot(int, int, int, int, int);
extern unsigned int ref_L00_0036F480_00(void);
extern void game_reset_frame_counters(void);
extern int UpdateSoundVoices();
extern u8 *func_002A08A0(void);
extern u8 *g_moby_l00_list_head __attribute__((sda));
extern void func_002A05A8(char *);
extern void func_002A0F48(void *);
extern void hero_l00_update_frame_2(void);
extern void cam_update_state(void);
extern void UpdateObjectPreviewSequence(void);
extern void part_update_all(void);
extern void game_update_idle_frame_counters(void);
extern u32 g_save_menu_flags __attribute__((sda));
extern int g_level_game_mode __attribute__((sda));
extern u8 g_level_update_enable_flags[] __attribute__((sda));

/* Updates the level's mobies each frame: runs special ones, then hero, camera, particles and idle counters. */
void moby_update_level_objects_us2(void)
{
    u8 *head;
    Moby *object;
    short id;

    SetBackgroundColor(0, 0, 0);
    if (g_level_game_mode == 0 && (g_save_menu_flags & 1)) {
        if (request_begin_slot(4, 1, 1, 0, 0) == 0)
            return;
    }
    if (ref_L00_0036F480_00() != 0)
        return;
    game_reset_frame_counters();
    UpdateSoundVoices();
    g_moby_l00_list_head = head = func_002A08A0();
    object = (Moby *)head;
    if (object != 0) {
        while (object != 0) {
            if ((signed char)object->state >= 0) {
                id = object->oclass;
                if (id == 0xDC1 /* moby class 3521 */) {
                    object->update(object);
                    if ((object->flags & 4) == 0)
                        func_002A0F48(object);
                } else if (id == MOBY_CLASS_SYNTHENOID || id == MOBY_CLASS_KILONOID
                           || id == 0x259 /* moby class 601 */
                           || id == MOBY_CLASS_SHIELD_CHARGER || id == MOBY_CLASS_TESLA_BARRIER) {
                    func_002A05A8((char *)object);
                    func_002A0F48(object);
                }
            }
            object = object->next;
        }
    }
    if (g_level_update_enable_flags[0])
        hero_l00_update_frame_2();
    if (g_level_update_enable_flags[1])
        cam_update_state();
    UpdateObjectPreviewSequence();
    part_update_all();
    game_update_idle_frame_counters();
}

