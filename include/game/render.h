#ifndef GAME_RENDER_H
#define GAME_RENDER_H

/* Drawing: packets, textures, lights and colours. */

#include "common.h"

struct ColorFade;

extern void AppendRotatedSpriteQuad(float, float, float, float, float, int, int, unsigned long, int, int, int, int,
    float, float);
extern void AppendScreenRectPacket(int, int y0, int, int y1, unsigned long color, int is_subpixel);
extern void DrawFramebufferRect(int, int y0, int, int y1, int screen_width, int screen_height, unsigned int rgba);
extern void DrawItemGrid(void *grid);
extern void DrawRotatedSprite(float, float, float, float, float, int, int, u64);
extern void DrawTexturedQuad(int, int y, int width, int height, int u, int v, int u_width, int v_height,
    unsigned long rgba, unsigned long tex);
extern void DrawTwoLayerPolylineRibbon(void *points, int texture0, int texture1, int count, unsigned int color0,
    unsigned int color1, float, float scale, float u);
extern u64 GetEffectTextureDescriptor(int);
extern void PutDrawBufferSmall(void);
extern void RenderFrame(void);
extern void SubmitBufferedDmaChain(void);
extern void VU1_addDataRef(void *, int);
extern void VU1_addGSregister(u32 final_word, u64 value);
extern int color_tween(int first, int second, float amount);
extern void draw_world_quad(void *, void *, int);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_add_draw_callback_second(void *, void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_append_draw_list_buffer_tag(int use_alt);
extern void gfx_append_draw_list_header(void);
extern void gfx_append_draw_list_packet_c(void);
extern void gfx_append_vectors_to_packet(int, int, unsigned long, int, unsigned long);
extern void gfx_append_vu1_preset_a(void);
extern void gfx_build_view_matrices(void);
extern void gfx_disable_screen_flag(void);
extern void gfx_draw_aimed_effect_packet(void *, int, float, int, float, int, int);
extern void gfx_draw_billboard_quad(void *position, int texture, u32 color, int kind, float scale, float offset,
    float angle);
extern void gfx_draw_billboard_quad_with_uv(void *, int, int, float, float, float);
extern void gfx_draw_colored_rectangle(int top, int bottom, int left, int right, u64 color);
extern void gfx_draw_rounded_box(int top, int bottom, int left, int right, int alpha, int rgb);
extern void gfx_draw_scaled_object(void *, float, float, int, float, float);
extern void gfx_draw_screen_rectangle(int left, int top, int right, int bottom, int z, void *colors);
extern void gfx_enable_screen_flag(void);
extern void gfx_fade_screen_effect(void);
extern void gfx_free_point_light(int index);
extern void gfx_init_quad_packet_state(void *q, int font_id, int entry_index, int type_bits);
extern void gfx_l00_draw_billboard_quad(void *source, int color, float alpha, float distance);
extern void gfx_l00_init_default_block(void *block);
extern void gfx_link_packet_chain(void);
extern void gfx_pack_render_command_fields(void *, int, int, int, int);
extern void gfx_process_view_entry(int index);
extern void gfx_project_world_point_to_screen(void *screen_out, void *world_pos);
extern void gfx_queue_draw_callback(void *, void *);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void gfx_reset_packet_buffer(void);
extern void gfx_resident_table_reset(void);
extern void gfx_select_packet_buffer_setup(void);
extern void gfx_set_clear_color_packet(int red, int green, int blue, int alpha);
extern void gfx_set_gs_register_constant(void);
extern void gfx_set_scissor_clamped(int, int, int y0, int y1);
extern void gfx_start_color_fade(void *, void *);
extern void gfx_start_dma_channel0_and_wait(void *);
extern int gfx_swap_packed_color_channels(unsigned int color, int mask);
extern void gfx_swap_packet_buffer(void);
extern void gfx_transform_and_draw_entries(void *entries, int entry_count, void *matrix, int passes, void *draw_arg);
extern void gfx_update_color_fade(void *owner, struct ColorFade *fade);
extern void gfx_update_fog(void);
extern void gfx_wait_for_dma_status_bits(int);
extern int gfx_wait_paths_idle(int, int);
extern void gfx_write_clear_color_packets(void);
extern int load_is_class_cached(int value);
extern void load_select_segment_update_world(int index);
extern void render_environment_mapped_object(void *object);
extern void render_water_grids(void *water_grid, int count);
extern int slot_alloc_for_object(void *object, unsigned int flags);
extern void stub_empty_10(void);
extern void stub_empty_14(void *, void *, int, int);
extern unsigned int stub_empty_8(int, int);
extern void func_002FEE50(int index);
extern int tex_run_upload_and_setup(void);

#endif /* GAME_RENDER_H */
