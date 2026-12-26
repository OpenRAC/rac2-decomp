#include "structs/gs_packet.h"
#include "include_asm.h"
#include "names.h"


typedef int s32;

typedef unsigned char u8;

typedef unsigned int u32;

typedef unsigned long u64;

extern void VU1_addGSregister(u32,u64);

extern void VU1_addGSregister(unsigned int reg, unsigned long value);

typedef float f32;

typedef int TI128 __attribute__((mode(TI)));

extern short g_screen_copy_page;
extern void gfx_build_screen_sprite_packet(int width, int height, int address, int mode);
extern void gfx_configure_projection(int width, int height, float scale, float a, float b, float c, float d);

typedef struct { u8 pad[0x10]; float *result; u32 threshold; u8 gap[4]; int flags; short x, y, w, h; u8 tail[8]; } CopyRegion;

extern CopyRegion g_screen_copy_regions[];

extern s32 g_is_pal_video;

extern s32 g_widescreen_flag __attribute__((sda));

extern s32 sceGsResetPath(void);

extern void sceGsResetGraph(s32,s32,s32,s32);

typedef struct { u8 before[0x158]; short a,b,c; u8 gap[10]; short d,e; } DisplayState;

extern DisplayState g_screen_adjust_offsets;

extern void sceGsSetDefDispEnv(u8 *,short,short,short,short,short);

/* Family c1edda5cc3fa91ec — 148 bytes, levels/2_maktar_nebula and levels/11_joba.

   Write the four-word ring header and advance the resident pointer; when the
   pointer is null, hand the sibling buffer 48 bytes further on to the stop
   helper instead. Every reference reads the global again, and the last store
   addresses it through $gp (a delay-slot form the pinned -G0 profile cannot
   express). */
extern int *D_L02_001B3D08_1 __attribute__((sda));

extern int g_fs_aa_buffer_table __attribute__((sda));

extern void g_gfx_draw_list_init(void *);

extern volatile int * volatile D_L02_001B3D08_2 __attribute__((sda));

extern volatile int * volatile D_L02_001B3D08_4 __attribute__((sda));

extern char g_dma_packet_source[];

extern char g_dma_packet_copy[];

/* Adds up the widths of the letters in a piece of text, using a letter-width table. */
s32 measure_text_width(u8 *text,s32 length,u8 *glyphs) {
 s32 width=0,i=0;
 u8 *p;
 if(length!=0 && text[0]!=0) {
  p=text;
  do {
   s32 advance=*(signed char *)(glyphs+p[0]*4+3);
   i++; p++;
   if(advance!=0) width+=advance;
   if(i==length) break;
  } while(p[0]!=0);
 }
 return width;
}

extern u8 g_font_glyphs_small[];

/* Measures how wide text will be in the small font. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_small(unsigned char *text, int count) {
    return measure_text_width(text, count, g_font_glyphs_small);
}

extern u8 g_font_glyphs_medium[];

/* Measures how wide text will be in the medium font. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_medium(unsigned char *text, int count) {
    return measure_text_width(text, count, g_font_glyphs_medium);
}

extern u8 g_font_glyphs_large[];

/* Measures how wide text will be in the large font. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_large(unsigned char *text, int count) {
    return measure_text_width(text, count, g_font_glyphs_large);
}


/* Measures how wide text will be in the small font at a given size. */
/* rac1-decomp src/game/render/draw.c: measure_text_width_regular() */
int text_measure_width_small_scaled(unsigned char *text, int count) {
    return text_measure_width_scaled(text, count, g_font_glyphs_small);
}

extern u64 GetEffectTextureDescriptor(int);
extern void text_draw_line(int, int, u64, u8 *, int, u64, u8 *);

/* Draws text in the small font at the given screen position. */
void text_draw_small(int x, int y, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor(1);
    text_draw_line(x, y, style, text, length, font, g_font_glyphs_small);
}

/* Draws text in the medium font at the given screen position. */
void text_draw_medium(int x, int y, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor(2);
    text_draw_line(x, y, style, text, length, font, g_font_glyphs_medium);
}


/* FontPrintScaled -- see src/game/text/text_draw_line.c (built with -G8). */


extern void FontPrintWindow(unsigned short *, u64, u8 *, int, u64, u8 *);

/* Draws word-wrapped text inside a text box using the small font. */
void text_draw_window_small(unsigned short *layout, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor(1);
    FontPrintWindow(layout, style, text, length, font, g_font_glyphs_small);
}

