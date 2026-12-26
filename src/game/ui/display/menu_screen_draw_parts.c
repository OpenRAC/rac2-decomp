#include "common.h"
#include "structs/ui.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern float *widget_get_position(char *);
extern void meter_update_experience(char *);
extern void keyframes_update(char *, int);
extern float g_meter_first_label_offset_x __attribute__((section(".sdata")));
extern float g_meter_first_label_offset_y __attribute__((section(".sdata")));
extern float g_meter_second_label_offset_x __attribute__((section(".sdata")));
extern float g_meter_second_label_offset_y __attribute__((section(".sdata")));


extern void F6402b823_FUN_00336320(char *a);

extern void F6402b823_FUN_00336A78(char *a);

extern void F6402b823_FUN_00335E68(char *a, int b);

extern void F6402b823_FUN_00345268(char *a);

extern void F6402b823_FUN_00345088(char *a);

extern void F6402b823_FUN_00344F98(char *a);

extern void F6402b823_FUN_00345178(char *a);

extern void F6402b823_FUN_00344938(char *a);

extern void *F449e2f67_FUN_003361A8(char *p);

extern char *F449e2f67_FUN_00336968(char *p);

extern void *F449e2f67_FUN_003366D0(char *p);

extern void Fd1c2476b_FUN_00336320(char *p);

extern void Fd1c2476b_FUN_00336A78(char *p);

extern void Fd1c2476b_FUN_003462A8(char *p);

extern void Fd1c2476b_FUN_003463C8(char *p);

extern void Fd1c2476b_FUN_003464D0(char *p);

extern void *F5a9e4f98_FUN_003361A8(char *p);

extern void *F5a9e4f98_FUN_003363D0(char *p);

extern char *F5a9e4f98_FUN_00336968(char *p);

extern void *F5a9e4f98_FUN_003366D0(char *p);

extern unsigned long long option_list_construct(unsigned long long);

extern char *label_construct(unsigned long long);




extern void option_list_set_rows(unsigned char *owner, float *records);

extern int option_list_get_selected(unsigned char *);

extern void *Faac80289_FUN_003361A8(char *p);

extern char *Faac80289_FUN_00336968(char *p);

extern char *D_L00_001A904C_3 __attribute__((sda));

extern void sprite_set_image(char *dst, char *src, int value);

extern char *func_00288FB8_2(int a);

extern void func_L00_0042C360_1(char *a, int b);

extern void func_003495D8_1(char *o, int n, float a, float b, float c, float d, float e);

extern void keyframes_set_tangents(char *o, int n, float a, float b);


typedef struct {
    u8 prefix[0x30];
    Vec4f rows[4];
    f32 weights[3];
} JammingParameterRows;

#ifndef RAC2_T_S_F49AFCBFE
#define RAC2_T_S_F49AFCBFE
#endif

extern void func_00349A70_1(UiMorph *x, int a, int b, float p, float q, float r, float s);


typedef struct { Vec4f rows[3]; } JammingGridGroup;

typedef struct { u8 prefix[0x2c]; JammingGridGroup groups[2]; } JammingGridObject;

/* Measured partial layouts; original type and game roles are unknown. */


extern void func_00349630_2(char *, int);

/* func_0034CA68: owner ABI/declaration review retained. */
extern int *widget_get_colors(unsigned char *field);

extern void F72a1dff5_FUN_00349AB8(char *p, int a);

extern void F72a1dff5_FUN_00349630(char *p, int a);

extern void F72a1dff5_FUN_00336920(char *p, void *b, int c);

extern void F01bd4546_FUN_00335E68(char *p, int v);

extern void F01bd4546_FUN_00349630(char *p, int v);

extern void F01bd4546_FUN_00349678(char *p, float v);

extern void F076896f4_FUN_00349AB8(void *, int);

extern int math_ping_pong_blend_values(int, int, int, int, int);
extern void sprite_draw(char *);
extern void bar_draw(char *);
extern void meter_place_tile(char *, int, int, float *, float *, float *, int *);
extern void widget_set_position(char *, float, float, float, float);
extern void widget_set_scale(char *, float, float, float, float);
extern UiState *g_ui __attribute__((section(".sdata")));

/* Draws every part of a menu screen (labels, icons and buttons) when the screen is switched on. */
void item_screen_draw(UiItemScreen *menu)
{
    if (menu->enabled != 0) {
        UiLabel *titleLabel = &menu->title;

        F6402b823_FUN_00336320(&menu->back);
        F6402b823_FUN_00336320(&menu->inner);
        F6402b823_FUN_00336320(&menu->frame);
        F6402b823_FUN_00336320(&menu->border);
        F6402b823_FUN_00336A78(titleLabel);
        F6402b823_FUN_00336A78(&menu->hint);
        F6402b823_FUN_00336A78(titleLabel);
        F6402b823_FUN_00335E68(&menu->name_label, 0);
        F6402b823_FUN_00345268(menu);
        F6402b823_FUN_00345088(menu);
        F6402b823_FUN_00344F98(menu);
        F6402b823_FUN_00345178(menu);
        F6402b823_FUN_00344938(menu);
        F6402b823_FUN_00336320(&menu->cursor_frame);
    }
}

