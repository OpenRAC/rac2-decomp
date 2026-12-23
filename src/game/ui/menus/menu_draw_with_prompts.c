#include "include_asm.h"
#include "names.h"

extern int g_menu_prompt_flag_a __attribute__((sda));

extern int g_menu_prompt_flag_b __attribute__((sda));

extern void prompt_bar_set_extras_enabled(int *p, int flag);

extern void func_0033AF48_1(int *p);

extern void gfx_draw_screen_element_stored(int *p);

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

typedef float f32;

typedef unsigned char u8;

typedef int s32;

extern int prompt_bar_destroy(int);

extern void *F7d9c8805_FUN_003361A8(int);

extern char *F7d9c8805_FUN_00336968(int);

extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
/* Draws a menu screen and its button prompt bar, then updates one more part of the screen. */
void menu_draw_with_prompts(int *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_prompt_flag_b != 0 || obj[192] != 0)
        prompt_bar_set_extras_enabled(obj + 2, 0);
    if (obj[191] == 1)
        prompt_bar_set_extras_enabled(obj + 2, 1);
    func_0033AF48_1(obj + 2);
    gfx_draw_screen_element_stored(obj + 170);
}

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
/* Cleans up every picture and text piece of the list screen and gives the screen back. */
char *list_screen_destroy(char *object)
{
    func_L00_0042BAD0_1(object + 8);
    func_L00_0042BAD0_1(object + 84);
    func_L00_0042BAD0_1(object + 160);
    func_L00_0042BAD0_1(object + 236);
    func_L00_0042C290_1(object + 312);
    func_L00_0042C290_1(object + 384);
    func_L00_0042C290_1(object + 456);
    func_L00_0042C290_1(object + 528);
    func_L00_0042C290_1(object + 600);
    func_L00_0042C290_1(object + 672);
    func_L00_0042C290_1(object + 744);
    func_L00_0042C290_1(object + 816);
    func_L00_0042C290_1(object + 888);
    return object;
}


/* func_00339AD0 is matched in 003399B0-g8.c (-G8 small data). */


typedef struct {
    float x, y;
} Point2;

extern void *memset(void *, int, int);
extern void object_set_second_float4(void *, float, float, float, float);
extern void object_set_first_float4(void *, float, float, float, float);
extern char *text_format_location_name(void *, int);
extern char *GetLocalizedString(int);
extern void hud_set_widget_field_b(void *, int);
extern Point2 g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos, g_list_screen_scale;
extern char g_map_overlay_state[];
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

/* Lays the screen out: scales the six list widgets, places every widget at its offset from
   the position block, then labels the zoom widget from the current planet's text id (" " when
   it has none). The second argument is unused. func_00115484 (memset) and func_002DF1F8 must
   be declared as returning a value: the $v0 they set right before the struct copies and the
   table lookup is what pushes those registers to retail's $v1/$v0 choice. */
int list_screen_layout(char *screen, int unused)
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
    object_set_second_float4(screen + 0x180, scale.x, scale.y, 0.0f, 0.0f);
    object_set_second_float4(screen + 0x1C8, scale.x, scale.y, 0.0f, 0.0f);
    object_set_second_float4(screen + 0x210, scale.x, scale.y, 0.0f, 0.0f);
    object_set_second_float4(screen + 0x258, scale.x, scale.y, 0.0f, 0.0f);
    object_set_second_float4(screen + 0x2A0, scale.x, scale.y, 0.0f, 0.0f);
    object_set_second_float4(screen + 0x2E8, scale.x, scale.y, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x8, picture0_offset.x + (*(float **)(screen + 4))[0],
                  picture0_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x54, picture1_offset.x + (*(float **)(screen + 4))[0],
                  picture1_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0xA0, picture2_offset.x + (*(float **)(screen + 4))[0],
                  picture2_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0xEC, picture3_offset.x + (*(float **)(screen + 4))[0],
                  picture3_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x138, title.x + (*(float **)(screen + 4))[0],
                  title.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x180, list.x + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x1C8, list.x + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1] + 18.0f, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x210, list.x + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1] + 36.0f, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x258, list.x + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1] + 54.0f, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x2A0, list.x + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1] + 72.0f, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x2E8, list.x + 8.0f + (*(float **)(screen + 4))[0],
                  list.y + (*(float **)(screen + 4))[1] + 90.0f, 0.0f, 0.0f);
    object_set_first_float4(screen + 0x330, prev.x + (*(float **)(screen + 4))[0],
                  prev.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x378, next.x + (*(float **)(screen + 4))[0],
                  next.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    overlay = g_map_overlay_state;
    text_format_location_name(screen + 0x3C0, *(int *)(overlay + 0x230));
    index = g_menu_text_id_table[*(int *)(overlay + 0x230) * 2 + 1];
    if (index >= 0)
        hud_set_widget_field_b(screen + 0x378, GetLocalizedString(index));
    else
        hud_set_widget_field_b(screen + 0x378, (int)g_circle_menu_icon_data);
    return 0;
}

