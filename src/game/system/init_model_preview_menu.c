#include "common.h"
#include "structs/menu.h"

/* func_002D4948 (1,220 bytes, 28 places): builds the options menu from the settings word
 * D_001A7AF0, then finds the matching preset. Own unit: -O2 -G8 -ffunction-sections
 * -frac2-loop-exit-dup-first-pass -frac2-sched-defer-const-after-death (config/cflags.txt;
 * docs/build/compiler-notes.md). The preset search is the plain for loop over the global
 * counter; jump peels its exit test only after loop, as retail. Owner standard of
 * 12 November 2026 for the switches.
 */

extern MenuSystem g_menu_system;

/* A 256-byte menu line. */
typedef struct {
    char pad00[0x20];
    unsigned char b20;
    char pad21[2];
    unsigned char b23;
    char pad24[8];
    float alpha;
    unsigned char b30;
    unsigned char b31;
    short width;
    unsigned short style;
    char pad36[0x62];
    int w98;
    char pad9C[0xE];
    short text;
    char padAC[0x10];
    unsigned char kind;
    char padBD[0x33];
    float colour[3];
    char padFC[4];
} MenuLine;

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
extern char *menu_stream_chunk_claim_free(int);
extern void moby_init_instance(MenuLine *, int);
extern void gfx_pack_render_command_fields(MenuLine *, int, int, int, int);
extern void func_002A0F48(MenuLine *);

/* Sets up the model preview of the pause menu: one moby per part, its class picked by the bit
   fields of the equipment word, then looks up the preset in g_preview_choices that matches the
   word. Returns 0. */
int ship_page_enter(void)
{
    int kind3 = 3;
    int kind4 = 4;
    unsigned int equipment_bits = g_equipment_bits;
    int part_b = (equipment_bits >> 2) & 3;
    int part_c = (equipment_bits >> 4) & 1;
    int part_d = (equipment_bits >> 6) & 1;
    int part_e = (equipment_bits >> 7) & 3;
    int part_f = (equipment_bits >> 9) & 1;
    int part_g = (equipment_bits >> 10) & 3;
    int part_h = (equipment_bits >> 14) & 3;
    MenuLine *part;
    int part_count;
    int i;

    g_menu_system.preview_parts = menu_stream_chunk_claim_free(1);
    part = (MenuLine *)g_menu_system.preview_parts;
    moby_init_instance(part, 0xD54);
    part->kind = 9;
    part = (MenuLine *)(g_menu_system.preview_parts + 0x100);
    moby_init_instance(part, g_robot_part_ids_b[part_b]);
    part->kind = 8;
    part = (MenuLine *)(g_menu_system.preview_parts + 0x200);
    moby_init_instance(part, g_robot_part_ids_b[part_b]);
    part->kind = 8;
    part->style |= 0x8000;
    part = (MenuLine *)(g_menu_system.preview_parts + 0x300);
    moby_init_instance(part, g_robot_part_ids_c[part_c]);
    part->kind = 0;
    part = (MenuLine *)(g_menu_system.preview_parts + 0x400);
    moby_init_instance(part, g_robot_part_ids_d[part_d]);
    part->kind = 1;
    part = (MenuLine *)(g_menu_system.preview_parts + 0x500);
    moby_init_instance(part, g_robot_part_ids_d[part_d]);
    part->kind = 1;
    part->style |= 0x8000;
    part_count = 6;
    if (g_robot_part_ids_e[part_e] != 0) {
        part = (MenuLine *)(g_menu_system.preview_parts + 0x600);
        part_count = 7;
        moby_init_instance(part, g_robot_part_ids_e[part_e]);
        part->kind = 2;
    }
    part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_f[part_f]);
    part->kind = kind3;
    part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_f[part_f]);
    part->kind = kind3;
    part->style |= 0x8000;
    part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_g[part_g]);
    part->kind = kind4;
    part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
    moby_init_instance(part, g_robot_part_ids_g[part_g]);
    part->kind = kind4;
    part->style |= 0x8000;
    if ((g_equipment_bits >> 12) & 1) {
        part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, 0x10E2);
        part->kind = 5;
    }
    if ((g_equipment_bits >> 13) & 1) {
        part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, 0x10E4);
        part->kind = 6;
    }
    if (part_h != 0) {
        part = (MenuLine *)(g_menu_system.preview_parts + part_count++ * 0x100);
        moby_init_instance(part, g_robot_part_ids_h[part_h]);
        part->kind = 7;
    }
    for (i = 0; i < part_count; i++) {
        part = (MenuLine *)(g_menu_system.preview_parts + i * 0x100);
        part->width = 0x1FF;
        gfx_pack_render_command_fields(part, 0x202020, 14, 14, 0);
        part->width = 0xFF;
        part->b31 = 1;
        part->b30 = 0xFF;
        if (part->text == 0x10E3) {
            part->b23 = 0xFF;
        }
        part->b20 = 0;
        part->w98 = 0;
        part->alpha = 1.0f;
        part->colour[0] = 0.211843f;
        part->colour[1] = 0.33421f;
        part->colour[2] = -2.782353f;
        func_002A0F48(part);
    }
    g_menu_system.preview_part_count = part_count;
    g_menu_system.preview_timer = 300;
    for (g_preview_selection = 0; g_preview_selection < 21; g_preview_selection++) {
        if ((g_equipment_bits & g_preview_choices[g_preview_selection].mask) == g_preview_choices[g_preview_selection].value) {
            break;
        }
    }
    g_preview_display.w3C = -0x244;
    return 0;
}