/* Sets up all the sprites and labels of a menu screen. */
char *gadget_screen_construct(UiGadgetScreen *menu)
{
    F449e2f67_FUN_003361A8(&menu->back);
    F449e2f67_FUN_003361A8(&menu->inner);
    F449e2f67_FUN_003361A8(&menu->frame);
    F449e2f67_FUN_003361A8(&menu->border);
    F449e2f67_FUN_003361A8(&menu->panel);
    F449e2f67_FUN_003361A8(&menu->cursor);
    F449e2f67_FUN_00336968(&menu->title);
    F449e2f67_FUN_00336968(&menu->name_label);
    F449e2f67_FUN_003366D0(&menu->icon);
    F449e2f67_FUN_00336968(&menu->hint);
    F449e2f67_FUN_00336968(menu->group_titles);
    F449e2f67_FUN_00336968(&menu->group_titles[1]);
    F449e2f67_FUN_00336968(&menu->group_titles[2]);
    F449e2f67_FUN_00336968(&menu->group_titles[3]);
    return menu;
}

/* func_00345490 is built from 00345358-init.c. */



/* func_00345F70 is built from 00345358-layout-g8.c. */

/* func_003462A8 is built from 00345358-descriptor-g8.c for small-data access. */

/* func_003463C8 and func_003464D0 are built from 00345358-g8.c for small-data access. */


/* Draws every part of a bigger menu screen when it is switched on. */
void gadget_screen_draw(UiGadgetScreen *menu)
{
    if (menu->enabled == 0)
        return;
    Fd1c2476b_FUN_00336320(&menu->back);
    Fd1c2476b_FUN_00336320(&menu->inner);
    Fd1c2476b_FUN_00336320(&menu->frame);
    Fd1c2476b_FUN_00336320(&menu->border);
    Fd1c2476b_FUN_00336A78(&menu->title);
    Fd1c2476b_FUN_003462A8(menu);
    Fd1c2476b_FUN_003463C8(menu);
    Fd1c2476b_FUN_003464D0(menu);
    Fd1c2476b_FUN_00336320(&menu->cursor);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[0]);
    Fd1c2476b_FUN_00336A78(&menu->hint);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[1]);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[2]);
    Fd1c2476b_FUN_00336A78(&menu->group_titles[3]);
}

/* Sets up all the sprites and labels of a menu screen with many parts. */
void *weapon_screen_construct(UiWeaponScreen *menu)
{
    F5a9e4f98_FUN_003361A8(&menu->back);
    F5a9e4f98_FUN_003361A8(&menu->inner);
    F5a9e4f98_FUN_003361A8(&menu->frame);
    F5a9e4f98_FUN_003361A8(&menu->cursor);
    F5a9e4f98_FUN_003361A8(&menu->border);
    F5a9e4f98_FUN_003361A8(&menu->panel);
    F5a9e4f98_FUN_003363D0(&menu->experience);
    F5a9e4f98_FUN_00336968(&menu->name_label);
    F5a9e4f98_FUN_00336968(&menu->ammo_label);
    F5a9e4f98_FUN_00336968(&menu->hint_label);
    F5a9e4f98_FUN_00336968(&menu->first_mark);
    F5a9e4f98_FUN_00336968(&menu->second_mark);
    F5a9e4f98_FUN_003366D0(&menu->icon);
    F5a9e4f98_FUN_003361A8(menu->extra_sprites);
    F5a9e4f98_FUN_003361A8(&menu->extra_sprites[1]);
    F5a9e4f98_FUN_003361A8(&menu->extra_sprites[2]);

    return menu;
}

/* The two menu labels at +0x2E8 and +0x330: shown according to the flags of the highlighted
   grid entry, and placed relative to the owner's position record. */
typedef struct { int x; int y; } MenuLabelOffset;
typedef struct { short a, b, c, id, e; } MenuGridEntry;
extern MenuGridEntry g_menu_item_table_first[];
extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_movie_seen_flags[] __attribute__((section(".sdata")));
extern MenuLabelOffset g_menu_grid_movie_label_offset;
extern void widget_set_visible(void *, int);

/* Shows or hides the two labels at +0x2E8 and +0x330 according to the movie-seen flags of the
   highlighted item, and places them relative to the menu's position. Does nothing if the item is
   not owned. */
