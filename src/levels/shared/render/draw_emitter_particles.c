#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawEmitterParticlesVars {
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
} DrawEmitterParticlesVars;

/* DrawEmitterParticles, the render callback that func_L04_003C3BA0
 * (L04-particle-emitter-g8.c) registers. It builds a basis facing the camera and its
 * mirror, then draws each particle of the emitter's range: two faces of the
 * D_L04_002AB860 box for particles flagged in D_L04_0023D158, a fading sprite
 * otherwise. Last it draws the emitter's own six-face box. Its $gp tables need -G8,
 * so it has a unit of its own instead of its place in L04_002CC748.c. */
typedef unsigned int EQ __attribute__((mode(TI)));
typedef union { EQ q; float f[4]; } EVec;
typedef struct { float x,y,z,w; } RPoint __attribute__((aligned(16)));
extern char *g_linked_record_table;
extern char g_camera_l04_position[];
extern EVec g_particle_positions[];
extern float g_particle_speeds[],g_particle_sizes[];
extern u8 g_particle_mirror_flags[],g_particle_sprite_flags[];
extern float g_particle_uv_offsets[],g_particle_life_rates[];
extern s16 g_particle_fade_in_timers[],g_particle_fade_out_timers[],g_particle_delay_timers[];
extern float g_particle_l04_opacity_scale_2,g_particle_fade_scale;
extern u16 g_particle_delay_reload __attribute__((sda));
extern int g_particle_base_opacity __attribute__((sda));
extern float g_particle_l04_opacity_scale __attribute__((sda));
extern EVec g_particle_quad_vertices[] SDATA(D_L04_001AF340);
extern u8 g_particle_color_weights[] SDATA(D_L04_001AF380);
extern float g_particle_l04_uv_u_table[] SDATA(D_L04_001AF388);
extern float g_particle_l04_uv_v_table[] MACRO_ADDR;
extern u8 g_particle_color_mask_table[] SDATA(D_L04_001AF3A8);
extern RPoint g_particle_vertex_offsets_a[],g_particle_vertex_offsets_b[];
extern int g_particle_quad_indices[][4];
extern float g_particle_l04_uv_v_table_2[],g_particle_l04_uv_u_table_2[],g_particle_uv_scroll_table[];
extern float ref_L04_003C4050_00;
extern u64 GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *,int,int);
extern u32 FastDecTimer(s16 *);
extern void FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void transform_vector(void *,void *,void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void VU1_addGSregister(int,u64);
extern void part_init_from_ranges(void *,int);

/* Transforms a vertex in place by the given matrix. */
static inline void TransformVertex(RPoint *vertex, EVec *matrix)
{
    transform_vector(vertex, vertex, matrix);
}
/* Render callback for a particle emitter: draws each particle in the emitter's range facing the
   camera, as a two-faced sprite or a fading quad, then the emitter's own six-face box. */
void DrawEmitterParticles(Moby *moby) {
    EVec position,up,basis[4],mirrored_basis[4];
    struct {
        RPoint vertices[4];
        u32 colors[4]; struct { float u,v; } uv[4]; u64 giftag[4];
    } packet;
    DrawEmitterParticlesVars *pvars=moby->pvars;
    char *emitter_matrix=g_linked_record_table+pvars->unk_04*128;
    u32 alpha=(u32)pvars->alpha<<24;
    u32 rgb=(pvars->rgb<<16)|(pvars->unk_5E<<8)|pvars->unk_5D;
    int end=pvars->unk_00+pvars->unk_02+pvars->unk_40;
    int i,j,k,corner,opacity;
    RPoint *vertex;
    float scale_y,scale_z,uv_scroll;
    qcopy(&position,moby->position);
    up.q=0;
    position.f[3]=1.0f; up.f[2]=1.0f;
    FastVecSub(&basis[0],g_camera_l04_position,&position);
    vec_scale_to_length(&basis[0],&basis[0],1.0f);
    FastVecCross(&basis[1],&basis[0],&up);
    vec_scale_to_length(&basis[1],&basis[1],1.0f);
    FastVecCross(&basis[2],&basis[1],&basis[0]);
    qcopy(&basis[3],&position);
    /* The mirrored basis, for particles flagged in D_L04_0023D090. */
    do {
        FastVecScale(&mirrored_basis[0],&basis[0],-1.0f);
        FastVecCross(&mirrored_basis[1],&mirrored_basis[0],&up);
        vec_scale_to_length(&mirrored_basis[1],&mirrored_basis[1],1.0f);
        FastVecCross(&mirrored_basis[2],&mirrored_basis[1],&mirrored_basis[0]);
        qcopy(&mirrored_basis[3],&basis[3]);
    } while (0);
    packet.giftag[1]=GetEffectTextureDescriptor(pvars->unk_54+0x3F);
    packet.giftag[2]=0xFF9000000260ULL; packet.giftag[3]=0x8000000048ULL;
    packet.giftag[0]=0;
    VU1_addGSregister(0x4A,0); VU1_addGSregister(0x47,0x51001);
    for(i=pvars->unk_00;i<end;i++) {
        EVec *transform,*chosen;
        uv_scroll=g_particle_uv_offsets[i]-g_particle_life_rates[i];
        chosen=g_particle_mirror_flags[i] ? mirrored_basis : basis;
        transform=chosen;
        g_particle_uv_offsets[i]=uv_scroll;
        if(uv_scroll<=-8.0f) g_particle_uv_offsets[i]=uv_scroll+8.0f;
        transform_vector(&transform[3],&g_particle_positions[i],emitter_matrix);
        scale_y=g_particle_speeds[i]; scale_z=g_particle_sizes[i];
        if(g_particle_sprite_flags[i]) {
            packet.giftag[3]=0x8000000044ULL;
            for(j=2;j<4;j++) {
                for(k=0;k<4;k++) {
                    vertex=&packet.vertices[k];
                    corner=g_particle_quad_indices[j][k];
                    vertex->x=g_particle_vertex_offsets_b[corner].x;
                    vertex->y=g_particle_vertex_offsets_b[corner].y*scale_y;
                    vertex->z=g_particle_vertex_offsets_b[corner].z*scale_z;
                    vertex->w=1.0f;
                    TransformVertex(vertex,transform);
                    packet.uv[k].u=(g_particle_uv_scroll_table+1)[corner*2]+g_particle_uv_offsets[i]; /* u: the second float of each pair */
                    packet.uv[k].v=g_particle_uv_scroll_table[corner*2];
                    packet.colors[k]=alpha*g_particle_color_mask_table[corner]|rgb;
                }
                draw_world_quad(&packet,0,0);
            }
        } else {
            if(g_particle_fade_in_timers[i]) {
                FastDecTimer(&g_particle_fade_in_timers[i]);
                opacity=FloatToInt((1.0f-IntToFloat(g_particle_fade_in_timers[i])*g_particle_l04_opacity_scale_2)*g_particle_l04_opacity_scale);
            } else if(g_particle_fade_out_timers[i]) {
                if(FastDecTimer(&g_particle_fade_out_timers[i])) {
                    part_init_from_ranges(moby,i); opacity=0;
                    g_particle_mirror_flags[i]=math_random_int_below(2);
                } else opacity=FloatToInt(IntToFloat(g_particle_fade_out_timers[i])*g_particle_fade_scale*g_particle_l04_opacity_scale);
            } else {
                if(FastDecTimer(&g_particle_delay_timers[i])) g_particle_fade_out_timers[i]=g_particle_delay_reload;
                opacity=g_particle_base_opacity;
            }
            packet.giftag[3]=0x8000000048ULL;
            opacity=(u32)opacity<<24;
            for(k=0;k<4;k++) {
                vertex=&packet.vertices[k];
                vertex->x=g_particle_quad_vertices[k].f[0];
                vertex->y=g_particle_quad_vertices[k].f[1]*scale_y;
                vertex->z=g_particle_quad_vertices[k].f[2]*scale_z;
                vertex->w=1.0f;
                packet.uv[k].u=g_particle_l04_uv_u_table[k*2]-g_particle_uv_offsets[i];
                packet.uv[k].v=g_particle_l04_uv_v_table[k*2];
                packet.colors[k]=(u32)opacity*g_particle_color_weights[k]|pvars->unk_38;
                TransformVertex(vertex,transform);
            }
            draw_world_quad(&packet,0,0);
        }
    }
    packet.giftag[1]=GetEffectTextureDescriptor(pvars->unk_58+0x3F);
    packet.giftag[3]=0x8000000044ULL;
    qcopy(&basis[3],emitter_matrix+0x30);
    basis[3].f[2]-=pvars->unk_50;
    if(!pvars->unk_42) {
        for(j=0;j<6;j++) {
            for(k=0;k<4;k++) {
                vertex=&packet.vertices[k];
                corner=g_particle_quad_indices[j][k];
                vertex->x=g_particle_vertex_offsets_a[corner].x;
                vertex->y=g_particle_vertex_offsets_a[corner].y*pvars->unk_48;
                vertex->z=g_particle_vertex_offsets_a[corner].z*pvars->unk_4C;
                vertex->w=1.0f;
                TransformVertex(vertex,basis);
                packet.uv[k].u=g_particle_l04_uv_u_table_2[corner*2]+ref_L04_003C4050_00;
                packet.uv[k].v=g_particle_l04_uv_v_table_2[corner*2];
                packet.colors[k]=g_particle_color_mask_table[corner]*0xFF000000|rgb;
            }
            draw_world_quad(&packet,0,0);
        }
    }
}
