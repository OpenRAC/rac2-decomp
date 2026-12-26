#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"


extern u8 *g_moby_l04_group_lists[];
extern u8 *g_moby_l04_pool __attribute__((sda));

extern void gfx_world_point_to_pixels(void *input, int *out_x, int *out_y);
extern int part_l00_alloc_effect_slot(s32 a0, u16 a1, u16 a2, s32 a3, s32 a4, s32 a5, f32 *a6);
extern s32 g_screen_width __attribute__((sda));
extern s32 g_screen_height;
extern f32 g_race_float_extra __attribute__((sda));
extern char g_camera_l04_position[];

/* Projects the object into the screen, and while its position is inside the
   view asks the level's cursor helper to follow it. */


extern u16 **g_light_id_lists;
extern u8 *g_light_record_table;
extern u8 g_barlow_burst_scatter_a[8] __attribute__((sda));
extern u8 g_barlow_burst_scatter_b[8] __attribute__((sda));
extern u8 g_barlow_burst_scatter_c[8] __attribute__((sda));
extern s32 g_barlow_burst_scatter_param __attribute__((sda));

/* Integer and float arguments take separate registers, so the interleaving below changes no
   register, only the order the caller loads them in; this is the measured order. */

extern s32 g_game_l04_mode;
extern u8 g_cheats;
extern u8 g_effect_reset_byte_a;
extern u8 g_effect_reset_byte_b;
extern f32 g_effect_scale_x;
extern f32 g_effect_scale_y;
extern f32 g_effect_scale_z;
extern void func_3325E0(void *a0, void *a1, void *a2);

/* func_L04_004389C0 reads D_001A79F0 through $gp; it is in
   src/levels/04_barlow/barlow_linked_fade_out_update.c. */

/* The level's list of live objects: the count is at +0x44 and the entries at +0x18C. */
typedef struct {
    u8 pad00[0x44];
    s16 count;
    u8 pad46[0x18C - 0x46];
    u32 *entries[16];
} L04Base004;

extern L04Base004 g_conversation_entry_list;

/* Walks the level's list of objects and, for the one with the object's own id, asks the
   level's helper to clear it and sets the level's three timers. */
/* Same body as func_L04_00439870, with this function's own callees. */
void moby_reset_matching_effects_alt(Moby *moby) {
    u32 *elem;
    s32 i;

    if (g_game_l04_mode == 2) {
        if (g_cheats != 0) {
            for (i = 0; i < g_conversation_entry_list.count; i++) {
                elem = g_conversation_entry_list.entries[i];
                if (*(s16 *)((u8 *)elem + 0xAA) == moby->oclass) {
                    if (g_effect_reset_byte_b == 0) {
                        func_3325E0(elem, 0, &g_effect_reset_byte_a);
                        g_effect_scale_x = 2.75f;
                        g_effect_scale_y = 2.75f;
                        g_effect_scale_z = 2.75f;
                    }
                }
            }
        }
    }
}
