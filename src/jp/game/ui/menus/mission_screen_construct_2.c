#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/map_overlay.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/usage_stat.h"
extern void prompt_bar_set_spacing_jp(struct UiPromptBar *bar, float spacing);
extern void prompt_bar_set_texts_jp(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b, void *text_c);

extern Vec2f g_mission_screen_first_text_offset;
extern Vec2f g_mission_screen_second_text_offset;
extern Vec2f g_mission_screen_third_text_offset;

extern int g_level_frame_count __attribute__((sda));
extern int g_selected_map_index;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern UsageStat g_progress_statistics[];

/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden_jp(UiPopup *popup)
{
    int first = GetLocalizedString(TEXT_SAVE_GAME);
    int second = GetLocalizedString(TEXT_SELECT_FILE);

    prompt_bar_set_texts_jp(&popup->prompts, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_spacing_jp(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

extern char *sprite_construct_l00(char *object);
extern char *label_construct_l00(char *object);

extern Vec2f g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Vec2f g_list_screen_scale __attribute__((sda));
extern Vec2f D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern MapOverlay g_map_overlay_state;
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];
