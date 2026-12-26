#include "common.h"
#include "structs/ui.h"

/* Runs the input handler for the object's mode, then sets the positions of its child elements. */
extern void gadget_screen_move_grid(char *, int);
extern void gadget_screen_move_pair(char *, int);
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
/* Runs the pad handler for the menu's current mode, then moves all its parts to their places. */
int gadget_screen_update(UiGadgetScreen *menu,int buttons,int *outMode)
{
 LayoutPair offset;
 int *color;
 int mode;
 *outMode=menu->group;
 menu->selected=0;
 mode=menu->group;
 ref_L00_00345F70_00=-1;
 offset=g_selection_menu_title_offset;
 switch(mode) {
 case 0:*outMode=0;gadget_screen_move_grid(menu,buttons);break;
 case 3:*outMode=mode;gadget_screen_move_pair(menu,buttons);break;
 case 1:*outMode=mode;gadget_screen_move_column(menu,buttons);break;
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
