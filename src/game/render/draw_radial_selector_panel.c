#include "names.h"
/* func_0028D1E8 (3,056 bytes, 28 places): the radial weapon-select panel. Own unit:
 * -O2 -G8 -ffunction-sections -frac2-cse2-keep-const-vars -frac2-sched-barrier-anti
 * (config/cflags.txt; docs/build/compiler-notes.md). b1/b2 keep their own 0x8710 copies in
 * $s1/$s2 as retail, and the draw-1 argument copy issues before `lui $a1`. Owner standard of
 * 12 November 2026 for the switches.
 */
#include "common.h"

typedef struct { int xy[8][2]; } RadialPositions;
typedef struct { int ids[8]; } RadialLabels;
typedef struct { int icon, frame; int rest[5]; } RadialItem;
extern RadialPositions g_radial_positions;
extern RadialLabels g_radial_labels;
extern short g_weapon_wheel_slot_state[] __attribute__((sda));
extern int g_radial_slot_count;
extern RadialItem **g_radial_menu_pages;
extern int g_radial_menu_page_index __attribute__((sda));
extern char *g_resident_data_base;
extern float g_hud_scale;
extern float IntToFloat(int);
extern float FastAddRotations(float,float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern void *table_find_by_id(char *,int);
extern void gfx_draw_scaled_object_two_axes(char *,int,float,float,float,float,float);
extern int math_ping_pong_blend_values(int,int,int,int,int);
extern void AppendScreenRectPacket(int,int,int,int,unsigned long,int);
extern int GetIconFrame(int,int);
extern void hud_draw_sprite_gradient(int,int,int,int,int,int *);
extern char *GetLocalizedString(int);
extern int func_001157AC(char *);
extern int FastTweenColor(int,int,float);
extern int text_draw_centered_small(int,int,u64,char *,int);

/* Draws one piece of the menu background at x 129, with y taken from `base_y` times the HUD
   scale, rounded by adding `rounding`, at horizontal and vertical scales `scale_x` and `scale_y`
   and rotation `rotation`. */
static __inline__ void draw_background(char *texture, int color, float scale_x, float scale_y, float rotation, float base_y, float rounding)
{
    gfx_draw_scaled_object_two_axes(texture, color, 129.0f, (float)(int)(g_hud_scale * base_y + rounding), scale_x, scale_y, rotation);
}

/* Draws the round weapon-select menu with its background, weapon icons and the name of the chosen weapon. */
int DrawRadialSelectorPanel(unsigned char *menu)
{
    int total = g_weapon_wheel_slot_state[2] + g_weapon_wheel_slot_state[4] + g_weapon_wheel_slot_state[3];
    RadialPositions positions = g_radial_positions;
    int colors[4], colors2[4];
    float open_fade, label_fade, angle;
    float one, zero, minus, scale, half;
    char *tex;
    int b3 = 0x8710;
    int b0, b1, b2;
    int selected_slot;
    char *label_text;
    int i, selectedAvailable, x, y, frame, available, color, previous;
    unsigned char *fade = menu + 0x70;
    open_fade = IntToFloat(menu[0x70]) / IntToFloat(8);
    if (open_fade > 1.0f) open_fade = 1.0f;
    else if (open_fade < 0.0f) open_fade = 0.0f;
    label_fade = IntToFloat(fade[1]) / IntToFloat(8);
    if (label_fade > 1.0f) label_fade = 1.0f;
    else if (label_fade < 0.0f) label_fade = 0.0f;
    b0 = 0x8710;
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 8);
    do {
        scale = 208.0f;
        half = 0.5f;
        one = 1.0f;
        zero = 0.0f;
        draw_background(tex, 0x60442D00, one, one, zero, scale, half);
        minus = -1.0f;
        b1 = 0x8710;
        b2 = 0x8710;
    } while (0);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 9);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 10);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 11);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 12);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 13);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 14);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 15);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 7);
    draw_background(tex, 0x60442D00, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b0, 7);
    draw_background(tex, 0x60442D00, minus, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b1, 134);
    draw_background(tex, 0x55F0C070, one, one, zero, scale, half);
    tex = (char *)table_find_by_id(g_resident_data_base + b2, 134);
    draw_background(tex, 0x55F0C070, minus, one, zero, scale, half);
    if (*(int *)(menu+0x74) >= 0) {
        colors[0] = math_ping_pong_blend_values(0x80442D00,0x80FFDE8D,25,0,0);
        previous = *(int *)(menu+0x74)-1;
        if (previous < 0) previous = 7;
        draw_background((char *)table_find_by_id(g_resident_data_base + b3, 16), colors[0], one, one, (float)previous, scale, half);
        {
            int k = *(int *)(menu+0x74);
            AppendScreenRectPacket(positions.xy[k][0],(int)((float)positions.xy[k][1]*g_hud_scale+half),
                positions.xy[k][0]+33,(int)((float)(positions.xy[k][1]+7)*g_hud_scale+half),colors[0],0);
        }
    }
    selectedAvailable = 0;
    for (i=0;i<g_radial_slot_count;i++) {
        angle = FastAddRotations((float)i * 2.0f * 3.1415927f / (float)g_radial_slot_count - 3.1415927f,1.5707964f);
        x = (int)(math_fast_sin_or_cos_a(angle)*80.0f)+114;
        y = (int)(math_fast_sin_or_cos_b(angle)*75.0f)+192;
        if (!g_radial_menu_pages[g_radial_menu_page_index][i].icon) continue;
        frame = g_radial_menu_pages[g_radial_menu_page_index][i].frame;
        previous = 0;
        if (frame == 6 && !g_weapon_wheel_slot_state[1]) frame = 7;
        available = 0;
        switch (frame) {
        case 2:
            if (g_weapon_wheel_slot_state[0]) {
                if (i == *(int *)(menu+0x74)) selectedAvailable=1;
                colors[3]=colors[2]=colors[1]=colors[0]=0x6000FF00;
                available=1; previous=1;
            }
            break;
        case 3:
            if (g_weapon_wheel_slot_state[0]) {
                if (i == *(int *)(menu+0x74)) selectedAvailable=1;
                colors[3]=colors[2]=colors[1]=colors[0]=0x6029A1FF;
                previous=1; available=1;
            }
            break;
        case 0:
            if (g_weapon_wheel_slot_state[0] && total < g_weapon_wheel_slot_state[0]) {
                if (i == *(int *)(menu+0x74)) selectedAvailable=1;
                colors[3]=colors[2]=colors[1]=colors[0]=0x600000FF;
                previous=1; available=1;
            }
            break;
        case 1:
            if (g_weapon_wheel_slot_state[0] && total < g_weapon_wheel_slot_state[0]) {
                if (i == *(int *)(menu+0x74)) selectedAvailable=1;
                colors[3]=colors[2]=colors[1]=colors[0]=0x60FF0000;
                previous=1; available=1;
            }
            break;
        case 6: case 7:
            if (g_weapon_wheel_slot_state[2]) { if (i == *(int *)(menu+0x74)) selectedAvailable=1; available=1; }
            break;
        case 4:
            if (g_weapon_wheel_slot_state[3]) { if (i == *(int *)(menu+0x74)) selectedAvailable=1; available=1; }
            break;
        case 8:
            if (g_weapon_wheel_slot_state[4]) { if (i == *(int *)(menu+0x74)) selectedAvailable=1; available=1; }
            break;
        case 9:
            if (g_weapon_wheel_slot_state[0]) { if (i == *(int *)(menu+0x74)) selectedAvailable=1; available=1; }
            break;
        }
        if (previous) hud_draw_sprite_gradient(GetIconFrame(g_radial_menu_pages[g_radial_menu_page_index][i].icon,10),x+2,y+2,28,26,colors);
        if (available) {
            colors2[3]=colors2[2]=colors2[1]=colors2[0]=0x80FFDE8D;
        } else {
            colors2[3]=colors2[2]=colors2[1]=colors2[0]=0x40808080;
        }
        hud_draw_sprite_gradient(GetIconFrame(g_radial_menu_pages[g_radial_menu_page_index][i].icon,frame),x,y,30,28,colors2);
    }
    selected_slot = *(int *)(menu+0x74);
    if (selectedAvailable && selected_slot>=0 && selected_slot<8) {
        RadialLabels labels=g_radial_labels;
        int id=labels.ids[selected_slot];
        if (id==0x2F34 && g_weapon_wheel_slot_state[1]) id=0x2F35;
        label_text=(char *)GetLocalizedString(id);
        if (label_text && func_001157AC(label_text)) {
            float alpha = label_fade * open_fade;
            do {
                color=FastTweenColor(0x00E0C0A0,0x80E0C0A0,alpha);
                previous=FastTweenColor(0,0x80000000,alpha);
                text_draw_centered_small(128,(int)(g_hud_scale*200.0f+0.5f),previous,label_text,-1);
                text_draw_centered_small(129,(int)(g_hud_scale*201.0f+0.5f),color,label_text,-1);
            } while (0);
        }
    }
    return *(int *)(menu+0x58);
}
