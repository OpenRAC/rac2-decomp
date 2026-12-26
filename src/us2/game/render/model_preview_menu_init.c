#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
/* model_preview_menu_init_us2 (1,228 bytes): the USA v2.00 copy of ship_page_enter
 * (src/game/system/init_model_preview_menu.c), which builds the options menu from the settings word
 * g_equipment_bits and finds the matching preset; v2.00 first resets the view with its own
 * view_reset_fov_and_fog. Built with the v1.01 unit's flags except
 * -frac2-sched-defer-const-after-death, which v2.00's schedule does not follow (config/cflags.txt).
 */
typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
    char reserved138[0x94];
    char *items;
    int count;
    int timer;
} CallbackState;

extern CallbackState g_menu_system;


typedef struct {
    int a;
    int b;
    unsigned int mask;
    unsigned int value;
    int data;
} OptionPreset;

typedef struct {
    char pad0[0x3C];
    int w3C;
} Layout;

extern unsigned int g_equipment_bits;
/* Text ids per setting value. */
extern short g_robot_part_ids_b[4];
extern short g_robot_part_ids_c[4];
extern short g_robot_part_ids_d[4];
extern short g_robot_part_ids_e[4];
extern short g_robot_part_ids_f[4];
extern short g_robot_part_ids_g[4];
extern short g_robot_part_ids_h[4];

extern const OptionPreset g_preview_choices[21];
extern Layout g_preview_display;
extern int g_preview_selection __attribute__((sda));

/* Builds the options menu from the settings word g_equipment_bits, then finds the preset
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
    int n;
    int i;

    view_reset_fov_and_fog();
    settings = g_equipment_bits;
    setting_a = (settings >> 2) & 3;
    setting_b = (settings >> 4) & 1;
    setting_c = (settings >> 6) & 1;
    setting_d = (settings >> 7) & 3;
    setting_e = (settings >> 9) & 1;
    setting_f = (settings >> 10) & 3;
    setting_g = (settings >> 14) & 3;
    g_menu_system.items = menu_stream_chunk_claim_free(1);
    line = (Moby *)g_menu_system.items;
    moby_init_instance(line, 0xD54);
    line->command = 9;
    line = (Moby *)(g_menu_system.items + 0x100);
    moby_init_instance(line, g_robot_part_ids_b[setting_a]);
    line->command = 8;
    line = (Moby *)(g_menu_system.items + 0x200);
    moby_init_instance(line, g_robot_part_ids_b[setting_a]);
    line->command = 8;
    line->flags |= 0x8000;
    line = (Moby *)(g_menu_system.items + 0x300);
    moby_init_instance(line, g_robot_part_ids_c[setting_b]);
    line->command = 0;
    line = (Moby *)(g_menu_system.items + 0x400);
    moby_init_instance(line, g_robot_part_ids_d[setting_c]);
    line->command = 1;
    line = (Moby *)(g_menu_system.items + 0x500);
    moby_init_instance(line, g_robot_part_ids_d[setting_c]);
    line->command = 1;
    line->flags |= 0x8000;
    n = 6;
    if (g_robot_part_ids_e[setting_d] != 0) {
        line = (Moby *)(g_menu_system.items + 0x600);
        n = 7;
        moby_init_instance(line, g_robot_part_ids_e[setting_d]);
        line->command = 2;
    }
    line = (Moby *)(g_menu_system.items + n++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_f[setting_e]);
    line->command = kind_3;
    line = (Moby *)(g_menu_system.items + n++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_f[setting_e]);
    line->command = kind_3;
    line->flags |= 0x8000;
    line = (Moby *)(g_menu_system.items + n++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_g[setting_f]);
    line->command = kind_4;
    line = (Moby *)(g_menu_system.items + n++ * 0x100);
    moby_init_instance(line, g_robot_part_ids_g[setting_f]);
    line->command = kind_4;
    line->flags |= 0x8000;
    if ((g_equipment_bits >> 12) & 1) {
        line = (Moby *)(g_menu_system.items + n++ * 0x100);
        moby_init_instance(line, 0x10E2);
        line->command = 5;
    }
    if ((g_equipment_bits >> 13) & 1) {
        line = (Moby *)(g_menu_system.items + n++ * 0x100);
        moby_init_instance(line, 0x10E4);
        line->command = 6;
    }
    if (setting_g != 0) {
        line = (Moby *)(g_menu_system.items + n++ * 0x100);
        moby_init_instance(line, g_robot_part_ids_h[setting_g]);
        line->command = 7;
    }
    for (i = 0; i < n; i++) {
        line = (Moby *)(g_menu_system.items + i * 0x100);
        line->draw_dist = 0x1FF;
        gfx_pack_render_command_fields(line, 0x202020, 14, 14, 0);
        line->draw_dist = 0xFF;
        line->in_view = 1;
        line->update_dist = 0xFF;
        if (line->oclass == 0x10E3) {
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
    g_menu_system.count = n;
    g_menu_system.timer = 300;
    for (g_preview_selection = 0; g_preview_selection < 21; g_preview_selection++) {
        if ((g_equipment_bits & g_preview_choices[g_preview_selection].mask) == g_preview_choices[g_preview_selection].value) {
            break;
        }
    }
    g_preview_display.w3C = -0x244;
    return 0;
}
