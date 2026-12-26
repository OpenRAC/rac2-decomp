#include "common.h"
#include "structs/ui_us2.h"

extern float *widget_get_position(void *);
extern void gfx_enable_screen_flag(void);
extern int label_get_width(void *);
extern void label_draw_us2(void *);
extern void gfx_draw_screen_rectangle(int,int,int,int,int,void *);
extern int *widget_get_colors(u8 *);
extern void widget_set_scale(void *,float,float,float,float);
extern void label_set_text(void *,int);
extern char *GetLocalizedString(int);
typedef struct {unsigned int first,second;} MenuColors;
/* func_US2_00348E70, the USA v2.00 copy of func_00348138: the same C, where the fields move 0x10 on,
   text id 0x31E4 becomes 0x307A and the call to func_0027F120 at the top is gone. */
/* Draws the option list rows: each label at its row position, with a highlight box around the selected
   row when the highlight flag is set. (USA v2.00) */
void option_list_draw_rows_us2(UiOptionList *menu)
{
    float *position=widget_get_position(&menu->label);
    int i=0;
    MenuColors colors, first, second;
    position[0]=(menu->position)[0];
    for(i=0;i<menu->count;i++) {
        int offset=i*20;
        position[1]=(float)(menu->first_y+menu->row_height*i)+(menu->position)[1];
        widget_set_scale(&menu->label,*(float *)(offset+(unsigned int)menu->rows),0.0f,0.0f,0.0f);
        if(*(int *)(offset+(unsigned int)menu->rows+4)==0x307a) position[1]+=3.0f;
        if(menu->text_is_pointer) label_set_text(&menu->label,*(int *)(offset+(unsigned int)menu->rows+4));
        else label_set_text(&menu->label,GetLocalizedString(*(int *)(offset+(unsigned int)menu->rows+4)));
        { char *entry=(char *)menu+i*4;
            if(*(int *)(entry+0x6c)) {
                if(menu->marked_row==i) {
                    int x,y;
                    first.second=first.first=((unsigned int)menu->selected_color&0xffffff)|0x20000000;
                    colors=first;
                    x=(int)(position[0]-(float)(label_get_width(&menu->label)>>1)-2.0f-16.0f);
                    y=(int)(position[1]+2.0f);
                    gfx_draw_screen_rectangle(x,y,(int)(position[0]-(float)(label_get_width(&menu->label)>>1)-2.0f-16.0f+8.0f),(int)(position[1]-2.0f+16.0f),0,&colors);
                }
                if(menu->selected==i) {
                    *(int *)widget_get_colors((u8 *)menu)=menu->selected_color;
                    if(menu->marks_selected) {
                        int x,y;
                        second.second=second.first=((unsigned int)menu->selected_color&0xffffff)|0x20000000;
                        colors=second;
                        x=(int)(position[0]-(float)(label_get_width(&menu->label)>>1)-8.0f);
                        y=(int)(position[1]-2.0f);
                        gfx_draw_screen_rectangle(x,y,(int)(position[0]+(float)(label_get_width(&menu->label)>>1)+9.0f),(int)(position[1]+2.0f+16.0f),0,&colors);
                    }
                } else *(int *)widget_get_colors((u8 *)menu)=menu->normal_color;
            } else *(int *)widget_get_colors((u8 *)menu)=menu->disabled_color;
        }
        label_draw_us2(&menu->label);
    }
    gfx_enable_screen_flag();
}
