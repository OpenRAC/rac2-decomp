#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/ui.h"
#include "globals/particle_effect_slots_data.h"

extern void menu_draw_pause_panels_kr(int mode);

/* Draws the pause menu. */
void level_draw_pause_kr(void) {
 menu_draw_pause_panels_kr(0);
}

 /* GetEffectTex(int, int) */

 /* GetEffectTex(int, int) */

 /* GetEffectTex(int, int) */

extern int measure_text_width_kr(char *text, int length, char *charset);
extern char g_font_glyphs_small_l00[];

/* Measures the width of text using the first character set. */
int text_measure_width_first_set_kr(char *text, int length) {
 return measure_text_width_kr(text, length, g_font_glyphs_small_l00);
}

extern char g_font_glyphs_large_l00[];

/* Measures the width of text using the third character set. */
int text_measure_width_third_set_kr(char *text, int length) {
 return measure_text_width_kr(text, length, g_font_glyphs_large_l00);
}

int text_measure_width_third_set_2_kr(char *text, int length) {
 return measure_text_width_kr(text, length, g_font_glyphs_large_l00);
}

int text_measure_width_third_set_l00_kr(char *text, int length) {
 return measure_text_width_kr(text, length, g_font_glyphs_large_l00);
}

extern int text_measure_width_small_2_kr(void *a0, void *a1, void *a2);

/* Runs a text helper on two buffers with the first character set. */
int text_measure_width_first_font_kr(void *first, void *second) {
 return text_measure_width_small_2_kr(first, second, g_font_glyphs_small_l00);
}

int text_measure_width_first_font_l00_kr(void *first, void *second) {
 return text_measure_width_small_2_kr(first, second, g_font_glyphs_small_l00);
}
