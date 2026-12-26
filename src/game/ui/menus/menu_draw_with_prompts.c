#include "common.h"
#include "structs/ui.h"

extern int g_menu_prompt_flag_a __attribute__((sda));

extern int g_menu_prompt_flag_b __attribute__((sda));

extern void prompt_bar_set_extras_enabled(int *p, int flag);

extern void func_0033AF48_1(int *p);

extern void sprite_draw(int *p);

extern char *func_L00_0042BAD0_1(char *object);

extern char *func_L00_0042C290_1(char *object);

extern void F8ad956d6_FUN_00336320(char *target);

extern void F8ad956d6_FUN_002FC560(int marker, int code);

extern void F8ad956d6_FUN_00295F60(int first, int second);

extern int F8ad956d6_FUN_002DAF68(char *target);

extern void F8ad956d6_FUN_00336A78(char *target);

extern char *func_L00_0042BAD0_5(void *);

extern char *func_L00_0042BFF8_4(void *);

extern char *func_L00_0042C290_5(void *);




extern int prompt_bar_construct(int);

extern void *F7d9c8805_FUN_003361A8(int);

extern char *F7d9c8805_FUN_00336968(int);

extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
/* Draws a menu screen and its button prompt bar, then updates one more part of the screen. */
void popup_draw(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_prompt_flag_b != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled(&obj->prompts, 1);
    func_0033AF48_1(&obj->prompts);
    sprite_draw(&obj->highlight);
}

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
/* Cleans up every picture and text piece of the list screen and gives the screen back. */
char *list_screen_construct(UiListScreen *object)
{
    func_L00_0042BAD0_1(object->sprites);
    func_L00_0042BAD0_1(&object->sprites[1]);
    func_L00_0042BAD0_1(&object->sprites[2]);
    func_L00_0042BAD0_1(&object->sprites[3]);
    func_L00_0042C290_1(object->labels);
    func_L00_0042C290_1(&object->labels[1]);
    func_L00_0042C290_1(&object->labels[2]);
    func_L00_0042C290_1(&object->labels[3]);
    func_L00_0042C290_1(&object->labels[4]);
    func_L00_0042C290_1(&object->labels[5]);
    func_L00_0042C290_1(&object->labels[6]);
    func_L00_0042C290_1(&object->labels[7]);
    func_L00_0042C290_1(&object->labels[8]);
    return object;
}


/* func_00339AD0 is matched in 003399B0-g8.c (-G8 small data). */


typedef struct {
    float x, y;
} Point2;

