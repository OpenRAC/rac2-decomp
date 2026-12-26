#include "common.h"
#include "structs/ui.h"

extern float *widget_get_position(void *);
extern void gfx_disable_screen_flag(void),gfx_enable_screen_flag(void);
extern int label_get_width(void *);
extern void label_draw(void *);
extern void gfx_draw_screen_rectangle(int,int,int,int,int,void *);
extern int *widget_get_colors(u8 *);
extern void widget_set_scale(void *,float,float,float,float);
extern void label_set_text(void *,int);
extern char *func_00288FB8_2(int);
typedef struct {unsigned int first,second;} MenuColors;
/* Draws the rows of an option list and marks the highlighted row with boxes behind its text. */
void option_list_draw_rows(UiOptionList *menu)
{
    float *pos=widget_get_position(&menu->label);
    int i=0;
    MenuColors colors, first, second;
    gfx_disable_screen_flag();
    pos[0]=(menu->position)[0];
    for(i=0;i<menu->count;i++) {
        int offset=i*20;
        pos[1]=(float)(menu->first_y+menu->row_height*i)+(menu->position)[1];
        widget_set_scale(&menu->label,*(float *)(offset+(unsigned int)menu->rows),0.0f,0.0f,0.0f);
        if(*(int *)(offset+(unsigned int)menu->rows+4)==0x31e4) pos[1]+=3.0f;
        if(menu->text_is_pointer) label_set_text(&menu->label,*(int *)(offset+(unsigned int)menu->rows+4));
        else label_set_text(&menu->label,func_00288FB8_2(*(int *)(offset+(unsigned int)menu->rows+4)));
        { char *entry=(char *)menu+i*4;
            if(*(int *)(entry+0x5c)) {
                if(menu->marked_row==i) {
                    int x,y;
                    first.second=first.first=((unsigned int)menu->selected_color&0xffffff)|0x20000000;
                    colors=first;
                    x=(int)(pos[0]-(float)(label_get_width(&menu->label)>>1)-2.0f-16.0f);
                    y=(int)(pos[1]+2.0f);
                    gfx_draw_screen_rectangle(x,y,(int)(pos[0]-(float)(label_get_width(&menu->label)>>1)-2.0f-16.0f+8.0f),(int)(pos[1]-2.0f+16.0f),0,&colors);
                }
                if(menu->selected==i) {
                    *(int *)widget_get_colors((u8 *)menu)=menu->selected_color;
                    if(menu->marks_selected) {
                        int x,y;
                        second.second=second.first=((unsigned int)menu->selected_color&0xffffff)|0x20000000;
                        colors=second;
                        x=(int)(pos[0]-(float)(label_get_width(&menu->label)>>1)-8.0f);
                        y=(int)(pos[1]-2.0f);
                        gfx_draw_screen_rectangle(x,y,(int)(pos[0]+(float)(label_get_width(&menu->label)>>1)+9.0f),(int)(pos[1]+2.0f+16.0f),0,&colors);
                    }
                } else *(int *)widget_get_colors((u8 *)menu)=menu->normal_color;
            } else *(int *)widget_get_colors((u8 *)menu)=menu->disabled_color;
        }
        label_draw(&menu->label);
    }
    gfx_enable_screen_flag();
}
