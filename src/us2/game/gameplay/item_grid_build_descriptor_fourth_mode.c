#include "common.h"
#include "structs/ui_us2.h"

extern void DrawItemGrid(int *);
extern char g_selection_menu_rows[];
extern int g_item_grid_build_fourth_desc_a __attribute__((sda));
extern int g_item_grid_build_fourth_desc_b __attribute__((sda));
extern int g_item_grid_build_fourth_desc_c __attribute__((sda));
extern int g_item_grid_build_fourth_desc_d __attribute__((sda));
extern int g_item_grid_build_fourth_desc_e __attribute__((sda));
extern int g_item_grid_build_fourth_desc_f __attribute__((sda));
extern int g_item_grid_build_fourth_desc_g __attribute__((sda));

/* Draws the large selection menu page for its fourth mode (USA v2.00 copy). */
void item_grid_build_descriptor_fourth_mode_us2(char *menu)
{
    int desc[23];

    desc[20] = 0;
    desc[11] = 0;
    desc[13] = 0;
    desc[21] = 1;
    desc[19] = *(int *)(menu + 0x504);
    desc[21] = ((*(int *)(menu + 0x508) ^ 3) == 0);
    desc[3] = *(int *)(menu + 0x4FC);
    desc[4] = *(int *)(menu + 0x500);
    desc[16] = (int)(menu + 0x4B8);
    desc[9] = (int)&g_item_grid_build_fourth_desc_g;
    desc[14] = 3;
    desc[1] = g_item_grid_build_fourth_desc_a;
    desc[2] = g_item_grid_build_fourth_desc_b;
    desc[0] = (int)g_selection_menu_rows;
    desc[17] = (int)(menu + 0x220);
    desc[10] = (int)(menu + 0x130);
    desc[12] = (int)(menu + 0x17C);
    desc[15] = (int)(menu + 0x278);
    desc[18] = *(int *)(menu + 0x470);
    desc[8] = (int)&g_item_grid_build_fourth_desc_f;
    desc[7] = (int)&g_item_grid_build_fourth_desc_e;
    desc[6] = (int)&g_item_grid_build_fourth_desc_d;
    desc[5] = (int)&g_item_grid_build_fourth_desc_c;
    desc[22] = 1;
    DrawItemGrid(desc);
}

extern char g_item_grid_second_mode_rows[];
extern int g_item_grid_build_second_desc_a __attribute__((sda));
extern int g_item_grid_build_second_desc_b __attribute__((sda));
extern int g_item_grid_build_second_desc_c __attribute__((sda));
extern int g_item_grid_build_second_desc_d __attribute__((sda));
extern int g_item_grid_build_second_desc_e __attribute__((sda));
extern int g_item_grid_build_second_desc_f __attribute__((sda));
extern int g_item_grid_build_second_desc_g __attribute__((sda));

/* Draws the large selection menu page for its second mode (USA v2.00 copy). */
void item_grid_build_descriptor_second_mode_us2(char *menu)
{
    int desc[23];

    desc[20] = 0;
    desc[14] = 1;
    desc[11] = 0;
    desc[13] = 0;
    desc[21] = 1;
    desc[19] = *(int *)(menu + 0x504);
    desc[21] = ((*(int *)(menu + 0x508) ^ 1) == 0);
    desc[3] = *(int *)(menu + 0x4FC);
    desc[4] = *(int *)(menu + 0x500);
    desc[16] = (int)(menu + 0x4B8);
    desc[9] = (int)&g_item_grid_build_second_desc_g;
    desc[1] = g_item_grid_build_second_desc_a;
    desc[2] = g_item_grid_build_second_desc_b;
    desc[0] = (int)g_item_grid_second_mode_rows;
    desc[17] = (int)(menu + 0x220);
    desc[10] = (int)(menu + 0x130);
    desc[12] = (int)(menu + 0x17C);
    desc[15] = (int)(menu + 0x278);
    desc[18] = *(int *)(menu + 0x470);
    desc[8] = (int)&g_item_grid_build_second_desc_f;
    desc[7] = (int)&g_item_grid_build_second_desc_e;
    desc[6] = (int)&g_item_grid_build_second_desc_d;
    desc[5] = (int)&g_item_grid_build_second_desc_c;
    desc[22] = 1;
    DrawItemGrid(desc);
}

extern void gadget_screen_move_grid_us2(char *, int);
extern void gadget_screen_move_pair_us2(char *, int);
extern void gadget_screen_move_column(char *, int);
extern int g_menu_input_flags __attribute__((section(".data")));
extern int math_ping_pong_blend_values(int,int,int,int,int);
extern int *widget_get_colors(void *);
extern void widget_set_position(void *,float,float,float,float);
extern int ref_L00_00345F70_00 __attribute__((sda));
typedef struct {float x,y;} LayoutPair;
extern LayoutPair g_selection_menu_title_offset __attribute__((section(".data")));
extern float g_selection_menu_first_widget_x __attribute__((sda));
extern float g_selection_menu_second_widget_x __attribute__((sda));
extern float g_selection_menu_third_widget_x __attribute__((sda));
extern float g_selection_menu_fourth_widget_x __attribute__((sda));
extern float g_selection_menu_frame_widget_x __attribute__((sda));
extern float g_selection_menu_body_text_x __attribute__((sda));
extern float g_selection_menu_label_text_x __attribute__((sda));
extern float g_selection_menu_text_a_x __attribute__((sda));
extern float g_selection_menu_text_b_x __attribute__((sda));
extern float g_selection_menu_text_c_x __attribute__((sda));
extern float g_selection_menu_first_widget_y[] __attribute__((sda));
extern float g_selection_menu_second_widget_y[] __attribute__((sda));
extern float g_selection_menu_third_widget_y[] __attribute__((sda));
extern float g_selection_menu_fourth_widget_y[] __attribute__((sda));
extern float g_selection_menu_frame_widget_y[] __attribute__((sda));
extern float g_selection_menu_body_text_y[] __attribute__((sda));
extern float g_selection_menu_label_text_y[] __attribute__((sda));
extern float g_selection_menu_text_a_y[] __attribute__((sda));
extern float g_selection_menu_text_b_y[] __attribute__((sda));
extern float g_selection_menu_text_c_y[] __attribute__((sda));

