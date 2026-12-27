#include "common.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/player_bolts.h"

/* draw_bolt_counter_panel_pal, the PAL copy of DrawBoltCounterPanel: the same C, where panel100 grows by 0x10 and
   the padding after the text element by another 0x10, callee label_draw becomes
   label_draw_pal and FontPrintScaled becomes FontPrintScaled_pal. PAL's languages change the
   thousands separator: language 4 also takes the dot, the dot's offsets are 11 and -35, and
   language 2 draws no separator at all. */

extern void icon_draw(void *);
extern void label_draw_pal(void *);
extern float *widget_get_scale(void *);
extern float *widget_get_position(void *);
extern unsigned int *widget_get_colors(void *);
extern void meter_draw(void *);
extern void FontPrintScaled_pal(float, float, unsigned long, char *, int, float, unsigned long, unsigned char *);
extern int sprintf(char *, char *, ...);
extern int g_notice_owner[] __attribute__((sda));
extern PlayerBolts g_player_bolts __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda));
extern unsigned char g_bolt_multiplier[] __attribute__((sda)); /* bolt multiplier */
extern char g_str_apostrophe[], g_str_period[], g_str_multiplier_format[]; /* "'", ".", "x%d" */
extern int g_movie_text_x __attribute__((sda));
extern int g_movie_text_y __attribute__((sda));
extern unsigned int g_mpeg_foreground_color __attribute__((sda));

/* A g++ 2.95 vtable entry: this-adjustment, index, function. */
typedef struct HudVEntry {
    short delta;
    short index;
    void (*fn)(void *);
} HudVEntry;

typedef struct HudElem4C {
    char pad0[0x30];
    HudVEntry *vtable; /* 0x30 */
    char pad34[0x18];
} HudElem4C;

typedef struct HudElem3C {
    char pad0[0x30];
    HudVEntry *vtable; /* 0x30 */
    char pad34[0x8];
} HudElem3C;

typedef struct HudText {
    char pad0[0x34];
    unsigned char *metrics; /* 0x34 */
    long long style;        /* 0x38 */
} HudText;

typedef struct HudOwner {
    HudElem4C top[3];       /* 0x0 */
    char pad0E4[0x1C];
    char panel100[0x58];    /* 0x100 */
    char panel148[0x3C];    /* 0x158 */
    HudElem4C mid[2];       /* 0x194 */
    char pad22C[0x1C];
    HudText text;           /* 0x248 */
    char pad288[0x2A0 - 0x248 - sizeof(HudText)];
    char panel2A0[0x40];    /* 0x2A0 */
    HudElem4C side[2];      /* 0x2E0 */
    HudElem4C a[8];         /* 0x378 */
    HudElem4C b;            /* 0x5D8 */
    HudElem3C c[8];         /* 0x624 */
    char pad804[4];
    char final[4];          /* 0x808 */
} HudOwner;

/* Draws the bolt counter panel: thousands separators by language (as RAC1's
 * bolt counter) and the "x%d" multiplier. The vtable pointers are read through
 * &a[i] + 0x30 so that every induction value is object-relative, and each
 * loop keeps its own vtable local, as in RAC2's DRAW idiom (00337210.c). */
void draw_bolt_counter_panel_pal(void *owner)
{
    HudOwner *object = owner;
    char separator[32];
    char multiplier_text[16];
    float *scale;
    float x, y, step;
    unsigned int color;
    int foreground, shadow;
    int i, j, digits, remaining_bolts, apostrophe, yoffset, xoffset;

    sprite_draw(object->top);
    sprite_draw(&object->top[1]);
    sprite_draw(&object->top[2]);
    icon_draw(object->panel148);
    label_draw_pal(object->panel100);
    if (!g_notice_owner[0]) {
        HudElem4C *left = &object->side[0];
        HudElem4C *right = &object->side[1];
        sprite_draw(left);
        sprite_draw(right);
        { float *value = widget_get_scale(left); *value = -*value; }
        { float *value = widget_get_scale(right); *value = -*value; }
        sprite_draw(left);
        sprite_draw(right);
        { float *value = widget_get_scale(left); *value = -*value; }
        { float *value = widget_get_scale(right); *value = -*value; }
        for (i = 0; i < 8; i++) {
            HudVEntry *vtable = *(HudVEntry **)((char *)&object->a[i] + 0x30);
            vtable[1].fn((char *)&object->a[i] + vtable[1].delta);
        }
        for (j = 0; j < 8; j++) {
            HudVEntry *vtable = *(HudVEntry **)((char *)&object->c[j] + 0x30);
            vtable[1].fn((char *)&object->c[j] + vtable[1].delta);
        }
        sprite_draw(&object->b);
        *widget_get_colors(&object->b) = 0x70FFFEED;
    }
    sprite_draw(object->mid);
    sprite_draw(&object->mid[1]);
    label_draw_pal(&object->text);
    icon_draw(object->panel2A0);
    x = widget_get_position(&object->text)[0];
    y = widget_get_position(&object->text)[1];
    x += 32.0f;
    y += -10.0f;
    color = *widget_get_colors(&object->text);
    digits = 1;
    remaining_bolts = g_player_bolts.bolts;
    while (remaining_bolts >= 10) { remaining_bolts /= 10; digits++; }
    apostrophe = g_language_settings[4] != 3 && g_language_settings[4] != 5 && g_language_settings[4] != 4;
    sprintf(separator, apostrophe ? g_str_apostrophe : g_str_period);
    yoffset = apostrophe ? 21 : 11;
    xoffset = apostrophe ? -34 : -35;
    if (g_language_settings[4] != 2) {
        step = 3.0f;
        if (step < (float)digits) {
            float start = x + (float)xoffset;
            do {
                HudText *t = &object->text;
                float draw_x = start - (float)(int)(step * 11.6f);
                long long style;
                unsigned long texture;
                step += 3.0f;
                scale = widget_get_scale(t);
                style = t->style;
                texture = GetEffectTextureDescriptor((int)style);
                FontPrintScaled_pal(draw_x, y + (float)yoffset, color, separator, -1, *scale, texture, t->metrics);
            } while (step < (float)digits);
        }
    }
    if (g_bolt_multiplier[0] >= 2) {
        sprintf(multiplier_text, g_str_multiplier_format, g_bolt_multiplier[0]);
        foreground = (g_mpeg_foreground_color & 0xFFFFFF) | (color & 0xFF000000);
        shadow = color & 0xFF000000;
        text_draw_centered_large(g_movie_text_x, g_movie_text_y + 2, shadow, multiplier_text, -1);
        text_draw_centered_large(g_movie_text_x + 2, g_movie_text_y, shadow, multiplier_text, -1);
        text_draw_centered_large(g_movie_text_x + 2, g_movie_text_y + 2, shadow, multiplier_text, -1);
        text_draw_centered_large(g_movie_text_x, g_movie_text_y, foreground, multiplier_text, -1);
    }
    meter_draw(object->final);
}
