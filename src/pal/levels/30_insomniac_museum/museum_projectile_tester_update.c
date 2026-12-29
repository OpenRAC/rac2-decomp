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
#include "pvars/museum_projectile.h"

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
extern int moby_anim_passes_pal(void *, float);
extern char *museum_projectile_spawn_pal(void *, void *, void *, int, float);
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

/* Updates a museum beam test spot: it opens tweak menus for the beam size and colors while both buttons are pressed in its zones, and fires a test projectile when its timer allows (PAL version). */
void museum_projectile_tester_update_pal(Moby *moby) {
    float matrix[16];
    float velocity[4];
    MuseumProjectileVars *vars = moby->pvars;
    unsigned int color;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        color = g_beam_quad_color_l30;
        vars->red = color & 0xff;
        vars->green = (int)(color & 0xff00) >> 8;
        vars->blue = (color >> 16) & 0xff;
        vars->alpha = (unsigned int)color >> 24;
        g_beam_spin_degrees_l30 = 5.0f;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (vars->cuboid_index_04 != -1 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_04)) {
            ForceClaimNotice(1,0x1338,1);
            { long buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
              if ((buttons & 3) == 3) moby_set_state(moby,2,-1); }
        }
        if (vars->cuboid_index_08 != -1 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_08)) {
            ForceClaimNotice(1,0x1343,1);
            { long buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
              if ((buttons & 3) == 3) moby_set_state(moby,3,-1); }
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child, g_beam_width_a, g_str_museum_tweak_label_a, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_width_b, g_str_museum_tweak_label_b, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_width_c, g_str_museum_tweak_label_c, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_width_d, g_str_museum_tweak_label_d, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_glow_size_l30, g_str_museum_tweak_label_e, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_spin_speed, g_str_museum_tweak_label_f, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_back_offset_a, g_str_museum_tweak_label_g, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_back_offset_b, g_str_museum_tweak_label_h, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_quad_texture_l30, g_str_museum_tweak_label_i, 0, 0, 60);
            MuseumTweakMenuAddItem(vars->child, g_sign_sparkle_flags_a_l30, g_str_museum_tweak_label_j, 0, 0, 60);
            MuseumTweakMenuAddItem(vars->child, g_sign_sparkle_flags_b_l30, g_str_museum_tweak_label_k, 0, 0, 60);
        }
        ForceClaimNotice(1,0,1);
        if (!vars->child || ((Moby *)vars->child)->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || (unsigned char)(((char *)vars->child))[0x20] == 0xfe || (unsigned char)(((char *)vars->child))[0x20] == 0xfd)
            moby_set_state(moby,1,-1);
        break;
    case 3:
        if (moby_enters_state(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child, &vars->red, g_str_museum_tweak_label_l, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->green, g_str_museum_tweak_label_m, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->blue, g_str_museum_tweak_label_n, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->alpha, g_str_museum_tweak_label_o, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alpha_b, g_str_museum_tweak_label_p, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alpha_a, g_str_museum_tweak_label_q, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alpha_c, g_str_museum_tweak_label_r, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_start_color_red, g_str_museum_tweak_label_s, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_end_color_red, g_str_museum_tweak_label_t, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_start_color_green, g_str_museum_tweak_label_u, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_end_color_green, g_str_museum_tweak_label_v, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_start_color_blue, g_str_museum_tweak_label_w, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_end_color_blue, g_str_museum_tweak_label_x, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_start_color_red, g_str_museum_tweak_label_y, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_end_color_red, g_str_museum_tweak_label_z, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_start_color_green, g_str_museum_tweak_label_aa, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_end_color_green, g_str_museum_tweak_label_ab, 0, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_start_color_blue, g_str_museum_tweak_label_ac, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_alt_end_color_blue, g_str_museum_tweak_label_ad, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_color_red, g_str_beam_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_color_green, g_str_beam_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, g_beam_color_blue, g_str_beam_color_blue, 0, 0, 255);
        }
        ForceClaimNotice(1,0,1);
        if (!vars->child || ((Moby *)vars->child)->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || (unsigned char)(((char *)vars->child))[0x20] == 0xfe || (unsigned char)(((char *)vars->child))[0x20] == 0xfd)
            moby_set_state(moby,1,-1);
        break;
    }
    {
        unsigned int packed;
        packed = vars->alpha << 24;
        packed |= vars->blue << 16;
        packed |= vars->green << 8;
        packed |= vars->alpha;
        g_beam_quad_color_l30 = packed;
    }
    if (moby_anim_passes_pal(moby,1.0f)) {
        moby_transform_joint_point(moby,0,matrix);
        velocity[0] = FastCos(moby->rot[2]);
        velocity[1] = FastSin(moby->rot[2]);
        velocity[2] = 0;
        vec_scale_to_length(velocity,velocity,0.70000005f);
        if (*(int *)vars) {
            museum_projectile_spawn_pal(moby,velocity,matrix+12,1,0.0f);
            DeleteMoby(moby);
        } else museum_projectile_spawn_pal(moby,velocity,matrix+12,0,0.0f);
    }
}

/* museum_tweak_menu_draw_pal, the PAL copy of museum_tweak_menu_draw: the same C, where the title string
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
/* Draws the museum tweak menu: a title, up to sixteen item labels with their values, and a marker at the selected item (PAL version). */
void museum_tweak_menu_draw_pal(Moby *moby) {
    char text[256];
    int i = 0, count = 0;
    int *vars = moby->pvars;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    AppendScreenRectPacket(g_museum_menu_box_left, g_museum_menu_box_top, g_museum_menu_box_right, g_museum_menu_box_top + g_museum_menu_line_height * (vars[1] < 17 ? vars[1] : 16), g_museum_menu_box_color, 0);
    text_draw_coloured(2, 8, g_museum_menu_title_color, GetLocalizedString(TEXT_EXIT), -1);
    for (; i < 32 - vars[2] && count < vars[1] && count < 16; i++) {
        if (!g_tweak_item_ptrs[i + vars[2]]) continue;
        count++;
        if (g_tweak_item_labels[i]) {
            sprintf(text, g_str_museum_menu_label_format, g_tweak_item_labels[i + vars[2]]);
            text_draw_coloured(g_museum_menu_label_x, g_museum_menu_text_y + i * g_museum_menu_line_height, g_museum_menu_title_color, text, -1);
        }
        if (vars[0] == i + vars[2]) {
            sprintf(text, g_str_museum_menu_blank);
            text_draw_coloured(g_museum_menu_label_x - 16, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008000ULL, text, -1);
        }
        switch (g_tweak_item_types[i + vars[2]]) {
        case 0:
            sprintf(text, g_str_museum_menu_int_format, *(int *)g_tweak_item_ptrs[i + vars[2]]);
            text_draw_coloured(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 1:
            sprintf(text, g_str_museum_menu_float_format, (double)*(float *)g_tweak_item_ptrs[i + vars[2]]);
            text_draw_coloured(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 2:
            sprintf(text, g_str_museum_menu_int_format, *(unsigned char *)g_tweak_item_ptrs[i + vars[2]]);
            text_draw_coloured(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        case 3:
            sprintf(text, g_str_museum_menu_int_format, *(short *)g_tweak_item_ptrs[i + vars[2]]);
            text_draw_coloured(g_museum_menu_value_x, g_museum_menu_text_y + i * g_museum_menu_line_height, 0x80008080ULL, text, -1);
            break;
        }
    }
}
