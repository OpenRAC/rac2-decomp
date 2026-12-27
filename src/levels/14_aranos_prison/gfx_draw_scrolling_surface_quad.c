#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "pvars/ambient_sound_surface.h"
#include "structs/vector.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/hero.h"

extern void mat_build_basis_from_vecs(void *,void *,void *);
/* Retail translates the matrix along its first axis by the incoming f12 value. */
extern void moby_add_scaled_vec_to_offset(char *,float);
extern void gfx_build_transformed_rows(void *,void *,float,float,float);
/* Draws a small textured quad at the object, picking a random texture scroll each frame. */
void gfx_draw_scrolling_surface_quad(void *argument)
{
    Moby *object=argument;
    WorldQuad packet;
    float matrix[16];
    Vec4 transformed,source;
    AmbientSoundSurfaceVars *vars=object->pvars;
    int texture;
    source.q=0;
    source.f[0]=vars->offset[0];source.f[1]=vars->offset[1];source.f[2]=vars->offset[2];source.f[3]=1.0f;
    transformed.q=source.q;
    matrix_mul_vec3(&transformed,&transformed,object->rot_rows);
    mat_build_basis_from_vecs(matrix,object->position,&transformed);
    moby_add_scaled_vec_to_offset((char *)matrix,vars->forward);
    gfx_build_transformed_rows(&packet,matrix,vars->width,vars->height,0.0f);
    switch(object->state) {
    case 0:
    case 1:
    case 2:
        texture=math_random_int_range(0,1);
        part_init_effect_record_l03((unsigned char *)&packet,*(vars->noise_textures + texture),2,(int)0x80808080);
        packet.uv[0][0]=math_random_float_range(0.0f,1.0f-vars->texture_part);
        packet.uv[0][1]=math_random_float_range(0.0f,1.0f-vars->texture_part);
        packet.uv[1][0]=packet.uv[0][0];
        packet.uv[1][1]=packet.uv[0][1]+vars->texture_part;
        packet.uv[2][0]=packet.uv[0][0]+vars->texture_part;
        packet.uv[2][1]=packet.uv[0][1];
        packet.uv[3][0]=packet.uv[0][0]+vars->texture_part;
        packet.uv[3][1]=packet.uv[0][1]+vars->texture_part;
        break;
    case 3:
        texture=(vars->delay/ vars->texture_frames)%3;
        part_init_effect_record_l03((unsigned char *)&packet,*(vars->textures + texture),2,(int)0x80808080);
        break;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    draw_world_quad(&packet,0,0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
