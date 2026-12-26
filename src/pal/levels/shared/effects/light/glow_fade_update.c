#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GlowFadeUpdateVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u32 unk_50;
} GlowFadeUpdateVars;

extern int math_random_int_below(int);
extern void DeleteMoby(char *);
extern void moby_set_state(char *, int, int);
extern float g_effect_fade_value_b;
extern char g_cam_follow_matrix[];
extern int cam_moby_update_pal(char *);
extern int subtract_integer_with_clamp(int);
extern float math_fabs(float);
extern float FastVecDot(char *, char *);
extern int FastTweenColor(unsigned int, int, float);
extern void set_moby_color(char *, int, int, int);

/* Fades the glow object in and out: opens it when its trigger fires, retires it after two ticks of its counter, and keeps its colour pulsing. */
void glow_fade_update_pal(Moby *obj)
{
    GlowFadeUpdateVars *rig = obj->pvars;
    float shade;
    unsigned int base;
    int color, green, blue;

    switch (obj->state) {
    case 0:
        if (cam_moby_update_pal(obj) != 0 || (g_effect_fade_value_b > 0.8f && math_random_int_below(10) == 0)) {
            moby_set_state(obj, 1, -1);
            obj->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update_pal(obj);
        if (obj->alpha < 2) {
            DeleteMoby(obj);
            return;
        }
        obj->alpha -= 2;
        break;
    }
    shade = math_fabs(FastVecDot(obj->rot_rows, g_cam_follow_matrix));
    shade = shade * (shade * shade * shade * shade);
    if (obj->state_time != 0) {
        shade = (float)(10 - subtract_integer_with_clamp(obj->state_time - 10)) * 0.1f;
        obj->state_time = obj->state_time - 1;
    } else if (math_random_int_below(0x2D) == 0) {
        obj->state_time = 0x14;
    }
    base = rig->unk_50;
    if ((base >> 24) != 0)
        shade = shade * 0.8f;
    color = FastTweenColor(base, -1, shade);
    blue = (color >> 16) & 0xFF;
    green = (color >> 8) & 0xFF;
    set_moby_color(obj, color & 0xFF, green, blue);
}
