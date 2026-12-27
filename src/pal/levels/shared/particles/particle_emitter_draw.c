/* particle_emitter_draw_l04_pal, the PAL copy of DrawEmitterParticles: the same C, where wrap g_particle_life_rates[i] (({e}) * 8.0f); lit 8.0f becomes 9.6f. */
#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ParticleL04EmitterDrawVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x30];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 alpha;
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ u8 rgb;
} ParticleL04EmitterDrawVars;

/* DrawEmitterParticles, the render callback that particle_emitter_update_l04
 * (particle_emitter_update.c) registers. It builds a basis facing the camera and its
 * mirror, then draws each particle of the emitter's range: two faces of the
 * g_particle_quad_indices box for particles flagged in g_particle_sprite_flags, a fading sprite
 * otherwise. Last it draws the emitter's own six-face box. Its $gp tables need -G8,
 * so it has a unit of its own instead of its place in hero_start_turn_sway_anim.c. */

extern Cuboid *g_cuboids_l04;
extern CameraSystem g_camera_l04;
extern Vec4 g_particle_positions[];
extern float g_particle_speeds[],g_particle_sizes[];
extern u8 g_particle_mirror_flags[],g_particle_sprite_flags[];
extern float g_particle_uv_offsets[],g_particle_life_rates[];
extern s16 g_particle_fade_in_timers[],g_particle_fade_out_timers[],g_particle_delay_timers[];
extern float g_particle_opacity_scale_2_l04,g_particle_fade_scale;
extern u16 g_particle_delay_reload __attribute__((sda));
extern int g_particle_base_opacity __attribute__((sda));
extern float g_particle_opacity_scale_l04 __attribute__((sda));
extern Vec4 g_particle_quad_vertices[] SDATA(D_L04_001AF340);
extern u8 g_particle_color_weights[] SDATA(D_L04_001AF380);
extern float g_particle_uv_u_table_l04[] SDATA(D_L04_001AF388);
extern float g_particle_uv_v_table_l04[] MACRO_ADDR;
extern u8 g_particle_color_mask_table[] SDATA(D_L04_001AF3A8);
extern Vec4A g_particle_vertex_offsets_a[],g_particle_vertex_offsets_b[];
extern int g_particle_quad_indices[][4];
extern float g_particle_uv_v_table_2_l04[],g_particle_uv_u_table_2_l04[],g_particle_uv_scroll_table[];
extern float g_emitter_uv_scroll;

