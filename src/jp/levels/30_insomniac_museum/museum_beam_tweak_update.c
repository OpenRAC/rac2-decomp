#include "common.h"
#include "enums/text_id_pal.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/render.h"
extern void ref_JP_L30_00417168_00(int, int y, unsigned long colour, void *text, int length);

/* The private data of the object, as far as this file uses it. */
typedef struct MuseumBeamTweakUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ void *child;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} MuseumBeamTweakUpdateVars;

extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, char *, int, int, int);
extern unsigned int g_beam_quad_color_l30;
extern float g_beam_spin_degrees_l30;
extern char g_str_museum_tweak_label_a[];
extern char g_str_museum_tweak_label_b[];
extern char g_str_museum_tweak_label_c[];
extern char g_str_museum_tweak_label_d[];
extern char g_str_museum_tweak_label_e[];
extern char g_str_museum_tweak_label_f[];
extern char g_str_museum_tweak_label_g[];
extern char g_str_museum_tweak_label_h[];
extern char g_str_museum_tweak_label_i[];
extern char g_str_museum_tweak_label_j[];
extern char g_str_museum_tweak_label_k[];
extern char g_str_museum_tweak_label_l[];
extern char g_str_museum_tweak_label_m[];
extern char g_str_museum_tweak_label_n[];
extern char g_str_museum_tweak_label_o[];
extern char g_str_museum_tweak_label_p[];
extern char g_str_museum_tweak_label_q[];
extern char g_str_museum_tweak_label_r[];
extern char g_str_museum_tweak_label_s[];
extern char g_str_museum_tweak_label_t[];
extern char g_str_museum_tweak_label_u[];
extern char g_str_museum_tweak_label_v[];
extern char g_str_museum_tweak_label_w[];
extern char g_str_museum_tweak_label_x[];
extern char g_str_museum_tweak_label_y[];
extern char g_str_museum_tweak_label_z[];
extern char g_str_museum_tweak_label_aa[];
extern char g_str_museum_tweak_label_ab[];
extern char g_str_museum_tweak_label_ac[];
extern char g_str_museum_tweak_label_ad[];
extern char g_str_beam_color_red[];
extern char g_str_beam_color_green[];
extern char g_str_beam_color_blue[];
extern int g_beam_width_a[] __attribute__((sda));
extern int g_beam_width_b[] __attribute__((sda));
extern int g_beam_width_c[] __attribute__((sda));
extern int g_beam_width_d[] __attribute__((sda));
extern int g_beam_quad_texture_l30[] __attribute__((sda));
extern int g_beam_glow_size_l30[] __attribute__((sda));
extern int g_beam_alpha_a[] __attribute__((sda));
extern int g_beam_alpha_b[] __attribute__((sda));
extern int g_beam_alpha_c[] __attribute__((sda));
extern int g_beam_spin_speed[] __attribute__((sda));
extern int g_beam_back_offset_a[] __attribute__((sda));
extern int g_beam_back_offset_b[] __attribute__((sda));
extern int g_sign_sparkle_flags_a_l30[] __attribute__((sda));
extern int g_sign_sparkle_flags_b_l30[] __attribute__((sda));
extern int g_beam_start_color_red[] __attribute__((sda));
extern int g_beam_start_color_green[] __attribute__((sda));
extern int g_beam_start_color_blue[] __attribute__((sda));
extern int g_beam_end_color_red[] __attribute__((sda));
extern int g_beam_end_color_green[] __attribute__((sda));
extern int g_beam_end_color_blue[] __attribute__((sda));
extern int g_beam_alt_start_color_red[] __attribute__((sda));
extern int g_beam_alt_start_color_green[] __attribute__((sda));
extern int g_beam_alt_start_color_blue[] __attribute__((sda));
extern int g_beam_alt_end_color_red[] __attribute__((sda));
extern int g_beam_alt_end_color_green[] __attribute__((sda));
extern int g_beam_alt_end_color_blue[] __attribute__((sda));
extern int g_beam_color_red[] __attribute__((sda));
extern int g_beam_color_green[] __attribute__((sda));
extern int g_beam_color_blue[] __attribute__((sda));

/* museum_tweak_menu_draw_jp, the Japanese copy of museum_tweak_menu_draw: the same C, where the title string
   becomes the localized text 0xB60. */
extern int sprintf(char *, char *, ...);
extern int g_museum_menu_box_left __attribute__((sda));
extern int g_museum_menu_line_height __attribute__((sda));
extern int g_museum_menu_label_x __attribute__((sda));
extern int g_museum_menu_text_y __attribute__((sda));
extern int g_museum_menu_value_x __attribute__((sda));
extern int g_museum_menu_box_color __attribute__((sda));
extern int g_museum_menu_box_top, g_museum_menu_box_right;
extern int g_museum_menu_title_color;
extern char g_str_museum_menu_label_format[];
extern char g_str_museum_menu_blank[];
extern char g_str_museum_menu_int_format[];
extern char g_str_museum_menu_float_format[];
extern void *g_tweak_item_ptrs[];
extern char *g_tweak_item_labels[];
extern unsigned char g_tweak_item_types[] __attribute__((sda)) NOT_SDA;
/* Draws the museum tweak menu: a title, up to sixteen item labels with their values, and a marker at the selected item. */
void museum_tweak_menu_draw_jp(Moby *moby) {
    char text[256];
    int i = 0, count = 0;
    int *vars = moby->pvars;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    AppendScreenRectPacket(g_museum_menu_box_left, g_museum_menu_box_top, g_museum_menu_box_right, g_museum_menu_box_top + g_museum_menu_line_height * (vars[1] < 17 ? vars[1] : 16), g_museum_menu_box_color, 0);
    ref_JP_L30_00417168_00(2, 8, g_museum_menu_title_color, GetLocalizedString(TEXT_EXIT), -1);
    for (; i < 32 - vars[2] && count < vars[1] && count < 16; i++) {
        if (!g_tweak_item_ptrs[i + vars[2]]) continue;
        count++;
        if (g_tweak_item_labels[i]) {
            sprintf(text, g_str_museum_menu_label_format, g_tweak_item_labels[i + vars[2]]);
            ref_JP_L30_00417168_00(g_museum_menu_label_x, g_museum_menu_text_y + i * g_museum_menu_line_height, g_museum_menu_title_color, text, -1);
        }
        if (vars[0] == i + vars[2]) {
            sprintf(text, g_str_museum_menu_blank);
            ref_JP_L30_00417168_00(g_museum_menu_label_x - 16, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008000ULL, text, -1);
        }
        switch (g_tweak_item_types[i + vars[2]]) {
        case 0:
            sprintf(text, g_str_museum_menu_int_format, *(int *)g_tweak_item_ptrs[i + vars[2]]);
            ref_JP_L30_00417168_00(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 1:
            sprintf(text, g_str_museum_menu_float_format, (double)*(float *)g_tweak_item_ptrs[i + vars[2]]);
            ref_JP_L30_00417168_00(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 2:
            sprintf(text, g_str_museum_menu_int_format, *(unsigned char *)g_tweak_item_ptrs[i + vars[2]]);
            ref_JP_L30_00417168_00(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 3:
            sprintf(text, g_str_museum_menu_int_format, *(short *)g_tweak_item_ptrs[i + vars[2]]);
            ref_JP_L30_00417168_00(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        }
    }
}