/* Draws word-wrapped text inside a text box using the medium font. */
void text_draw_window_medium(unsigned short *layout, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor(2);
    FontPrintWindow(layout, style, text, length, font, g_font_glyphs_medium);
}


/* Draws word-wrapped text inside a text box using the large font. */
void text_draw_window_large(unsigned short *layout, u64 style, u8 *text, int length)
{
    u64 font = GetEffectTextureDescriptor(3);
    FontPrintWindow(layout, style, text, length, font, g_font_glyphs_large);
}

/* Fills in a text box: its edges, the anchor point, line height and layout flags. */
void FontSetWindow(unsigned short *window,s32 yMin,s32 yMax,s32 xMin,s32 xMax,s32 xAnchor,s32 yStart,s32 lineHeight,s32 flags) {
 window[0]=yMin;window[1]=yMax;window[2]=xMin;window[3]=xMax;
 window[4]=xAnchor;window[5]=yStart;window[8]=lineHeight;window[9]=flags;
 window[6]=0;window[7]=0;window[10]=0;window[11]=0;
}


/* font_queue_vu_state -- see src/game/text/font_queue_vu_state.c (built with -G8). */

/* Sets up the screen-copy draw state for a texture of the given size and brightness scale. */
void gfx_setup_screen_copy_draw_state(int width, int height, int use_saved, float scale) {
    int address;

    if (use_saved) {
        address = g_screen_copy_page << 13;
    } else {
        int shift = width + height;
        if (shift > 16) shift = 16;
        address = 0x3FF000 - (4 << shift);
        address = (address >> 13) << 13;
    }
    gfx_build_screen_sprite_packet(width, height, address, 0);
    gfx_configure_projection(1 << width, 1 << height, scale, 0.0f, 524288.0f, 255.0f, 0.0f);
    if (use_saved) {
        VU1_addGSregister(GS_REG_TEST, 0UL);
    } else {
        VU1_addGSregister(GS_REG_TEST, GS_DEPTH_ALWAYS);
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
}

extern void gfx_append_draw_list_header(void);
extern void gfx_init_view_context(void);
extern void UpdateViewContext(void);

/* Sends the three screen-effect setup steps one after the other. */
void gfx_run_screen_effect_setup(void) {
    gfx_append_draw_list_header();
    gfx_init_view_context();
    UpdateViewContext();
}

/* text_clear_font_queue_buffer -- see src/game/text/text_clear_font_queue_buffer.c (built with -G8). */

/* The share of a region's pixels whose low 24 bits do not exceed the region's threshold. */
void ComputeRegionThresholdRatio(u32 *pixels, int index) {
    CopyRegion *region = &g_screen_copy_regions[index];
    s32 total = region->w * region->h;
    s32 count = 0;
    s32 i;

    for (i = 0; i < total; i++) {
        if ((pixels[i] & 0xFFFFFF) > region->threshold) count++;
    }
    *(&g_screen_copy_regions[index])->result = (float)(total - count) / (float)total;
}

/* gfx_process_screen_copy_regions -- see src/game/render/gfx_process_screen_copy_regions.c (built with -G8). */

ASM_FUNC("asm/game", gfx_draw_quad_helper);

/* Original assembly: RAC1 game/render/drawquad.c, func_001F7DD8. */
ASM_FUNC("asm/game", lerp_clip_vertex);

/* Original assembly: lqc2/sqc2/vdiv and VU0 vector ops; the compiler cannot emit them. */
ASM_FUNC("asm/game", closest_point_on_segment);

ASM_FUNC("asm/game", draw_world_quad);

ASM_FUNC("asm/game", writeSetupBlock);

ASM_FUNC("asm/game", writeGSHeader);

ASM_FUNC("asm/game", ScisAndRender);

/* Original assembly: RAC1 overlays/shared/glint_effects.c, func_L00_001FDE48. */
ASM_FUNC("asm/game", part_draw_glint_effect);


/* The draw packet's texture state and its flags.

   g_quad_entry_table is a table of 20-byte entries. The first four words of an entry
   hold two bits of flags apiece, packed into the low half of the packet's
   64-bit flag word; the packet's own type goes in the top half. */
typedef struct { int f0, f1, f2, f3, f4; } QuadEntry;

extern QuadEntry g_quad_entry_table[];

typedef struct {
    u8 pad[0x70];
    long f70;   /* cleared here */
    long f78;   /* the font */
    long f80;   /* the texture state, 0xFF9000000260 */
    long f88;   /* the flags */
} QuadPacket;

/* Sets up the texture and flags of a quad before it is drawn. */
void gfx_init_quad_packet_state(QuadPacket *q, int fontId, int entryIndex, int typeBits) {
    QuadEntry *e;
    long flags;
    q->f78 = GetEffectTextureDescriptor(fontId);
    q->f80 = ((long)0xFF90 << 32) | 0x260;
    q->f70 = 0;
    e = &g_quad_entry_table[entryIndex];
    flags = (long)e->f0;
    flags |= (long)e->f1 << 2;
    flags |= (long)e->f2 << 4;
    flags |= (long)e->f3 << 6;
    flags |= (long)typeBits << 32;
    q->f88 = flags;
}


/* calls the measured callee with constants 0x47 and 0x513f1 */
/* Writes one fixed value to a graphics register. */
void gfx_set_gs_register_constant(void) {
 VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(63) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
}

/* Does nothing. */
void stub_no_op(void)
{
}

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); same body as RAC1 fastfunc func_001F9840, and its neighbours are RAC1 fastfunc original assembly. */
ASM_FUNC("asm/game", math_mul_float_global_a);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/game", math_fast_float_a);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fastfunc original assembly. */
ASM_FUNC("asm/game", multiply_global_factor);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/game", math_fast_float_b);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fastfunc original assembly. */
ASM_FUNC("asm/game", math_mul_float_global_b);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9850. */
ASM_FUNC("asm/game", math_fast_float_c);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fastfunc original assembly. */
ASM_FUNC("asm/game", scale_by_frame_time);

