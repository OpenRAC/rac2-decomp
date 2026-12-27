#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
#include "structs/menu.h"
#include "globals/preview_choices.h"
#include "globals/preview_display.h"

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

/* Builds the options menu from the settings word g_ship_parts_shown, then finds the preset
   matching the settings. */
extern void view_reset_fov_and_fog(void);

/* Builds the options menu lines from the settings word, finds the matching preset and resets the preview position. (USA v2.00) */
int model_preview_menu_init_us2(void)
{
    int kind_3 = 3;
    int kind_4 = 4;
    unsigned int settings;
    int setting_a, setting_b, setting_c, setting_d, setting_e, setting_f, setting_g;
    Moby *line;
    int part_count;
    int i;

    view_reset_fov_and_fog();
    settings = g_ship_parts_shown;
    setting_a = (settings >> 2) & 3;
    setting_b = (settings >> 4) & 1;
    setting_c = (settings >> 6) & 1;
    setting_d = (settings >> 7) & 3;
    setting_e = (settings >> 9) & 1;
    setting_f = (settings >> 10) & 3;
    setting_g = (settings >> 14) & 3;
    g_menu_system.preview_parts = menu_stream_chunk_claim_free(1);
    line = g_menu_system.preview_parts;
    moby_init_instance(line, 0xD54);
    line->command = 9;
    line = (Moby *)((char *)g_menu_system.preview_parts + 0x100);
    moby_init_instance(line, g_robot_part_ids_b[setting_a]);
    line->command = 8;
    line = (Moby *)((char *)g_menu_system.preview_parts + 0x200);
    moby_init_instance(line, g_robot_part_ids_b[setting_a]);
    line->command = 8;
    line->flags |= MOBY_MIRRORED;
    line = (Moby *)((char *)g_menu_system.preview_parts + 0x300);
    moby_init_instance(line, g_robot_part_ids_c[setting_b]);
    line->command = 0;
    line = (Moby *)((char *)g_menu_system.preview_parts + 0x400);
    moby_init_instance(line, g_robot_part_ids_d[setting_c]);
    line->command = 1;
    line = (Moby *)((char *)g_menu_system.preview_parts + 0x500);
    moby_init_instance(line, g_robot_part_ids_d[setting_c]);
    line->command = 1;
    line->flags |= MOBY_MIRRORED;
    part_count = 6;
    if (g_robot_part_ids_e[setting_d] != 0) {
        line = (Moby *)((char *)g_menu_system.preview_parts + 0x600);
        part_count = 7;
        moby_init_instance(line, g_robot_part_ids_e[setting_d]);
        line->command = 2;
    }
    line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_f[setting_e]);
    line->command = kind_3;
    line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_f[setting_e]);
    line->command = kind_3;
    line->flags |= MOBY_MIRRORED;
    line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_g[setting_f]);
    line->command = kind_4;
    line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_g[setting_f]);
    line->command = kind_4;
    line->flags |= MOBY_MIRRORED;
    if ((g_ship_parts_shown >> 12) & 1) {
        line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(line, 0x10E2);
        line->command = 5;
    }
    if ((g_ship_parts_shown >> 13) & 1) {
        line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(line, 0x10E4);
        line->command = 6;
    }
    if (setting_g != 0) {
        line = (Moby *)((char *)g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(line, g_robot_part_ids_h[setting_g]);
        line->command = 7;
    }
    for (i = 0; i < part_count; i++) {
        line = (Moby *)((char *)g_menu_system.preview_parts + i * 0x100);
        line->draw_dist = 0x1FF;
        gfx_pack_render_command_fields(line, 0x202020, 14, 14, 0);
        line->draw_dist = 0xFF;
        line->in_view = 1;
        line->update_dist = 0xFF;
        if (line->oclass == MOBY_CLASS_SPACESHIP_ATTACHMENT_15) {
            line->alpha = 0xFF;
        }
        line->state = 0;
        line->collision = 0;
        line->scale = 1.0f;
        line->rot[0] = 0.211843f;
        line->rot[1] = 0.33421f;
        line->rot[2] = -2.782353f;
        refresh_moby_spatial_bounds(line);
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
