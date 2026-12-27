#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/menu.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
#include "globals/preview_choices.h"
#include "globals/preview_display.h"

/* ship_page_enter (1,220 bytes, 28 places): builds the options menu from the settings word
 * g_ship_parts_shown, then finds the matching preset. Own unit: -O2 -G8 -ffunction-sections
 * -frac2-loop-exit-dup-first-pass -frac2-sched-defer-const-after-death (config/cflags.txt;
 * docs/build/compiler-notes.md). The preset search is the plain for loop over the global
 * counter; jump peels its exit test only after loop, as retail. Owner standard of
 * 12 November 2026 for the switches.
 */

extern MenuSystem g_menu_system;

extern unsigned int g_ship_parts_shown;
/* Text ids per setting value. */
extern short g_robot_part_ids_b[4];
extern short g_robot_part_ids_c[4];
extern short g_robot_part_ids_d[4];
extern short g_robot_part_ids_e[4];
extern short g_robot_part_ids_f[4];
extern short g_robot_part_ids_g[4];
extern short g_robot_part_ids_h[4];

extern const PreviewChoices g_preview_choices[21];
extern PreviewDisplay g_preview_display;
extern int g_preview_selection __attribute__((sda));

/* Sets up the model preview of the pause menu: one moby per part, its class picked by the bit
   fields of the equipment word, then looks up the preset in g_preview_choices that matches the
   word. Returns 0. */
int ship_page_enter(void)
{
    int kind3 = 3;
    int kind4 = 4;
    unsigned int equipment_bits = g_ship_parts_shown;
    int part_b = (equipment_bits >> 2) & 3;
    int part_c = (equipment_bits >> 4) & 1;
    int part_d = (equipment_bits >> 6) & 1;
    int part_e = (equipment_bits >> 7) & 3;
    int part_f = (equipment_bits >> 9) & 1;
    int part_g = (equipment_bits >> 10) & 3;
    int part_h = (equipment_bits >> 14) & 3;
    Moby *part;
    int part_count;
    int i;

    g_menu_system.preview_parts = menu_stream_chunk_claim_free(1);
    part = g_menu_system.preview_parts;
    moby_init_instance(part, 0xD54);
    part->command = 9;
    part = (Moby *)((char *)g_menu_system.preview_parts + 0x100);
    moby_init_instance(part, g_robot_part_ids_b[part_b]);
    part->command = 8;
    part = (Moby *)((char *)g_menu_system.preview_parts + 0x200);
    moby_init_instance(part, g_robot_part_ids_b[part_b]);
    part->command = 8;
    part->flags |= MOBY_MIRRORED;
    part = (Moby *)((char *)g_menu_system.preview_parts + 0x300);
    moby_init_instance(part, g_robot_part_ids_c[part_c]);
    part->command = 0;
    part = (Moby *)((char *)g_menu_system.preview_parts + 0x400);
    moby_init_instance(part, g_robot_part_ids_d[part_d]);
    part->command = 1;
    part = (Moby *)((char *)g_menu_system.preview_parts + 0x500);
    moby_init_instance(part, g_robot_part_ids_d[part_d]);
    part->command = 1;
    part->flags |= MOBY_MIRRORED;
    part_count = 6;
    if (g_robot_part_ids_e[part_e] != 0) {
        part = (Moby *)((char *)g_menu_system.preview_parts + 0x600);
        part_count = 7;
        moby_init_instance(part, g_robot_part_ids_e[part_e]);
        part->command = 2;
    }
    part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_f[part_f]);
    part->command = kind3;
    part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_f[part_f]);
    part->command = kind3;
    part->flags |= MOBY_MIRRORED;
    part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_g[part_g]);
    part->command = kind4;
    part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_g[part_g]);
    part->command = kind4;
    part->flags |= MOBY_MIRRORED;
    if ((g_ship_parts_shown >> 12) & 1) {
        part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, 0x10E2);
        part->command = 5;
    }
    if ((g_ship_parts_shown >> 13) & 1) {
        part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, 0x10E4);
        part->command = 6;
    }
    if (part_h != 0) {
        part = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, g_robot_part_ids_h[part_h]);
        part->command = 7;
    }
    for (i = 0; i < part_count; i++) {
        part = (Moby *)((char *)g_menu_system.preview_parts + i * 0x100);
        part->draw_dist = 0x1FF;
        gfx_pack_render_command_fields(part, 0x202020, 14, 14, 0);
        part->draw_dist = 0xFF;
        part->in_view = 1;
        part->update_dist = 0xFF;
        if (part->oclass == MOBY_CLASS_SPACESHIP_ATTACHMENT_15) {
            part->alpha = 0xFF;
        }
        part->state = 0;
        part->collision = 0;
        part->scale = 1.0f;
        part->rot[0] = 0.211843f;
        part->rot[1] = 0.33421f;
        part->rot[2] = -2.782353f;
        refresh_moby_spatial_bounds(part);
    }
    g_menu_system.preview_part_count = part_count;
    g_menu_system.preview_timer = 300;
    for (g_preview_selection = 0; g_preview_selection < 21; g_preview_selection++) {
        if ((g_ship_parts_shown & g_preview_choices[g_preview_selection].selection_mask) == g_preview_choices[g_preview_selection].required_bits) {
            break;
        }
    }
    g_preview_display.timer = -0x244;
    return 0;
}