/* Original assembly: `lwc1; nop; jr $ra; mul.s` keeps a load-delay nop before the return that this cc1 never emits (MATCHING-BLOCKERS 4); its neighbours are RAC1 fastfunc original assembly. */
ASM_FUNC("asm/game", math_mul_float_global_c);

ASM_FUNC("asm/game", fast_dec_word_timer);

ASM_FUNC("asm/game", FastDecTimer);

/* Original assembly: RAC1 overlays/shared/fast_vector_math.c, func_L00_001FEF78. */
ASM_FUNC("asm/game", fast_dec_byte_timer);

/* Original assembly: $at as a working register and trapping addi/sub; the compiler cannot emit these. */
ASM_FUNC("asm/game", fast_dec_float_timer);

ASM_FUNC("asm/game", log2dim);

/* Original assembly: an unconditional `teq $zero,$zero,0`; this cc1 has no trap pattern that emits `teq` (only div_trap's bne/break) and rejects __builtin_trap. Same bytes as RAC1 fastfunc func_001F9978 (asm/handwritten). */
ASM_FUNC("asm/game", raise_kernel_trap);

ASM_FUNC("asm/game", spin_wait);

ASM_FUNC("asm/game", FastMemSet);

ASM_FUNC("asm/game", FastMemZero16);

/* Original assembly: trapping add/addi in the copy loops; the compiler cannot emit them. */
ASM_FUNC("asm/game", mem_copy_aligned);

ASM_FUNC("asm/game", FastMemCopy);

ASM_FUNC("asm/game", fast_mem_or16);

/* Original assembly: $at as a working base register (lui/ori $at then sw), sync, and ori after jr; the compiler cannot emit these. */
ASM_FUNC("asm/game", gfx_write_register_with_sync);

ASM_FUNC("asm/game", is_vector_outside_clip);


ASM_FUNC("asm/game", square_root);

ASM_FUNC("asm/game", subtract_integer_with_clamp);

/* 8-BYTE LOT -- bare getters and setters, identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* Returns the absolute value of a number. */
f32 math_fabs(f32 value) { return __builtin_fabsf(value); }

/* math_fmin (the float minimum) is matched in its own unit, src/game/math/math_fmin.c: it needs
   the -O1 -ffast-math profile. */

ASM_FUNC("asm/game", math_float_max);

/* Original assembly: identical to RAC1 game/math/fastfunc.c func_001F9BB0, which rac1-decomp keeps as handwritten; 16 bytes, so below the identity rule's length. */
ASM_FUNC("asm/game", clamp_float);

ASM_FUNC("asm/game", math_fast_float_f);

/* Clear one aligned 128-bit object through architectural zero. */
void vec_clear_128(TI128 *vec) { *vec = 0; }

