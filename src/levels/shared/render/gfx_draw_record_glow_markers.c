#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw15Vars {
    /* 0x00 */ u8 pad_00[0x104];
    /* 0x104 */ s32 list_index;
} GfxDraw15Vars;


extern s32 g_tie_group_count_l02;
extern u16 **g_instance_groups_l02;
extern char *g_tie_matrix_table_l02;
extern char g_record_glow_marker_vec[8] __attribute__((sda));
extern CameraSystem g_camera_l02;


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
    if (list_index >= g_tie_group_count_l02)
        return;
    list_start = g_instance_groups_l02[list_index];
    if (list_start == 0)
        return;
    entry = list_start;
    do {
        record = g_tie_matrix_table_l02 + ((*entry & 0x7FFF) << 6);
        vec_copy(position, record + 0x30);
        matrix_mul_vec3(offset, g_record_glow_marker_vec, record);
        FastVecAdd(position, position, offset);
        FastVecSub(to_camera, g_camera_l02.pos, position);
        vec_scale_to_length(to_camera, to_camera, 1.0f);
        FastVecScale(facing, record + 0x20, -1.0f);
        alignment = FastVecDot(to_camera, facing);
        if (alignment > 0.5f) {
            alignment = alignment - 0.5f;
            alignment = alignment + alignment;
            gfx_draw_billboard_quad_l00(position, math_lerp_int_fraction(0xFF8020, 0x88FF8020, alignment * alignment), 3.0f, 1.0f);
        }
    } while ((s16)*entry++ >= 0);
}
