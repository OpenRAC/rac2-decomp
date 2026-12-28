#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/camera.h"

extern void prompt_bar_draw_jp(void *);

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_sound_screen_text_pair;
extern char g_str_sound_screen_format[];
extern void bar_draw(void *);
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_jp(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the audio menu: two volume meters with labels and the third option with its value. */
void sound_screen_draw_jp(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw_jp(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_sound_screen_text_pair;
    format = g_str_sound_screen_format;
    first = GetLocalizedString(TEXT_SOUND_EFFECTS_VOLUME);
    sprintf(buffer, format, first);
    ref_JP_003417A8_00(0x100, 0x91, color, buffer, -1);
    bar_draw(&object->first_bar);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    middle = GetLocalizedString(TEXT_MUSIC_VOLUME);
    sprintf(buffer, format, middle);
    ref_JP_003417A8_00(0x100, 0xBE, color, buffer, -1);
    bar_draw(&object->second_bar);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    format2 = g_str_menu_option_format_l00;
    last = GetLocalizedString(TEXT_TOGGLE_STEREO_MONO);
    second = GetLocalizedString(pair.ids[*(int *)0x1A7C20 != 0]);
    sprintf(buffer, format2, last, second);
    ref_JP_003417A8_01(0x100, 0xE1, color, buffer, -1);
}

/* Draws the single-toggle menu: one option label with its current value. */
void subtitles_screen_draw_jp(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw_jp(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C1E != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}