void weapon_screen_update_marks(UiWeaponScreen *menu)
{
    MenuLabelOffset label_offset;
    UiLabel *first_label;
    UiLabel *second_label;
    float x, y, x2, y2;
    u8 *item_flags;
    int flag_4;
    int item_id = g_menu_item_table_first[menu->column + menu->row * 4].id;

    if (g_item_owned_flags[item_id] == 0)
        return;
    first_label = &menu->first_mark;
    label_offset = g_menu_grid_movie_label_offset;
    item_flags = &g_movie_seen_flags[item_id];
    second_label = &menu->second_mark;
    flag_4 = item_flags[0] & 4;
    widget_set_visible(first_label, (item_flags[0] & 1) | (flag_4 != 0));
    {
        int flag_16 = item_flags[0] & 0x10;
        widget_set_visible(second_label, flag_16 != 0);
    }
    x = (menu->position)[0] + widget_get_position(first_label)[0] + (float)label_offset.x;
    y = (menu->position)[1] + widget_get_position(first_label)[1] + (float)label_offset.y;
    widget_set_position(first_label, x, y, 0.0f, 0.0f);
    x2 = (menu->position)[0] + widget_get_position(second_label)[0] + (float)label_offset.x;
    y2 = (menu->position)[1] + widget_get_position(second_label)[1] + (float)label_offset.y;
    widget_set_position(second_label, x2, y2, 0.0f, 0.0f);
}

/* func_00347468 is built from 00345358-selection-g8.c. */

/* func_003478F0 is defined in 003478F0-grid-g8.c. */

/* Passes a value to a helper and gives the same value back. */
unsigned long long option_list_construct(unsigned long long handle)
{
    label_construct(handle);
    return handle;
}

extern void *pool_alloc_cell(void *);
extern void *ui_use_cell(int, int);
extern void label_init(void *, void *, void *);
extern char g_list_menu_attach_widget_defaults[];

/* Resets a list menu to its start state and attaches its item data. */
void option_list_init(UiOptionList *menu, UiPool *items)
{
    int *cursorPos;
    menu->selected = 0;
    menu->count = 0;
    menu->pool = items;
    if (items) {
        cursorPos = ui_use_cell(16, pool_alloc_cell(items));
        menu->position = cursorPos;
        cursorPos[1] = 0; cursorPos[2] = 0; cursorPos[3] = 0; cursorPos[0] = 0;
    }
    label_init(&menu->label, g_list_menu_attach_widget_defaults, items);
    menu->selected_color = 0x70FFFEED;
    menu->normal_color = 0x80F0F0F0;
    menu->disabled_color = 0x80808080;
    menu->row_height = 32;
    menu->first_y = 0;
    menu->text_is_pointer = 0;
    menu->marks_selected = 0;
    menu->marked_row = -1;
}

/* func_00347F80 is built from 00345358-wrap.c. */


/* Points the menu at a table of entries and counts how many are in use. */
void option_list_set_rows(u8 *menu,f32 *entries) {
 f32 *end;
 ((UiOptionList *)menu)->rows=entries;
 ((UiOptionList *)menu)->count=0;
 end=entries+0x50;
 if(entries[0]>0.0f) {
  do {
   entries+=5;
   (((UiOptionList *)menu)->count)++;
  } while(*entries>0.0f && (s32)entries<(s32)end);
 }
 if(((UiOptionList *)menu)->selected>=((UiOptionList *)menu)->count) ((UiOptionList *)menu)->selected=0;
}

/* Stores two settings on a menu object. */
void option_list_set_row_places(UiOptionList *menu, s32 first, s32 second) { menu->first_y = first; menu->row_height = second; }

/* Stores a value in a menu field. */
void option_list_set_marks_selected(UiOptionList *menu, unsigned int value)
{
  menu->marks_selected = value;
  return;
}