/* Original assembly: sqc2 (COP2 store) in the return delay slot, which the compiler cannot emit. */
ASM_FUNC("asm/game", vec_store_helper);

ASM_FUNC("asm/game", set_vector_unit_z);

ASM_FUNC("asm/game", vec_copy_helper_b);

ASM_FUNC("asm/game", FastVecAdd);

ASM_FUNC("asm/game", add_vectors);

ASM_FUNC("asm/game", FastVecSub);

ASM_FUNC("asm/game", lerp_vector);

ASM_FUNC("asm/game", FastVecScale);

ASM_FUNC("asm/game", scale_vector_xyz_in_place);

ASM_FUNC("asm/game", scale_vector);

ASM_FUNC("asm/game", multiply_vector_components);

ASM_FUNC("asm/game", divide_vector_xyz);

ASM_FUNC("asm/game", FastVecDot);

ASM_FUNC("asm/game", FastVecCross);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9CB8. */
ASM_FUNC("asm/game", FastVecLength);

ASM_FUNC("asm/game", vec_length_xy);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9D10. */
ASM_FUNC("asm/game", fast_vec_dist);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9D48. */
ASM_FUNC("asm/game", vec_distance_xy);

ASM_FUNC("asm/game", vec_dist_squared);

ASM_FUNC("asm/game", spheres_intersect);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9DC0. */
ASM_FUNC("asm/game", vec_scale_to_length);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9E10. */
ASM_FUNC("asm/game", vec_set_length_xy);

/* Original assembly: lqc2/sqc2/vdiv/vwaitq VU0 ops, $at as a working register and trapping addi. */
ASM_FUNC("asm/game", clamp_vector_length);

/* Original assembly: lqc2/sqc2/vrsqrt VU0 ops and $at as a working register; the compiler cannot emit them. */
ASM_FUNC("asm/game", reflect_vector);

ASM_FUNC("asm/game", matrix_mul_vec3);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9EE8. */
ASM_FUNC("asm/game", transform_vector);

ASM_FUNC("asm/game", FastVectorFromPackedChars);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9F30. */
ASM_FUNC("asm/game", FastVectorToPackedChars);

ASM_FUNC("asm/game", vec_fast_helper_e);

ASM_FUNC("asm/game", FastCountChars);

ASM_FUNC("asm/game", FastCos);

ASM_FUNC("asm/game", FastSin);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001F9FC0. */
ASM_FUNC("asm/game", FastArcSin);

/* Original assembly: lqc2/qmtc2/qmfc2 VU0 ops and trapping add; the compiler cannot emit them. */
ASM_FUNC("asm/game", fast_arc_tan);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA168. */
ASM_FUNC("asm/game", set_identity_rotation_rows);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA190. */
ASM_FUNC("asm/game", set_identity_matrix);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA1C0. */
ASM_FUNC("asm/game", set_scale_matrix);

ASM_FUNC("asm/game", euler_rotation_basis);

ASM_FUNC("asm/game", euler_to_matrix);

ASM_FUNC("asm/game", euler_to_matrix_ee);

ASM_FUNC("asm/game", copy_matrix_rotation);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA480. */
ASM_FUNC("asm/game", copy_matrix3x4);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA4A0. */
ASM_FUNC("asm/game", matrix_from_basis_rows);

/* Original assembly: lqc2/sqc2 and VU0 vector ops; the compiler cannot emit them. */
ASM_FUNC("asm/game", invert_rotation_matrix);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA4F0. */
ASM_FUNC("asm/game", multiply_matrix3x3);

ASM_FUNC("asm/game", multiply_matrix);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA588. */
ASM_FUNC("asm/game", multiply_quaternions);

/* Original assembly: lqc2/sqc2/vrsqrt VU0 ops and $at as a working register; the compiler cannot emit them. */
ASM_FUNC("asm/game", quaternion_nlerp);

/* Original assembly: RAC1 overlays/shared/fast_vector_math.c, func_L00_001FFED8. */
ASM_FUNC("asm/game", build_axis_rotation_quaternion);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA648. */
ASM_FUNC("asm/game", quaternion_to_rotation_basis);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA6C0. */
ASM_FUNC("asm/game", quaternion_to_matrix);

/* Original assembly: lqc2/sqc2 and VU0 vector ops; the compiler cannot emit them. */
ASM_FUNC("asm/game", mat_fast_helper_d);

/* Original assembly: qmtc2/vitof/sqc2 VU0 ops with $at as a working register; the compiler cannot emit them. */
ASM_FUNC("asm/game", vec_fast_to_int_helper);