/* Updates the selection menu: runs the input handler for the current mode, blends the cursor color and
   places the widgets relative to the menu position; returns 0 (USA v2.00 copy). */
int gadget_screen_update_us2(UiGadgetScreen *menu,int buttons,int *out)
{
 LayoutPair offset;
 int *color;
 int mode;
 *out=menu->group;
 menu->selected=0;
 mode=menu->group;
 ref_L00_00345F70_00=-1;
 offset=g_selection_menu_title_offset;
 switch(mode) {
 case 0:*out=0;gadget_screen_move_grid_us2(menu,buttons);break;
 case 3:*out=mode;gadget_screen_move_pair_us2(menu,buttons);break;
 case 1:*out=mode;gadget_screen_move_column(menu,buttons);break;
 }
 if(g_menu_input_flags&0xf000) math_ping_pong_blend_values(0,0,1,0,1);
 color=widget_get_colors(&menu->cursor);
 *color=math_ping_pong_blend_values(0x60442d00,0x70fffeed,20,0,0);
 widget_set_position((char *)menu+0x0,g_selection_menu_first_widget_x+(menu->position)[0],g_selection_menu_first_widget_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->inner,g_selection_menu_second_widget_x+(menu->position)[0],g_selection_menu_second_widget_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->frame,g_selection_menu_third_widget_x+(menu->position)[0],g_selection_menu_third_widget_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->border,g_selection_menu_fourth_widget_x+(menu->position)[0],g_selection_menu_fourth_widget_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->panel,g_selection_menu_frame_widget_x+(menu->position)[0],g_selection_menu_frame_widget_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->title,offset.x+(menu->position)[0],offset.y+(menu->position)[1],0.0f,0.0f);
 widget_set_position(menu->group_titles,g_selection_menu_body_text_x+(menu->position)[0],g_selection_menu_body_text_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->hint,g_selection_menu_label_text_x+(menu->position)[0],g_selection_menu_label_text_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->group_titles[1],g_selection_menu_text_a_x+(menu->position)[0],g_selection_menu_text_a_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->group_titles[2],g_selection_menu_text_b_x+(menu->position)[0],g_selection_menu_text_b_y[0]+(menu->position)[1],0.0f,0.0f);
 widget_set_position(&menu->group_titles[3],g_selection_menu_text_c_x+(menu->position)[0],g_selection_menu_text_c_y[0]+(menu->position)[1],0.0f,0.0f);
 return 0;
}

typedef struct { unsigned int lo; unsigned int hi; } Word2_462A8;
extern char g_menu_item_table_second[];
extern Word2_462A8 g_info_word_pair_page __attribute__((nosda));
extern int g_item_grid_page_desc_a __attribute__((sda));
extern int g_item_grid_page_desc_b __attribute__((sda));
extern int g_item_grid_page_desc_c __attribute__((sda));
extern int g_item_grid_page_desc_d __attribute__((sda));
extern int g_item_grid_page_desc_e __attribute__((sda));
extern int g_item_grid_page_desc_f __attribute__((sda));
extern int g_item_grid_page_desc_g __attribute__((sda));
static __inline__ void initDescriptor_462A8(int *desc) { desc[20] = 0; desc[21] = 1; }

/* Draws the large selection menu page for its first mode (USA v2.00 copy). */
void gadget_screen_draw_page_us2(UiGadgetScreen *menu)
{
    struct { Word2_462A8 q; int desc[23] __attribute__((aligned(16))); } local;

    local.q = g_info_word_pair_page;

    initDescriptor_462A8(local.desc);
    local.desc[19] = menu->selected;
    local.desc[21] = (menu->group == 0);
    local.desc[3] = menu->column;
    local.desc[4] = menu->row;
    local.desc[16] = (int)menu->name;
    local.desc[9] = (int)&g_item_grid_page_desc_g;
    local.desc[1] = g_item_grid_page_desc_a;
    local.desc[2] = g_item_grid_page_desc_b;
    local.desc[0] = (int)g_menu_item_table_second;
    local.desc[17] = (int)&menu->name_label;
    local.desc[10] = (int)&menu->panel;
    local.desc[12] = (int)&menu->cursor;
    local.desc[15] = (int)&menu->icon;
    local.desc[18] = (int)menu->position;
    local.desc[8] = (int)&g_item_grid_page_desc_f;
    local.desc[7] = (int)&g_item_grid_page_desc_e;
    local.desc[6] = (int)&g_item_grid_page_desc_d;
    local.desc[5] = (int)&g_item_grid_page_desc_c;
    local.desc[14] = 0;
    local.desc[11] = 0;
    local.desc[13] = 0;
    local.desc[20] = (int)&local.q;
    local.desc[22] = 1;
    DrawItemGrid(local.desc);
}
