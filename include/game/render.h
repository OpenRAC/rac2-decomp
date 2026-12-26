#ifndef GAME_RENDER_H
#define GAME_RENDER_H

/* Drawing: packets, textures, lights and colours. */

#include "common.h"

struct ColorFade;

extern void AppendRotatedSpriteQuad(float, float, float, float, float, int, int, unsigned long, int, int, int, int,
    float, float);
extern void AppendScreenRectPacket(int, int y0, int, int y1, unsigned long color, int is_subpixel);
extern void CreatePointLight(int index);
extern void DrawCenteredScaledText(int, int y, u64 color, void *text, int length, float scale);
extern void DrawFramebufferRect(int, int y0, int, int y1, int screen_width, int screen_height, unsigned int rgba);
extern void DrawItemGrid(void *grid);
extern void DrawMenuCheckBox(int, int y, int show);
extern void DrawMobysSetup(void);
extern void DrawNativeQuads(void *object, float, float y, int flags, float frame, void *transform);
extern void DrawQuadWithRotatedUVs(void *corners, int texture, int kind, int color, int rotate);
extern void DrawRotatedSprite(float, float, float, float, float, int, int, u64);
extern void DrawTaperedBeam(void *start, void *points, unsigned int color, int index, float u_offset, float u_step);
extern void DrawTexturedQuad(int, int y, int width, int height, int u, int v, int u_width, int v_height,
    unsigned long rgba, unsigned long tex);
extern void DrawTwoLayerPolylineRibbon(void *points, int texture0, int texture1, int count, unsigned int color0,
    unsigned int color1, float, float scale, float u);
extern u64 GetEffectTextureDescriptor(int);
extern void KeyOwnerTableInsert(int key, int owner, int value);
extern void LoadDiscTableTexture(int index);
extern void PutDrawBufferSmall(void);
extern void RenderFrame(void);
extern void SetupFS_AA_buffer(int display_width, int display_height, int storage_width, int storage_height,
    int display_offset_x, int display_offset_y);
extern void SubmitBufferedDmaChain(void);
extern void VU1_addDataRef(void *, int);
extern void VU1_addGSregister(u32 final_word, u64 value);
extern int color_tween(int first, int second, float amount);
extern void draw_world_quad(void *, void *, int);
extern void func_002FEE50(int index);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_add_draw_callback_second(void *, void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_append_draw_list_buffer_tag(int use_alt);
extern void gfx_append_draw_list_header(void);
extern void gfx_append_draw_list_packet_c(void);
extern void gfx_append_vectors_to_packet(int, int, unsigned long, int, unsigned long);
extern void gfx_append_vu1_preset_a(void);
extern void gfx_append_vu1_preset_c(void);
extern void gfx_build_view_matrices(void);
extern void gfx_disable_screen_flag(void);
extern void gfx_draw_aimed_effect_packet(void *, int, float, int, float, int, int);
extern void gfx_draw_billboard_quad(void *position, int texture, u32 color, int kind, float scale, float offset,
    float angle);
extern void gfx_draw_billboard_quad_with_uv(void *, int, int, float, float, float);
extern void gfx_draw_colored_rectangle(int top, int bottom, int left, int right, u64 color);
extern void gfx_draw_rounded_box(int top, int bottom, int left, int right, int alpha, int rgb);
extern void gfx_draw_scaled_object(void *, float, float, int, float, float);
extern void gfx_draw_scaled_object_two_axes(void *object, int color, float, float y, float x_scale, float y_scale,
    float frame);
extern void gfx_draw_screen_line(int, int y0, int, int y1, int color, int is_subpixel);
extern void gfx_draw_screen_rectangle(int left, int top, int right, int bottom, int z, void *colors);
extern void gfx_enable_screen_flag(void);
extern void gfx_fade_screen_effect(void);
extern void gfx_flush_light_part_indices(int index);
extern void gfx_free_point_light(int index);
extern void gfx_init_quad_packet_state(void *q, int font_id, int entry_index, int type_bits);
extern void gfx_init_view_context(void);
extern void gfx_install_dma_handlers(void);
extern void gfx_l00_draw_billboard_quad(void *source, int color, float alpha, float distance);
extern void gfx_l00_init_default_block(void *block);
extern void gfx_l00_init_default_block_2(void *block);
extern void gfx_link_packet_chain(void);
extern void gfx_load_texture_upload_params(void *records, int count);
extern void gfx_pack_render_command_fields(void *, int, int, int, int);
extern void gfx_process_view_entry(int index);
extern void gfx_project_world_point_to_screen(void *screen_out, void *world_pos);
extern void gfx_queue_draw_callback(void *, void *);
extern void gfx_queue_second_strip_packet(void);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern void gfx_reset_packet_buffer(void);
extern void gfx_reset_record_list(void);
extern void gfx_resident_table_reset(void);
extern void gfx_select_packet_buffer_setup(void);
extern void gfx_set_clamped_view_distance(float value);
extern void gfx_set_clear_color_packet(int red, int green, int blue, int alpha);
extern void gfx_set_gs_register_constant(void);
extern void gfx_set_scissor_clamped(int, int, int y0, int y1);
extern void gfx_setup_scale_record(int index, int flag);
extern void gfx_start_color_fade(void *, void *);
extern void gfx_start_dma_channel0_and_wait(void *);
extern int gfx_swap_packed_color_channels(unsigned int color, int mask);
extern void gfx_swap_packet_buffer(void);
extern void gfx_transform_and_draw_entries(void *entries, int entry_count, void *matrix, int passes, void *draw_arg);
extern void gfx_update_all_view_transforms(void);
extern void gfx_update_color_fade(void *owner, struct ColorFade *fade);
extern void gfx_update_fog(void);
extern int gfx_upload_records_to_buffer_slot(void *src, u32 slot, int first_record, int count, int mode);
extern void gfx_wait_for_dma_status_bits(int);
extern int gfx_wait_paths_idle(int, int);
extern void gfx_world_point_to_pixels(void *world_pos, void *out_x, void *out_y);
extern void gfx_world_to_screen_unit(int world_pos, void *screen_x, void *screen_y);
extern void gfx_write_clear_color_packets(void);
extern void light_moby_from_zones(void *);
extern void load_copy_header_relocate_pointers(void *dest, void *src);
extern int load_is_class_cached(int value);
extern void load_select_segment_update_world(int index);
extern void render_environment_mapped_object(void *object);
extern void render_water_grids(void *water_grid, int count);
extern void shadow_update_direction(void);
extern int slot_alloc_for_object(void *object, unsigned int flags);
extern signed char slot_list_add(void *, void *);
extern void slot_list_remove(void *state, int index);
extern void stub_empty_10(void);
extern void stub_empty_11(void);
extern void stub_empty_14(void *, void *, int, int);
extern void stub_empty_16(void *, int);
extern unsigned int stub_empty_23(void);
extern unsigned int stub_empty_24(void);
extern void stub_empty_3(void);
extern void stub_empty_4(void);
extern u32 stub_empty_7(int, int);
extern unsigned int stub_empty_8(int, int);
extern void tex_build_draw_packets(void *);
extern void tex_load_level_pack(void *level);
extern void tex_load_pack_to_vram(int pack);
extern int tex_run_upload_and_setup(void);
extern long long tex_upload_blocks_return_setup(int data, int destination, int width, int height);
extern void tex_upload_main_textures(void);
extern void tex_upload_object_textures(void *object, int mode);

#endif /* GAME_RENDER_H */
