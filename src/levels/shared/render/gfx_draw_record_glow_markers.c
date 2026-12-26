#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw15Vars {
    /* 0x00 */ u8 pad_00[0x104];
    /* 0x104 */ s32 list_index;
} GfxDraw15Vars;

typedef int TI128 __attribute__((mode(TI)));

extern s32 g_record_list_count;
extern u16 **g_record_lists;
extern char *g_record_table;
extern char g_record_glow_marker_vec[8] __attribute__((sda));
extern char g_camera_l02_position[];

extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern int math_lerp_int_fraction(int, int, float);
extern void gfx_l00_draw_billboard_quad(void *, int, float, float);

/* Draws a glowing marker at each record in the list the moby selects (index at pvars +0x104)
   that faces the camera closely enough. The more directly a record faces the camera, the
   brighter its marker. */
void gfx_draw_record_glow_markers(Moby *moby) {
    GfxDraw15Vars *vars = moby->pvars;
    s32 list_index = vars->list_index;
    u16 *list_start;
    u16 *entry;
    char *record;
    float position[4];
    float offset[4];
    float to_camera[4];
    float facing[4];
    float alignment;

    if (list_index == -1)
        return;
    if (list_index >= g_record_list_count)
        return;
    list_start = g_record_lists[list_index];
    if (list_start == 0)
        return;
    entry = list_start;
    do {
        record = g_record_table + ((*entry & 0x7FFF) << 6);
        *(TI128 *)position = *(TI128 *)(record + 0x30);
        matrix_mul_vec3(offset, g_record_glow_marker_vec, record);
        FastVecAdd(position, position, offset);
        FastVecSub(to_camera, g_camera_l02_position, position);
        vec_scale_to_length(to_camera, to_camera, 1.0f);
        FastVecScale(facing, record + 0x20, -1.0f);
        alignment = FastVecDot(to_camera, facing);
        if (alignment > 0.5f) {
            alignment = alignment - 0.5f;
            alignment = alignment + alignment;
            gfx_l00_draw_billboard_quad(position, math_lerp_int_fraction(0xFF8020, 0x88FF8020, alignment * alignment), 3.0f, 1.0f);
        }
    } while ((s16)*entry++ >= 0);
}