static inline void TransformVertex(Vec4A *vertex, Vec4 *matrix)
{
    transform_vector(vertex, vertex, matrix);
}
/* Draws the emitter particles: a camera-facing basis and its mirror, a quad or box face per particle, then the emitter's own box (PAL: 50 Hz scroll rate). */
void particle_emitter_draw_l04_pal(Moby *moby) {
    Vec4 position,up,basis[4],other[4];
    struct {
        Vec4A vertices[4];
        u32 colors[4]; struct { float u,v; } uv[4]; u64 giftag[4];
    } packet;
    ParticleL04EmitterDrawVars *vars=moby->pvars;
    Cuboid *matrix=&g_cuboids_l04[vars->unk_04];
    u32 alpha=(u32)vars->alpha<<24;
    u32 rgb=(vars->rgb<<16)|(vars->unk_5E<<8)|vars->unk_5D;
    int end=vars->unk_00+vars->unk_02+vars->unk_40;
    int i,j,k,index,opacity;
    Vec4A *vertex;
    float speed,size,age;
    qcopy(&position,moby->position);
    up.q=0;
    position.f[3]=1.0f; up.f[2]=1.0f;
    FastVecSub(basis,g_camera_l04.pos,&position);
    vec_scale_to_length(basis,basis,1.0f);
    FastVecCross(&basis[1],basis,&up);
    vec_scale_to_length(&basis[1],&basis[1],1.0f);
    FastVecCross(&basis[2],&basis[1],basis);
    qcopy(&basis[3],&position);
    /* The mirrored basis, for particles flagged in g_particle_mirror_flags. */
    do {
        FastVecScale(other,basis,-1.0f);
        FastVecCross(&other[1],other,&up);
        vec_scale_to_length(&other[1],&other[1],1.0f);
        FastVecCross(&other[2],&other[1],other);
        qcopy(&other[3],&basis[3]);
    } while (0);
    packet.giftag[1]=GetEffectTextureDescriptor(vars->unk_54+0x3F);
    packet.giftag[2]=GS_TEX1_SMOOTH; packet.giftag[3]=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.giftag[0]=0;
    VU1_addGSregister(GS_REG_FBA, 0); VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    for(i=vars->unk_00;i<end;i++) {
        Vec4 *transform,*chosen;
        age=g_particle_uv_offsets[i]-(g_particle_life_rates[i] * 1.2f);
        chosen=g_particle_mirror_flags[i] ? other : basis;
        transform=chosen;
        g_particle_uv_offsets[i]=age;
        if(age<=-8.0f) g_particle_uv_offsets[i]=age+8.0f;
        transform_vector(&transform[3],&g_particle_positions[i],matrix);
        speed=g_particle_speeds[i]; size=g_particle_sizes[i];
        if(g_particle_sprite_flags[i]) {
            packet.giftag[3]=GS_BLEND_MIX | GS_BLEND_FIXED(128);
            for(j=2;j<4;j++) {
                for(k=0;k<4;k++) {
                    vertex=&packet.vertices[k];
                    index=g_particle_quad_indices[j][k];
                    vertex->x=g_particle_vertex_offsets_b[index].x;
                    vertex->y=g_particle_vertex_offsets_b[index].y*speed;
                    vertex->z=g_particle_vertex_offsets_b[index].z*size;
                    vertex->w=1.0f;
                    TransformVertex(vertex,transform);
                    packet.uv[k].u=(g_particle_uv_scroll_table+1)[index*2]+g_particle_uv_offsets[i]; /* u: the second float of each pair */
                    packet.uv[k].v=g_particle_uv_scroll_table[index*2];
                    packet.colors[k]=alpha*g_particle_color_mask_table[index]|rgb;
                }
                draw_world_quad(&packet,0,0);
            }
        } else {
            if(g_particle_fade_in_timers[i]) {
                FastDecTimer(&g_particle_fade_in_timers[i]);
                opacity=FloatToInt((1.0f-IntToFloat(g_particle_fade_in_timers[i])*g_particle_opacity_scale_2_l04)*g_particle_opacity_scale_l04);
            } else if(g_particle_fade_out_timers[i]) {
                if(FastDecTimer(&g_particle_fade_out_timers[i])) {
                    part_init_from_ranges(moby,i); opacity=0;
                    g_particle_mirror_flags[i]=math_random_int_below(2);
                } else opacity=FloatToInt(IntToFloat(g_particle_fade_out_timers[i])*g_particle_fade_scale*g_particle_opacity_scale_l04);
            } else {
                if(FastDecTimer(&g_particle_delay_timers[i])) g_particle_fade_out_timers[i]=g_particle_delay_reload;
                opacity=g_particle_base_opacity;
            }
            packet.giftag[3]=GS_BLEND_ADD | GS_BLEND_FIXED(128);
            opacity=(u32)opacity<<24;
            for(k=0;k<4;k++) {
                vertex=&packet.vertices[k];
                vertex->x=g_particle_quad_vertices[k].f[0];
                vertex->y=g_particle_quad_vertices[k].f[1]*speed;
                vertex->z=g_particle_quad_vertices[k].f[2]*size;
                vertex->w=1.0f;
                packet.uv[k].u=g_particle_uv_u_table_l04[k*2]-g_particle_uv_offsets[i];
                packet.uv[k].v=g_particle_uv_v_table_l04[k*2];
                packet.colors[k]=(u32)opacity*g_particle_color_weights[k]|vars->unk_38;
                TransformVertex(vertex,transform);
            }
            draw_world_quad(&packet,0,0);
        }
    }
    packet.giftag[1]=GetEffectTextureDescriptor(vars->unk_58+0x3F);
    packet.giftag[3]=GS_BLEND_MIX | GS_BLEND_FIXED(128);
    qcopy(&basis[3],matrix->position);
    basis[3].f[2]-=vars->unk_50;
    if(!vars->unk_42) {
        for(j=0;j<6;j++) {
            for(k=0;k<4;k++) {
                vertex=&packet.vertices[k];
                index=g_particle_quad_indices[j][k];
                vertex->x=g_particle_vertex_offsets_a[index].x;
                vertex->y=g_particle_vertex_offsets_a[index].y*vars->unk_48;
                vertex->z=g_particle_vertex_offsets_a[index].z*vars->unk_4C;
                vertex->w=1.0f;
                TransformVertex(vertex,basis);
                packet.uv[k].u=g_particle_uv_u_table_2_l04[index*2]+g_emitter_uv_scroll;
                packet.uv[k].v=g_particle_uv_v_table_2_l04[index*2];
                packet.colors[k]=g_particle_color_mask_table[index]*0xFF000000|rgb;
            }
            draw_world_quad(&packet,0,0);
        }
    }
}
