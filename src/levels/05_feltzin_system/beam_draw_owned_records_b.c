#include "common.h"
#include "vector_math.h"
#include "game/render.h"
/* Built with -G8 (the beam texture is reached through $gp) and -fno-strength-reduce, which
   keeps the record counter counting up as in retail. */

/* The 128 interpolation records: position, next, offset, origin, then the
   owner at +0x40; 0x50 bytes each. */
extern char g_beam_owned_records[];
extern int g_beam_strip_texture_2_l05 __attribute__((sda));
/* gfx_draw_beam_strip_2_l05(start, end, color, texture, width): the width is declared before the
   texture; each register bank keeps its order (a0-a3, f12). */
extern void gfx_draw_beam_strip_2_l05(void *, void *, unsigned int, float, int);

/* Draws a two-layer beam from position to next and four glow sprites at origin and next for
   every interpolation record the object owns. */
void beam_draw_owned_records_b(char *obj)
{
    char *table = g_beam_owned_records;
    char *next = table + 0x10;
    char *origin = table + 0x30;
    char *position = table;
    int i;

    for (i = 0; i < 128; i++) {
        if (*(char **)(origin + 0x10) == obj) {
            gfx_draw_beam_strip_2_l05(position, next, 0x807F7F7F, 0.025f, g_beam_strip_texture_2_l05);
            gfx_draw_beam_strip_2_l05(position, next, 0x60008000, 0.05f, g_beam_strip_texture_2_l05);
            gfx_draw_billboard_quad(origin, 0x31, 0x60008000, 1, 1.35f, 0.35f, math_random_angle());
            gfx_draw_billboard_quad(origin, 0x31, 0x807F7F7F, 1, 1.0f, 0.35f, math_random_angle());
            gfx_draw_billboard_quad(next, 0x31, 0x60008000, 1, 0.125f, 0.08f, math_random_angle());
            gfx_draw_billboard_quad(next, 0x31, 0x807F7F7F, 1, 0.08f, 0.08f, math_random_angle());
        }
        origin += 0x50;
        next += 0x50;
        position += 0x50;
    }
}
