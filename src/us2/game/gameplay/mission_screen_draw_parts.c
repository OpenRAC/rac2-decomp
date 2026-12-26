#include "common.h"
#include "structs/ui_us2.h"

extern void func_00336320_1(char *a);
extern void func_00336A78_1(char *a);

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
void mission_screen_draw_parts_us2(UiMissionScreen *a0)
{
    if (a0->enabled == 0)
        return;
    func_00336320_1(a0->sprites);
    func_00336320_1(&a0->sprites[1]);
    func_00336320_1(&a0->sprites[2]);
    func_00336320_1(&a0->sprites[3]);
    func_00336A78_1(a0->labels);
    func_00336A78_1(&a0->labels[1]);
    func_00336A78_1(&a0->labels[2]);
}

char *popup_construct_us2(UiPopup *object)
{
    extern int prompt_bar_construct(void *);
    extern void *sprite_construct(void *);
    prompt_bar_construct(&object->prompts);
    sprite_construct(&object->highlight);
    return object;
}


void popup_set_flag_on_us2(UiPopup *a0) {s32 v=1;a0->flag=v;}

extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

void popup_set_box_value_us2(UiPopup *owner, int value)
{
    prompt_bar_set_texts_enabled(&owner->prompts, value);
}

/* Measured target: byte-identical across all 27 levels. */
void popup_set_row_us2(UiPopup *a0, s32 a1) { a0->row = a1; }

extern char *func_00288FB8_3(int);
extern void prompt_bar_set_texts(char *, int, int, int);
extern void prompt_bar_set_spacing(char *, float);

/* Calls a one-argument helper three times with three fixed small integers, passes the three results and a pointer plus 8 to a four-argument helper, calls a two-argument helper with the same address and 0.0f, then clears the word at offset 764. */
void popup_init_texts_hidden_us2(UiPopup *p)
{
    int first = func_00288FB8_3(11316);
    int second = func_00288FB8_3(11314);

    prompt_bar_set_texts(&p->prompts, first, second, func_00288FB8_3(11237));
    prompt_bar_set_spacing(&p->prompts, 0.0f);
    p->unk_2FC = 0;
}

extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts_us2(void *, void *, void *, void *);
extern void prompt_bar_set_spacing_us2(void *, float);

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_us2(UiPopup *self)
{
    void *a;
    void *b;
    void *c;
    UiPromptBar *sub = &self->prompts;

    a = GetLocalizedString(11315);
    b = GetLocalizedString(11314);
    c = GetLocalizedString(11237);

    prompt_bar_set_texts_us2(sub, a, b, c);
    prompt_bar_set_spacing_us2(sub, 0.0f);

    self->unk_2FC = 1;
}


extern int g_menu_prompt_flag_a __attribute__((sda));
extern int g_menu_prompt_flag_b __attribute__((sda));
extern void prompt_bar_set_extras_enabled_us2(int *p, int flag);
extern void prompt_bar_draw_us2(int *p);
extern void sprite_draw(int *p);

/* Lazily initialises a sub-object of the argument behind two global flags and a field, runs one guarded setup step on it, then hands it to two callees. */
void popup_draw_us2(UiPopup *obj)
{
    if (g_menu_prompt_flag_a != 0 || g_menu_prompt_flag_b != 0 || obj->flag != 0)
        prompt_bar_set_extras_enabled_us2(&obj->prompts, 0);
    if (obj->unk_2FC == 1)
        prompt_bar_set_extras_enabled_us2(&obj->prompts, 1);
    prompt_bar_draw_us2(&obj->prompts);
    sprite_draw(&obj->highlight);
}


extern char *func_L00_0042BAD0_1(char *object);
extern char *func_L00_0042C290_1(char *object);

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
char *list_screen_construct_us2(UiListScreen *object)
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

/* func_US2_0033AF70, the USA v2.00 copy of func_00339F28: the same C, where the widgets moved
   and the scale is read from its global at each call instead of a local copy. */

typedef struct {
    float x, y;
} Point2;

extern void *memset(void *, int, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(void *, int);
extern void label_set_text(void *, int);
extern Point2 g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Point2 g_list_screen_scale __attribute__((sda));
/* Two views of one object: retail reads .x through $gp and .y through its absolute macro form. */
extern Point2 D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern char g_map_overlay_state[];
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

int list_screen_layout_us2(UiListScreen *obj, int unused)
{
    Point2 z0, z1, z2, z3;
    Point2 title, list, prev, next;
    char *base;
    int index;

    memset(&z0, 0, 8);
    memset(&z1, 0, 8);
    memset(&z2, 0, 8);
    memset(&z3, 0, 8);
    title = g_list_screen_title_pos;
    list = g_list_screen_list_pos;
    prev = g_list_screen_prev_pos;
    next = g_list_screen_next_pos;
    widget_set_scale(&obj->labels[1], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[2], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[3], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[4], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[5], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[6], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_position(obj->sprites, z0.x + (obj->position)[0],
                  z0.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[1], z3.x + (obj->position)[0],
                  z3.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[2], z1.x + (obj->position)[0],
                  z1.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[3], z2.x + (obj->position)[0],
                  z2.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(obj->labels, title.x + (obj->position)[0],
                  title.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[1], list.x + (obj->position)[0],
                  list.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[2], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 18.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[3], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 36.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[4], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 54.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[5], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 72.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[6], list.x + 8.0f + (obj->position)[0],
                  list.y + (obj->position)[1] + 90.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[7], prev.x + (obj->position)[0],
                  prev.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[8], next.x + (obj->position)[0],
                  next.y + (obj->position)[1], 0.0f, 0.0f);
    base = g_map_overlay_state;
    text_format_location_name(obj->text, *(int *)(base + 0x230));
    index = g_menu_text_id_table[*(int *)(base + 0x230) * 2 + 1];
    if (index >= 0)
        label_set_text(&obj->labels[8], (int)GetLocalizedString(index));
    else
        label_set_text(&obj->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}

extern void F8ad956d6_FUN_00336320(char *target);
extern void F8ad956d6_FUN_002FC560(int marker, int code);
extern void F8ad956d6_FUN_00295F60(int first, int second);
extern int F8ad956d6_FUN_002DAF68(char *target);
extern void F8ad956d6_FUN_00336A78(char *target);

void list_screen_draw_us2(UiListScreen *object)
{
    UiListScreen *s0 = object;

    if (s0->enabled == 0)
        return;
    F8ad956d6_FUN_00336320(s0->sprites);
    F8ad956d6_FUN_00336320(&s0->sprites[1]);
    F8ad956d6_FUN_002FC560(66, 68);
    F8ad956d6_FUN_002FC560(71, 11);
    F8ad956d6_FUN_00295F60(0, 1);
    F8ad956d6_FUN_002DAF68(0);
    F8ad956d6_FUN_00336320(&s0->sprites[2]);
    F8ad956d6_FUN_00336320(&s0->sprites[3]);
    F8ad956d6_FUN_00336A78(s0->labels);
    F8ad956d6_FUN_00336A78(&s0->labels[1]);
    F8ad956d6_FUN_00336A78(&s0->labels[2]);
    F8ad956d6_FUN_00336A78(&s0->labels[3]);
    F8ad956d6_FUN_00336A78(&s0->labels[4]);
    F8ad956d6_FUN_00336A78(&s0->labels[5]);
    F8ad956d6_FUN_00336A78(&s0->labels[6]);
    F8ad956d6_FUN_00336A78(&s0->labels[7]);
    F8ad956d6_FUN_00336A78(&s0->labels[8]);
}

