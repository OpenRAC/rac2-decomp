#include "names.h"
/* Runs the input handler for the object's mode, then sets the positions of its child elements. */
#include "include_asm.h"
#include "names.h"
extern void selection_grid_handle_input(char *, int);
extern void selection_menu_handle_two_entry_input(char *, int);
extern void HandleColumnSelectionInput(char *, int);
extern int g_menu_input_flags __attribute__((section(".data")));
extern int math_ping_pong_blend_values(int,int,int,int,int);
extern int *object_get_fourth_field(void *);
extern void object_set_first_float4(void *,float,float,float,float);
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
int selection_menu_update_layout(char *menu,int buttons,int *outMode)
{
 LayoutPair offset;
 int *color;
 int mode;
 *outMode=*(int *)(menu+0x498);
 *(int *)(menu+0x494)=0;
 mode=*(int *)(menu+0x498);
 ref_L00_00345F70_00=-1;
 offset=g_selection_menu_title_offset;
 switch(mode) {
 case 0:*outMode=0;selection_grid_handle_input(menu,buttons);break;
 case 3:*outMode=mode;selection_menu_handle_two_entry_input(menu,buttons);break;
 case 1:*outMode=mode;HandleColumnSelectionInput(menu,buttons);break;
 }
 if(g_menu_input_flags&0xf000) math_ping_pong_blend_values(0,0,1,0,1);
 color=object_get_fourth_field(menu+0x17c);
 *color=math_ping_pong_blend_values(0x60442d00,0x70fffeed,20,0,0);
 object_set_first_float4(menu+0x0,g_selection_menu_first_widget_x+(*(float **)(menu+0x400))[0],g_selection_menu_first_widget_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x4c,g_selection_menu_second_widget_x+(*(float **)(menu+0x400))[0],g_selection_menu_second_widget_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x98,g_selection_menu_third_widget_x+(*(float **)(menu+0x400))[0],g_selection_menu_third_widget_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0xe4,g_selection_menu_fourth_widget_x+(*(float **)(menu+0x400))[0],g_selection_menu_fourth_widget_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x130,g_selection_menu_frame_widget_x+(*(float **)(menu+0x400))[0],g_selection_menu_frame_widget_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x1c8,offset.x+(*(float **)(menu+0x400))[0],offset.y+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x2e0,g_selection_menu_body_text_x+(*(float **)(menu+0x400))[0],g_selection_menu_body_text_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x298,g_selection_menu_label_text_x+(*(float **)(menu+0x400))[0],g_selection_menu_label_text_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x328,g_selection_menu_text_a_x+(*(float **)(menu+0x400))[0],g_selection_menu_text_a_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x370,g_selection_menu_text_b_x+(*(float **)(menu+0x400))[0],g_selection_menu_text_b_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 object_set_first_float4(menu+0x3b8,g_selection_menu_text_c_x+(*(float **)(menu+0x400))[0],g_selection_menu_text_c_y[0]+(*(float **)(menu+0x400))[1],0.0f,0.0f);
 return 0;
}