/* Draws the whole list screen (its pictures and texts) if the screen is switched on. */
void list_screen_draw(char *object)
{
    char *screen = object;

    if (*(int *)(screen + 1024) == 0)
        return;
    F8ad956d6_FUN_00336320(screen + 8);
    F8ad956d6_FUN_00336320(screen + 84);
    F8ad956d6_FUN_002FC560(66, 68);
    F8ad956d6_FUN_002FC560(71, 11);
    F8ad956d6_FUN_00295F60(0, 1);
    F8ad956d6_FUN_002DAF68(0);
    F8ad956d6_FUN_00336320(screen + 160);
    F8ad956d6_FUN_00336320(screen + 236);
    F8ad956d6_FUN_00336A78(screen + 312);
    F8ad956d6_FUN_00336A78(screen + 384);
    F8ad956d6_FUN_00336A78(screen + 456);
    F8ad956d6_FUN_00336A78(screen + 528);
    F8ad956d6_FUN_00336A78(screen + 600);
    F8ad956d6_FUN_00336A78(screen + 672);
    F8ad956d6_FUN_00336A78(screen + 744);
    F8ad956d6_FUN_00336A78(screen + 816);
    F8ad956d6_FUN_00336A78(screen + 888);
}

/* walks four 76-byte records calling one function on each, then calls two more functions on later fields and returns its argument */
/* Cleans up the four picture pieces and two other parts of the title screen and gives it back. */
void *title_screen_destroy(char *screen)
{
    int i;
    char *piece = screen + 4;

    for (i = 3; i != -1; i--) {
        func_L00_0042BAD0_5(piece);
        piece += 76;
    }
    func_L00_0042BFF8_4(screen + 308);
    func_L00_0042C290_5(screen + 368);
    return screen;
}


typedef struct { float x, y, width, height; } TitlePosition;
extern void object_init_derived_c(void *, void *, void *);
extern int *object_get_fourth_field(void *);
extern void hud_init_widget_defaults(void *, void *, void *);
extern int *ui_return_second_arg(int, int);
extern void *pool_alloc_cell(void *);
extern float g_hud_scale __attribute__((sda));
/* Allocate the title position (scaled y, rounded) and set up its two labels.
 * The scale is read after the x store: retail issues 300.0 before it. */
void title_screen_init_labels(unsigned char *obj, void *arg)
{
    float value;
    TitlePosition *p;
    char *text;

    *(int *)(obj + 0x1F8) = 0;
    *(void **)(obj + 0x200) = arg;
    if (arg != 0) {
        int *alloc = ui_return_second_arg(16, pool_alloc_cell(arg));
        *(int **)(obj + 0x1FC) = alloc;
        alloc[1] = 0;
        alloc[2] = 0;
        alloc[3] = 0;
        alloc[0] = 0;
    }
    do {
        float position;
        int y;
        p = *(TitlePosition **)(obj + 0x1FC);
        p->x = 70.0f;
        position = 300.0f;
        y = (int)(g_hud_scale * position + 0.5f);
        value = y;
    } while (0);
    text = g_circle_menu_icon_data;
    p = *(TitlePosition **)(obj + 0x1FC);
    p->y = value;
    object_init_derived_c(obj + 0x134, text, *(void **)(obj + 0x200));
    object_set_second_float4(obj + 0x134, 24.0f, 24.0f, 0.0f, 0.0f);
    *(int *)object_get_fourth_field(obj + 0x134) = 0x60F0F0B0;
    value = 65.0f;
    *(float *)(obj + 0x204) = value;
    hud_init_widget_defaults(obj + 0x170, text, *(void **)(obj + 0x200));
    *(int *)object_get_fourth_field(obj + 0x170) = 0x80F0F0F0;
    object_set_second_float4(obj + 0x170, 0.7f, 0.7f, 0.0f, 0.0f);
}

/* func_0033A688 is matched in 003399B0-g8.c (-G8 small data). */

/* func_0033A6D8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
/* Sets how wide the circle of menu entries is. */
void circle_menu_set_radius(u8 *menu, f32 radius) { *(f32 *)(menu + 0x204) = radius; }

/* lot6 -- measured bodies with sizes recorded in the catalogue. */
/* Sets the display mode of one entry in the circle menu. */
void circle_menu_set_entry_mode(u8 *menu, s32 index, s32 mode) { menu += index * 4; *(s32 *)(menu + 0x1B8) = mode; }

/* writes the value if it is below the maximum; byte-identical across all 27 levels. */
/* Selects an entry in the circle menu if the number is within the entry count. */
void circle_menu_set_selection(u8 *menu, s32 index) { if (index < *(s32 *)(menu + 0x1F8)) *(s32 *)(menu + 0x208) = index; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the circle menu on or off. */
void circle_menu_set_enabled(u8 *menu, s32 enabled) { *(s32 *)(menu + 0x20c) = enabled; }

/* Cleans up the five icon pieces and three text pieces of the button prompt bar and gives it back. */
int prompt_bar_destroy(int bar)
{
	char *piece = (char *)bar + 12;
	int i;

	for (i = 4; i != -1; i--) {
		F7d9c8805_FUN_003361A8(piece);
		piece += 76;
	}
	F7d9c8805_FUN_00336968(bar + 408);
	F7d9c8805_FUN_00336968(bar + 480);
	F7d9c8805_FUN_00336968(bar + 552);
	return bar;
}


/* func_0033ABD8 is matched in 003399B0-g8.c (-G8 small data). */

/* Measured target: byte-identical across all 27 levels. */
/* Turns the text labels of the button prompt bar on or off. */
void prompt_bar_set_texts_enabled(u8 *bar, s32 enabled) { *(s32 *)(bar + 0x290) = enabled; }