/* Original assembly: lqc2/sqc2/qmtc2 and VU0 vector ops; the compiler cannot emit them. */
ASM_FUNC("asm/game", mat_fast_helper_e);

/* Byte-identical 72-byte copy of RAC1 func_001FA748, which RAC1 marks ASM_FUNC. */
ASM_FUNC("asm/game", FastAddRotations);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA790. */
ASM_FUNC("asm/game", fast_subtract_rotations);

/* Original assembly: $at as a working register and trapping add; the compiler cannot emit these. */
ASM_FUNC("asm/game", FastNormalizeAngle);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA850. */
ASM_FUNC("asm/game", FastDiffRots);

/* Original assembly: `cvt.s.w` directly after `cvt.w.s` in the FPU; this cc1's only cvt.s.w templates start from mtc1 or l.s, so it cannot emit it. */
ASM_FUNC("asm/game", FloatFraction);

/* Original assembly: RAC1 overlays/shared/fast_vector_math.c, func_L00_002001D8. */
ASM_FUNC("asm/game", SplitFloatFraction);

/* SECOND LOT -- 16 to 32 bytes. */
/* integer-to-float conversion; byte-identical across all 27 levels. */
/* Turns a whole number into a float. */
f32 IntToFloat(s32 value) { return (f32)value; }

/* Original assembly: identical to RAC1 game/math/fastfunc.c func_001FA898, which rac1-decomp keeps as handwritten; 16 bytes, so below the identity rule's length. */
ASM_FUNC("asm/game", FloatToInt);

/* Original assembly: RAC1 overlays/shared/fast_vector_math.c, func_L00_00200210. */
ASM_FUNC("asm/game", fast_fmod);

/* Original assembly: RAC1 game/math/fastfunc.c, func_001FA8A8. */
ASM_FUNC("asm/game", FastTweenColor);

/* Original assembly: lqc2/VU0 vector ops, $at as a working register and trapping addi/sub. */
ASM_FUNC("asm/game", vec_fast_helper_f);

ASM_FUNC("asm/game", fast_bsphere_check);

ASM_FUNC("asm/game", bsphere_check_alpha);

ASM_FUNC("asm/game", compress_map_coverage);

extern long long g_clear_color_value;

/* Sets the background color of the screen from red, green and blue values. */
void SetBackgroundColor(s32 red, s32 green, s32 blue) {
    g_clear_color_value = red | ((long long)green << 8) | ((long long)blue << 16) | 0x80000000ULL;
}

/* Asks the display system for a result using the current display buffer. */
/* rac1-decomp src/core/kernel/kprintf.c: fs_call_sema_signal() */
void gfx_query_display_buffer(void) {
    sceGsPutDispEnv(g_fs_aa_buffer_table);
}


/* shared native body of family c1edda5cc3fa91ec */
/* Adds a small header to the draw list, or restarts the display if there is no list. */
void gfx_append_draw_list_header(void)
{
    if (D_L02_001B3D08_1 != 0) {
        *(int *)D_L02_001B3D08_1 = DMA_REF(9);
        *(int *)((char *)D_L02_001B3D08_1 + 4) = (g_fs_aa_buffer_table + 48) & 0x0FFFFFFF;
        *(int *)((char *)D_L02_001B3D08_1 + 8) = 0;
        *(int *)((char *)D_L02_001B3D08_1 + 0xC) = VIF_DIRECT(9);
        D_L02_001B3D08_1 = (int *)((char *)D_L02_001B3D08_1 + 0x10);
    } else {
        g_gfx_draw_list_init((void *)(g_fs_aa_buffer_table + 48));
    }
}

/* shared native body of family cfd2e0cd2b82a1b7 (default profile) */
/* Adds a header to the draw list that points at one of two buffers. */
void clear_large_picture(int useAlt)
{
    int *list = (int *)D_L02_001B3D08_2;

    if (list == 0)
        return;
    list[0] = DMA_REF(21);
    if (useAlt == 0)
        D_L02_001B3D08_2[1] = (int)g_dma_packet_source;
    else
        D_L02_001B3D08_2[1] = (int)g_dma_packet_copy;
    D_L02_001B3D08_2[2] = 0;
    D_L02_001B3D08_2[3] = VIF_DIRECT(21);
    D_L02_001B3D08_4 = D_L02_001B3D08_2 + 4;
}
