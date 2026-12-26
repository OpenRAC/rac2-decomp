#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

typedef struct {Vec4 corners[4];u32 colors[4];Vec4 uv[2];u64 state[4];} SurfacePacket;
extern void mat_build_basis_from_vecs(void *,void *,void *);
/* Retail translates the matrix along its first axis by the incoming f12 value. */
extern void moby_add_scaled_vec_to_offset(char *,float);
extern void gfx_build_transformed_rows(void *,void *,float,float,float);
extern void part_l03_init_effect_record(unsigned char *,int,int,int);
/* Draws a small textured quad at the object, picking a random texture scroll each frame. */
void gfx_draw_scrolling_surface_quad(void *argument)
{
    Moby *object=argument;
    SurfacePacket packet;
    float matrix[16];
    Vec4 transformed,source;
    char *state=object->pvars;
    int texture;
    source.q=0;
    source.f[0]=*(float *)((u8 *)state + 0x10);source.f[1]=*(float *)((u8 *)state + 0x14);source.f[2]=*(float *)((u8 *)state + 0x18);source.f[3]=1.0f;
    transformed.q=source.q;
    matrix_mul_vec3(&transformed,&transformed,object->rot_rows);
    mat_build_basis_from_vecs(matrix,object->position,&transformed);
    moby_add_scaled_vec_to_offset((char *)matrix,*(float *)((u8 *)state + 0x1C));
    gfx_build_transformed_rows(&packet,matrix,*(float *)((u8 *)state + 0x20),*(float *)((u8 *)state + 0x24),0.0f);
    switch(object->state) {
    case 0:
    case 1:
    case 2:
        texture=math_random_int_range(0,1);
        part_l03_init_effect_record((unsigned char *)&packet,*(int *)((u8 *)state + (0x28+texture*4)),2,(int)0x80808080);
        packet.uv[0].f[0]=math_random_float_range(0.0f,1.0f-*(float *)((u8 *)state + 8));
        packet.uv[0].f[1]=math_random_float_range(0.0f,1.0f-*(float *)((u8 *)state + 8));
        packet.uv[0].f[2]=packet.uv[0].f[0];
        packet.uv[0].f[3]=packet.uv[0].f[1]+*(float *)((u8 *)state + 8);
        packet.uv[1].f[0]=packet.uv[0].f[0]+*(float *)((u8 *)state + 8);
        packet.uv[1].f[1]=packet.uv[0].f[1];
        packet.uv[1].f[2]=packet.uv[0].f[0]+*(float *)((u8 *)state + 8);
        packet.uv[1].f[3]=packet.uv[0].f[1]+*(float *)((u8 *)state + 8);
        break;
    case 3:
        texture=(*(int *)((u8 *)state + 0x0C)/ *(int *)((u8 *)state + 0x3C))%3;
        part_l03_init_effect_record((unsigned char *)&packet,*(int *)((u8 *)state + (0x30+texture*4)),2,(int)0x80808080);
        break;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    draw_world_quad(&packet,0,0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