extern void *memset(void *, int, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(void *, int);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern Point2 g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos, g_list_screen_scale;
extern char g_map_overlay_state[];
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

/* Lays the screen out: scales the six list widgets, places every widget at its offset from
   the position block, then labels the zoom widget from the current planet's text id (" " when
   it has none). The second argument is unused. func_00115484 (memset) and func_002DF1F8 must
   be declared as returning a value: the $v0 they set right before the struct copies and the
   table lookup is what pushes those registers to retail's $v1/$v0 choice. */
int list_screen_layout(UiListScreen *screen, int unused)
{
    Point2 picture0_offset, picture2_offset, picture3_offset, picture1_offset;
    Point2 title, list, prev, next, scale;
    char *overlay;
    int index;

    memset(&picture0_offset, 0, 8);
    memset(&picture2_offset, 0, 8);
    memset(&picture3_offset, 0, 8);
    memset(&picture1_offset, 0, 8);
    title = g_list_screen_title_pos;
    list = g_list_screen_list_pos;
    prev = g_list_screen_prev_pos;
    next = g_list_screen_next_pos;
    scale = g_list_screen_scale;
    widget_set_scale(&screen->labels[1], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[2], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[3], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[4], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[5], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_scale(&screen->labels[6], scale.x, scale.y, 0.0f, 0.0f);
    widget_set_position(screen->sprites, picture0_offset.x + (screen->position)[0],
                  picture0_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + (screen->position)[0],
                  picture1_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + (screen->position)[0],
                  picture2_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + (screen->position)[0],
                  picture3_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, title.x + (screen->position)[0],
                  title.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], list.x + (screen->position)[0],
                  list.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], list.x + (screen->position)[0],
                  list.y + (screen->position)[1] + 18.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[3], list.x + (screen->position)[0],
                  list.y + (screen->position)[1] + 36.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[4], list.x + (screen->position)[0],
                  list.y + (screen->position)[1] + 54.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[5], list.x + (screen->position)[0],
                  list.y + (screen->position)[1] + 72.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[6], list.x + 8.0f + (screen->position)[0],
                  list.y + (screen->position)[1] + 90.0f, 0.0f, 0.0f);
    widget_set_position(&screen->labels[7], prev.x + (screen->position)[0],
                  prev.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[8], next.x + (screen->position)[0],
                  next.y + (screen->position)[1], 0.0f, 0.0f);
    overlay = g_map_overlay_state;
    text_format_location_name(screen->text, *(int *)(overlay + 0x230));
    index = g_menu_text_id_table[*(int *)(overlay + 0x230) * 2 + 1];
    if (index >= 0)
        label_set_text(&screen->labels[8], GetLocalizedString(index));
    else
        label_set_text(&screen->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}

/* Draws the whole list screen (its pictures and texts) if the screen is switched on. */
void list_screen_draw(UiListScreen *object)
{
    UiListScreen *screen = object;

    if (screen->enabled == 0)
        return;
    F8ad956d6_FUN_00336320(screen->sprites);
    F8ad956d6_FUN_00336320(&screen->sprites[1]);
    F8ad956d6_FUN_002FC560(66, 68);
    F8ad956d6_FUN_002FC560(71, 11);
    F8ad956d6_FUN_00295F60(0, 1);
    F8ad956d6_FUN_002DAF68(0);
    F8ad956d6_FUN_00336320(&screen->sprites[2]);
    F8ad956d6_FUN_00336320(&screen->sprites[3]);
    F8ad956d6_FUN_00336A78(screen->labels);
    F8ad956d6_FUN_00336A78(&screen->labels[1]);
    F8ad956d6_FUN_00336A78(&screen->labels[2]);
    F8ad956d6_FUN_00336A78(&screen->labels[3]);
    F8ad956d6_FUN_00336A78(&screen->labels[4]);
    F8ad956d6_FUN_00336A78(&screen->labels[5]);
    F8ad956d6_FUN_00336A78(&screen->labels[6]);
    F8ad956d6_FUN_00336A78(&screen->labels[7]);
    F8ad956d6_FUN_00336A78(&screen->labels[8]);
}

/* walks four 76-byte records calling one function on each, then calls two more functions on later fields and returns its argument */
/* Cleans up the four picture pieces and two other parts of the title screen and gives it back. */
void *circle_menu_construct(UiCircleMenu *screen)
{
    int i;
    char *piece = (char *)screen->sprites;

    for (i = 3; i != -1; i--) {
        func_L00_0042BAD0_5(piece);
        piece += 76;
    }
    func_L00_0042BFF8_4(&screen->icon);
    func_L00_0042C290_5(&screen->label);
    return screen;
}


typedef struct { float x, y, width, height; } TitlePosition;
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_init(void *, void *, void *);
extern int *ui_use_cell(int, int);
extern void *pool_alloc_cell(void *);
extern float g_hud_scale __attribute__((sda));
/* Allocate the title position (scaled y, rounded) and set up its two labels.
 * The scale is read after the x store: retail issues 300.0 before it. */
void circle_menu_init(UiCircleMenu *obj, UiPool *arg)
{
    float value;
    TitlePosition *p;
    char *text;

    obj->count = 0;
    obj->pool = arg;
    if (arg != 0) {
        int *alloc = ui_use_cell(16, pool_alloc_cell(arg));
        obj->position = alloc;
        alloc[1] = 0;
        alloc[2] = 0;
        alloc[3] = 0;
        alloc[0] = 0;
    }
    do {
        float position;
        int y;
        p = (TitlePosition *)obj->position;
        p->x = 70.0f;
        position = 300.0f;
        y = (int)(g_hud_scale * position + 0.5f);
        value = y;
    } while (0);
    text = g_circle_menu_icon_data;
    p = (TitlePosition *)obj->position;
    p->y = value;
    icon_init(&obj->icon, text, obj->pool);
    widget_set_scale(&obj->icon, 24.0f, 24.0f, 0.0f, 0.0f);
    *(int *)widget_get_colors(&obj->icon) = 0x60F0F0B0;
    value = 65.0f;
    obj->radius = value;
    label_init(&obj->label, text, obj->pool);
    *(int *)widget_get_colors(&obj->label) = 0x80F0F0F0;
    widget_set_scale(&obj->label, 0.7f, 0.7f, 0.0f, 0.0f);
}

/* func_0033A688 is matched in 003399B0-g8.c (-G8 small data). */

/* func_0033A6D8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
/* Sets how wide the circle of menu entries is. */
void circle_menu_set_radius(UiCircleMenu *menu, f32 radius) { menu->radius = radius; }

/* lot6 -- measured bodies with sizes recorded in the catalogue. */
/* Sets the display mode of one entry in the circle menu. */
void circle_menu_set_entry_mode(u8 *menu, s32 index, s32 mode) { menu += index * 4; *(s32 *)(menu + 0x1B8) = mode; }

/* writes the value if it is below the maximum; byte-identical across all 27 levels. */
/* Selects an entry in the circle menu if the number is within the entry count. */
void circle_menu_set_selection(UiCircleMenu *menu, s32 index) { if (index < menu->count) menu->selected = index; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the circle menu on or off. */
void circle_menu_set_enabled(UiCircleMenu *menu, s32 enabled) { menu->enabled = enabled; }

/* Cleans up the five icon pieces and three text pieces of the button prompt bar and gives it back. */
int prompt_bar_construct(int bar)
{
	char *piece = (char *)((UiPromptBar *)bar)->buttons;
	int i;

	for (i = 4; i != -1; i--) {
		F7d9c8805_FUN_003361A8(piece);
		piece += 76;
	}
	F7d9c8805_FUN_00336968(&((UiPromptBar *)bar)->first_text);
	F7d9c8805_FUN_00336968(&((UiPromptBar *)bar)->second_text);
	F7d9c8805_FUN_00336968(&((UiPromptBar *)bar)->third_text);
	return bar;
}


/* func_0033ABD8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
/* Turns the text labels of the button prompt bar on or off. */
void prompt_bar_set_texts_enabled(u8 *bar, s32 enabled) { ((UiPromptBar *)bar)->texts_enabled = enabled; }