/* Sets the first two numbers of the menu's position and clears the other two. */
void option_list_set_position(UiOptionList *menu,f32 posX,f32 posY) {
 (menu->position)[0]=posX;
 (menu->position)[1]=posY;
 ((s32 *)menu->position)[2]=0;
 ((s32 *)menu->position)[3]=0;
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets the selected entry number of a menu. */
void option_list_set_selected(UiOptionList *menu, s32 index) { menu->selected = index; }

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a menu field. */
void option_list_set_marked_row(UiOptionList *menu, s32 value) { menu->marked_row = value; }

/* Measured target: byte-identical across all 27 levels. */
/* Gives back the selected entry number of a menu. */
s32 option_list_get_selected(u8 *menu) { return ((UiOptionList *)menu)->selected; }

/* Measured target: byte-identical across all 27 levels. */
/* Gives back how many entries a menu has. */
s32 option_list_get_count(UiOptionList *menu) { return menu->count; }

/* func_00348138 is built from 00345358-menu.c. */

/* Sets up the seven sprites and seven labels of a menu screen. */
char *choice_list_construct(UiChoiceList *menu)
{
    char *label = menu->labels;
    int i;

    Faac80289_FUN_003361A8(&menu->back);
    Faac80289_FUN_003361A8(&menu->frame);
    Faac80289_FUN_003361A8(&menu->lines);
    Faac80289_FUN_003361A8(&menu->highlight);
    Faac80289_FUN_003361A8(&menu->border);
    Faac80289_FUN_003361A8(&menu->row_back);
    Faac80289_FUN_003361A8(&menu->row_frame);

    for (i = 6; i != -1; i--) {
        Faac80289_FUN_00336968(label);
        label += 72;
    }
    return menu;
}


/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a menu field. */
void choice_list_set_second_frame(UiChoiceList *menu, s32 value) { menu->shows_second_frame = value; }

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in another menu field. */
void choice_list_set_mode(UiChoiceList *menu, s32 value) { menu->mode = value; }

/* Forwards one shared global pointer plus a fixed byte offset, together with five distinct fixed offsets of the first object, into the same callee five times, reading one distinct word of the second object each call. */
/* Loads five menu sprites from the shared sprite data, one for each given value. */
void choice_list_set_images(UiChoiceList *menu, int *spriteIds)
{
    sprite_set_image(&menu->back,       D_L00_001A904C_3 + 0x8710, spriteIds[0]);
    sprite_set_image(&menu->border, D_L00_001A904C_3 + 0x8710, spriteIds[2]);
    sprite_set_image(&menu->frame,  D_L00_001A904C_3 + 0x8710, spriteIds[4]);
    sprite_set_image(&menu->lines, D_L00_001A904C_3 + 0x8710, spriteIds[8]);
    sprite_set_image(&menu->highlight, D_L00_001A904C_3 + 0x8710, spriteIds[6]);
}

/* Stores a value in a slot of a small table in the menu. */
void choice_list_enable_row(u8 *menu, s32 slot, s32 value) { menu += slot * 4; *(s32 *)(menu + 0x418) = value; }

/* stores the count in a field, then loops count times calling one helper on each successive 72-byte slot and passing the result to a second helper. */
/* Sets how many icons the menu shows and prepares each icon from a list. */
void choice_list_set_texts(UiChoiceList *menu, int count, int *iconIds)
{
    int i;

    menu->count = count;
    for (i = 0; i < count; i++)
        func_L00_0042C360_1(&menu->labels[i], func_00288FB8_2(iconIds[i]));
}

/* func_003486A8 is built from 00345358-children.c. */

/* func_003489E8 is built from 00345358-list-g8.c. */


/* Gives back the object it was given. */
void *direction_list_construct(UiDirectionList *object) {
    return object;
}

/* Clears a menu and sets all its sixteen entries to empty. */
void direction_list_init(UiDirectionList *menu) {
 u8 *entry=(u8 *)&menu->entries[0][3]; s32 empty=-1; s32 i=15;
 menu->unk_000=0;menu->unk_148=0;
 do {
  *(s32 *)(entry-12)=empty;*(s32 *)(entry-8)=empty;*(s32 *)(entry-4)=empty;*(s32 *)entry=empty;
  i--;entry+=16;
 }while(i>=0);
 menu->is_chosen=0;menu->wait=0;
}

/* func_00349190 is built from 00345358-input-g8.c. */

/* Clears a menu field. */
void direction_list_reset(UiDirectionList *menu)
{
    ((int *)menu)[0x150 / sizeof(int)] = 0;
}

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a menu field. */
void menu_set_field_144(UiDirectionList *menu, s32 value) { menu->unk_144 = value; }

/* Clears sixteen words of a block to zero and gives the block back. */
u8 *keyframes_construct(UiKeyframes *block) {
 s32 *word=(s32 *)block->keys;s32 i=3;
 do {
  word[0]=0;word[1]=0;word[2]=0;word[3]=0;
  i--;word+=4;
 }while(i!=-1);
 return block;
}

/* Zeroes six word fields of an object, reads back the first one as a float, calls a helper twice with that float (then with 1.0f) over five float arguments, sets two more int fields, and calls a second helper with two float arguments. */
/* Sets up a fade effect with its starting values. */
void keyframes_init(UiKeyframes *fade)
{
    float start;

    *(int *)&fade->time = 0;
    *(float *)&fade->running = 0.0f;
    start = fade->time;
    *(float *)&fade->target = 0.0f;
    *(float *)&fade->setter = 0.0f;
    fade->speed = 0.005f;
    func_003495D8_1(fade, 0, start, start, start, start, start);
    func_003495D8_1(fade, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    fade->key_count = 2;
    keyframes_set_tangents(fade, 0, start, start);
    fade->loop = 0;
    fade->direction = 1;
}


/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a fade field. */
void keyframes_set_target(UiKeyframes *fade, s32 value) { *(s32 *)&fade->target = value; }



/* Resets the fade amount to zero and returns the old amount. */
float keyframes_restart(UiKeyframes *fade) {
    float previous = fade->time;
    fade->time = 0.0f;
    fade->running = 1;
    return previous;
}

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a fade field. */
void keyframes_set_setter(UiKeyframes *fade, s32 value) { *(s32 *)&fade->setter = value; }

/* Swaps in a new value and returns the old one. */
s32 keyframes_set_running(UiKeyframes *fade, s32 newValue) { s32 oldValue = fade->running; fade->running = newValue; return oldValue; }

/* Store an indexed four-component parameter row and its float weight */
void keyframes_set_key(f32 weight, f32 x, f32 y, f32 z, f32 w, JammingParameterRows *object, s32 index) {
    object->rows[index].x = x;
    object->rows[index].y = y;
    object->rows[index].z = z;
    object->rows[index].w = w;
    object->weights[index] = weight;
}

/* Stores a value in a field of an effect. */
void keyframes_set_count(UiKeyframes *effect, int value) {
    effect->key_count = value;
}

/* Starts a fade in one direction, unless one is already running. */
void keyframes_start(UiKeyframes *fade,s32 direction) {
 fade->direction=direction;
 if(fade->running==0) {
  if(direction==1) fade->time=0.0f;
  else fade->time=1.0f;
  fade->running=1;
 }
}

/* Stores a value in a field of an effect. */
void keyframes_set_loop(UiKeyframes *effect, unsigned int value)
{
  effect->loop = value;
  return;
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets the speed of a fade. */
void keyframes_set_speed(UiKeyframes *fade, f32 speed) { fade->speed = speed; }

/* func_00349680 is built with float min/max in 00345358-interpolation.c. */

/* Clears two groups of three rows to zero and gives the block back. */
u8 *morph_construct(UiMorph *block) {
 s32 *word=(s32 *)block->from; s32 i=1;
 do {
  s32 *groupEnd=word+12;
  s32 remaining=i-1;
  s32 j=2;
  do {
   word[0]=0;word[1]=0;word[2]=0;word[3]=0;
   j--;word+=4;
  } while(j!=-1);
  i=remaining;word=groupEnd;
 } while(i!=-1);
 return block;
}


/* Initialises a record of four 1.0 floats, one zero, one small constant and four zero words, then runs the same four-argument setup four times with two selector flags swept over 0 and 1. */
/* Sets up a color effect with default values for all four combinations of its two switches. */
void morph_init(UiMorph *effect)
{
    float zero;

    effect->start_tangent = 1.0f;
    effect->end_tangent = 1.0f;
    effect->color_start_tangent = 1.0f;
    effect->color_end_tangent = 1.0f;
    effect->time = 0.0f;
    effect->speed = 6.6665999591350555419922e-02f;
    effect->running = 0;
    *(int *)&effect->color = 0;
    *(int *)effect->cells = 0;
    *(int *)&effect->cells[1] = 0;
    zero = effect->time;
    func_00349A70_1(effect, 0, 0, zero, zero, zero, zero);
    func_00349A70_1(effect, 0, 1, zero, zero, zero, zero);
    func_00349A70_1(effect, 1, 0, zero, zero, zero, zero);
    func_00349A70_1(effect, 1, 1, zero, zero, zero, zero);
}


/* Stores a value in a slot of a small table. */
void morph_set_target(u8 *effect, s32 slot, s32 value) { effect += slot * 4; *(s32 *)(effect + 0x20) = value; }

/* Store four float components in a selected row of a parameter group */
void morph_set_cell(f32 x, f32 y, f32 z, f32 w, JammingGridObject *object, s32 row, s32 group) {
    object->groups[group].rows[row].x = x;
    object->groups[group].rows[row].y = y;
    object->groups[group].rows[row].z = z;
    object->groups[group].rows[row].w = w;
}

/* Stores a value in a slot of a small table. */
void morph_set_color(u8 *effect, s32 slot, s32 value) { effect += slot * 4; *(s32 *)(effect + 0x8C) = value; }

/* Starts a fade-in or fade-out going forward, from fully off or fully on. */
void morph_start_forward(UiMorph *fade,s32 startFull) {
 if(startFull!=0) fade->time=1.0f;
 else fade->time=0.0f;
 fade->direction=1;
 fade->running=1;
}

/* Starts a fade going backward, from fully on or fully off. */
void morph_start_backward(UiMorph *fade,s32 startEmpty) {
 if(startEmpty!=0) fade->time=0.0f;
 else fade->time=1.0f;
 fade->direction=-1;
 fade->running=1;
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets the current amount of a fade. */
void morph_set_speed(UiMorph *fade, f32 amount) { fade->speed = amount; }

extern void *sprite_construct(char *);
extern void *bar_construct(char *);
extern char *object_init_type_pointer(char *);
extern char g_meter_vtable_b[] __attribute__((sda));
extern char g_meter_vtable_a[] __attribute__((sda));

/* Sets up the sprites, labels and fade effects of a meter screen. */
char *meter_construct(UiMeter *meter)
{
    sprite_construct(&meter->tile);
    sprite_construct(&meter->panel);
    sprite_construct(&meter->frame);
    bar_construct(&meter->experience);
    keyframes_construct(&meter->tile_color);
    object_init_type_pointer(&meter->color_setter);
    meter->color_setter = g_meter_vtable_b;
    object_init_type_pointer(&meter->float_setter);
    meter->float_setter = g_meter_vtable_a;
    keyframes_construct(&meter->panel_fade);
    keyframes_construct(&meter->panel_scale);
    keyframes_construct(&meter->frame_fade);
    keyframes_construct(&meter->frame_scale);
    return meter;
}


/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in the first field of an object. */
void meter_set_health(UiMeter *object, s32 value) { object->health = value; }

/* Replace the value at offset 0x04 and, when it changes while the bound debug byte is zero, retain the previous value and set the two counters to 180 and 300; original game role is unknown. */
void meter_set_max_health(UiMeter *owner, int value)
{
    int previous = owner->max_health;
    if (previous != value &&g_hero.vehicle_mode == HERO_AS_RATCHET) {
        owner->old_max_health = previous;
        owner->flash_timer = 180;
        owner->show_timer = 300;
    }
    owner->max_health = value;
}

typedef struct { char bytes[0x4C]; } StageSprite;
typedef struct { char prefix[0x5C]; StageSprite left, right; } StageOwner;
typedef struct { float values[3]; } StageFloatTable;
typedef struct { int values[3]; } StageIntTable;
extern const StageFloatTable g_item_grid_spacing_table, g_item_grid_result_table;
extern const StageIntTable g_item_grid_x_offsets, g_item_grid_y_offsets;
extern void sprite_set_frame(char *widget, float position);

/* Works out the layout of the item grid for the given item number and sets up its two arrow sprites. */
float meter_get_layout(UiMeter *screen, int type, int *columns, int *rows,
                    float *spacing, int *xOffset, int *yOffset, int *flag,
                    float *extra)
{
    StageOwner *owner = (StageOwner *)screen;
    StageFloatTable spacings, results;
    StageIntTable xOffsets, yOffsets;
    int index, tier;
    float position, result = 0.0f;

    spacings = g_item_grid_spacing_table;
    results = g_item_grid_result_table;
    *flag = 0;
    index = type - 1;
    xOffsets = g_item_grid_x_offsets;
    tier = 1;
    if (type > 20) tier = 2;
    *rows = tier;
    if (index < 0) index = 0;
    yOffsets = g_item_grid_y_offsets;
    if (type >= 1 && type <= 20) {
        position = (float)(index / 4);
        *columns = 6;
        *spacing = spacings.values[0];
        *xOffset = xOffsets.values[0];
        *yOffset = yOffsets.values[0];
        result = results.values[0];
        *extra = 0.0f;
        sprite_set_frame((char *)&owner->left, position);
        sprite_set_frame((char *)&owner->right, position);
        sprite_set_image((char *)&owner->left, g_ui->images, 17);
        sprite_set_image((char *)&owner->right, g_ui->images, 18);
    } else if (type >= 21 && type <= 40) {
        int row = index / 4 - 5;
        if (row < 0) row = 0;
        position = (float)row;
        *columns = 10;
        *spacing = spacings.values[1];
        *xOffset = xOffsets.values[1];
        *yOffset = yOffsets.values[1];
        *extra = -0.5f;
        result = results.values[1];
        sprite_set_frame((char *)&owner->left, position);
        sprite_set_frame((char *)&owner->right, position);
        sprite_set_image((char *)&owner->left, g_ui->images, 19);
        sprite_set_image((char *)&owner->right, g_ui->images, 20);
    } else if (type >= 41 && type <= 80) {
        int row = index / 4 - 10;
        if (row < 0) row = 0;
        position = (float)row;
        *columns = 10;
        *spacing = spacings.values[2];
        *xOffset = xOffsets.values[2];
        *yOffset = yOffsets.values[2];
        *extra = -0.5f;
        *flag = 1;
        result = results.values[2];
        sprite_set_frame((char *)&owner->left, position);
        sprite_set_frame((char *)&owner->right, position);
        sprite_set_image((char *)&owner->left, g_ui->images, 21);
        sprite_set_image((char *)&owner->right, g_ui->images, 22);
    }
    return result;
}

/* func_0034A808 is in 0034A808.c. */

/* func_0034AA30 is built from 0034AA30.c. */

/* Moves the labels to follow the screen position, updates the meter and counts down the show timer. */
void meter_update(UiMeter *meter)
{
    float *labelPos = widget_get_position(&meter->panel);

    {
        float x = g_meter_first_label_offset_x;
        float px = (meter->position)[0];
        float y = g_meter_first_label_offset_y;
        labelPos[0] = x + px;
        labelPos[1] = y + (meter->position)[1];
    }

    labelPos = widget_get_position(&meter->frame);
    {
        float x = g_meter_second_label_offset_x;
        float px = (meter->position)[0];
        float y = g_meter_second_label_offset_y;
        labelPos[0] = x + px;
        labelPos[1] = y + (meter->position)[1];
    }

    meter_update_experience(meter);
    keyframes_update(&meter->tile_color, 1);

    if (meter->show_timer != 0) {
        int timeLeft = meter->show_timer - 1;
        meter->show_timer = timeLeft;
        if (timeLeft == 0) {
            meter->shown = 0;
            meter->flash_timer = 0;
            meter->direction = 1;
            func_00349630_2(&meter->panel_fade, -1);
            func_00349630_2(&meter->panel_scale, -1);
            func_00349630_2(&meter->frame_fade, -1);
            func_00349630_2(&meter->frame_scale, -1);
        }
    }
}

/* Draws the meter when it is visible: a ring of one segment per unit of the maximum at +4,
   filled up to the value at +0, with newly gained segments flashing. Probably the nanotech
   health display. */
void meter_draw(UiMeter *meter)
{
    if (meter->shown) {
        float x, y, size;
        int flip_mode, flash_color = 0, i;

        sprite_draw(&meter->panel);
        sprite_draw(&meter->frame);
        bar_draw(&meter->experience);
        x = 0;
        y = 0;
        size = 0;
        flip_mode = 0;
        if (meter->flash_timer) {
            flash_color = math_ping_pong_blend_values(-1, 0x22222222, 10, 0, 0);
            --meter->flash_timer;
        }
        for (i = 0; i < meter->max_health; i++) {
            int is_new = 0;
            float scale_x, scale_y;

            if (meter->flash_timer && i >= meter->old_max_health)
                is_new = 1;
            meter_place_tile(meter, meter->max_health, i, &x, &y, &size, &flip_mode);
            widget_set_position(&meter->tile, x, y, 0, 0);
            scale_x = size;
            scale_y = size;
            switch (flip_mode) {
            case 0:
                break;
            case 1:
                scale_x = -size;
                break;
            case 2:
                scale_y = -size;
                break;
            case 3:
                scale_y = -size;
                scale_x = -scale_x;
                break;
            }
            widget_set_scale(&meter->tile, scale_x, scale_y, 0, 0);
            if (meter->max_health < 21) {
                if (meter->health >= i + 1) {
                    sprite_set_image(&meter->tile, g_ui->images, 26);
                    if (is_new)
                        *(int *)widget_get_colors(&meter->tile) = flash_color;
                    else
                        *(float *)widget_get_colors(&meter->tile) = *meter->tile_colors;
                    sprite_draw(&meter->tile);
                }
                sprite_set_image(&meter->tile, g_ui->images, 25);
                *(int *)widget_get_colors(&meter->tile) = 0x55F0C070;
                sprite_draw(&meter->tile);
            } else {
                if (meter->health >= i + 1) {
                    sprite_set_image(&meter->tile, g_ui->images, 27);
                    if (is_new)
                        *(int *)widget_get_colors(&meter->tile) = flash_color;
                    else
                        *(float *)widget_get_colors(&meter->tile) = *meter->tile_colors;
                    sprite_draw(&meter->tile);
                }
                sprite_set_image(&meter->tile, g_ui->images, 24);
                *(int *)widget_get_colors(&meter->tile) = 0x55F0C070;
                sprite_draw(&meter->tile);
            }
        }
    }
}

/* Sets the position of the object to the two given numbers. */
void meter_set_position(UiMeter *object, f32 posX, f32 posY) {
    *(f32 *)object->position = posX;
    *(f32 *)((u8 *)object->position + 0x4) = posY;
}

/* Stores an argument at +1012; if the word at +1024 is zero it returns, else it clears +1024, sets +12 to 1 and calls one callee four times on this+468/604/740/876 with argument 1. */
/* Stores a value, and if a pending flag is set, clears it and restarts four fades. */
void meter_show(UiMeter *menu, int value)
{
    menu->show_timer = value;
    if (menu->direction == 0)
        return;
    menu->direction = 0;
    menu->shown = 1;
    func_00349630_2(&menu->panel_fade, 1);
    func_00349630_2(&menu->panel_scale, 1);
    func_00349630_2(&menu->frame_fade, 1);
    func_00349630_2(&menu->frame_scale, 1);
}



/* func_0034B2C8 is defined in 0034B2C8-hud.c. */

/* Reads the top byte of the color of the label at the end of the screen. */
unsigned int hud_get_ring_icon_alpha(UiHud *screen)
{
    unsigned int address = (unsigned int)widget_get_colors(screen->ring_slots);
    return *(unsigned int *)address & 0xff000000u;
}

extern void icon_set(char *, int, int);
/* Switches the screen mode and starts the matching sound. */
void hud_set_counts_other_items(UiHud *screen, int mode)
{
    screen->counts_other_items = mode;
    switch (mode) {
    case 0:
        icon_set(&screen->bolt_icon, 0x7567, 0);
        break;
    case 1:
        icon_set(&screen->bolt_icon, 0xEAA2, 0);
        break;
    }
}

/* Stores a value and, when a pending flag is set, restarts the screen fades and sound. */
void hud_show_ammo(UiHud *screen, void *sound, int value)
{
    screen->ammo_timer = value;
    if (screen->ammo_hidden != 0) {
        screen->ammo_hidden = 0;
        F72a1dff5_FUN_00349AB8(&screen->ammo_panel_morph, 0);
        F72a1dff5_FUN_00349AB8(&screen->ammo_frame_morph, 0);
        F72a1dff5_FUN_00349AB8(&screen->ammo_label_morph, 0);
        F72a1dff5_FUN_00349630(&screen->ammo_bar_fade, 1);
        F72a1dff5_FUN_00349AB8(&screen->weapon_icon_morph, 0);
        F72a1dff5_FUN_00336920(&screen->weapon_icon, sound, 0);
    }
    if (screen->has_fixed_weapon != 0) {
        F72a1dff5_FUN_00336920(&screen->weapon_icon, sound, 0);
    }
}

/* Stores a value and, when a pending flag is set, restarts six fades with a speed that depends on a setting. */
void hud_show_ring(UiHud *screen, int value)
{
    UiKeyframes *fade1;
    UiKeyframes *fade2;
    UiKeyframes *fade3;
    UiKeyframes *fade4;
    UiKeyframes *fade5;
    UiKeyframes *fade6;

    screen->ring_timer = value;
    if (screen->ring_hidden != 0) {
        screen->ring_hidden = 0;
        F01bd4546_FUN_00335E68(&screen->ring_cursor, 0);
        fade1 = &screen->ring_slot_fade;
        fade2 = &screen->ring_slot_scale;
        fade3 = &screen->ring_frame_fade;
        fade4 = &screen->ring_frame_scale;
        fade5 = &screen->ring_icon_fade;
        fade6 = &screen->ring_show;
        F01bd4546_FUN_00349630(fade1, 1);
        F01bd4546_FUN_00349630(fade2, 1);
        F01bd4546_FUN_00349630(fade3, 1);
        F01bd4546_FUN_00349630(fade4, 1);
        F01bd4546_FUN_00349630(fade5, 1);
        F01bd4546_FUN_00349630(fade6, 1);
        F01bd4546_FUN_00349678(fade1, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(fade2, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(fade3, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(fade4, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(fade5, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(fade6, *(s32 *)0x1A7B90 ? 0.14f : 0.116666675f);
    }
}

extern int g_menu_input_flags;
extern int math_ping_pong_blend_values(int, int, int, int, int);

extern float *sprite_get_frame(void *);
extern void widget_set_visible(void *, int);
/* Shows a label with a new color and value, and makes a sound if a button is held. */
void hud_select_ring_slot(UiHud *screen, int text, float value)
{
    int *color;
    UiSprite *label;
    if (g_menu_input_flags & 0xF000)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    label = &screen->ring_cursor;
    color = (int *)widget_get_colors((unsigned char *)label);
    *color = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    *sprite_get_frame(label) = value;
    widget_set_visible(label, text);
}

/* Stores a value and, when a pending flag is set, restarts four fades. */
void hud_show_bolts(UiHud *screen, int value)
{
    screen->bolt_timer = value;
    if (screen->bolts_hidden != 0) {
        screen->bolts_hidden = 0;
        F076896f4_FUN_00349AB8(&screen->bolt_panel_morph, 0);
        F076896f4_FUN_00349AB8(&screen->bolt_frame_morph, 0);
        F076896f4_FUN_00349AB8(&screen->bolt_label_morph, 0);
        F076896f4_FUN_00349AB8(&screen->bolt_icon_morph, 0);
    }
}

/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in a screen field. */
void hud_set_bolt_counter(UiHud *screen, s32 value) { *(s32 *)&screen->bolt_count = value; }
