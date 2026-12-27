#ifndef GAME_SYSTEM_H
#define GAME_SYSTEM_H

/* Loading, streams and controllers. */

#include "common.h"

struct Camera;
struct Moby;
struct PadState;
struct UiGadgetScreen;
struct UiListPage;
struct UiPool;
struct UiQuickSelectScreen;
struct UiSoundScreen;
struct UiToggleScreen;

extern void InitEffectStrips(void *object, void *position, int unused);
extern void InitFileLoadSystem(void);
extern void InitHealthDrainSlots(void);
extern void InitRaceParticipants(struct Moby *controller);
extern int LoadLevelArchiveResources(int load, int resume);
extern char *LoadLevelData(int reload);
extern void RunBootTitleLoop(void);
extern void func_L05_00442A58(struct Camera *obj, float *yawRate, float *pitchRate);
extern int cam_clear_override_slots(void);
extern void compose_bitmap_from_mask(unsigned char *dst, unsigned char *a, unsigned char *b, unsigned char *mask);
extern void controls_screen_init(struct UiToggleScreen *object, struct UiPool *argument);
extern void cutscene_end(void);
extern void cutscene_start(int cutscene_id);
extern void equipment_copy_owner_transform(struct Moby *owner, struct Moby *part);
extern void fade_tick_timer(void);
extern void gadget_screen_move_column(struct UiGadgetScreen *owner, int buttons);
extern void gfx_convert_float_pair_bias_coords(char *position, int *screen_x, int *screen_y, int y_offset);
extern void gfx_draw_jittered_billboard_quad_l05(void *position, int texture, float size, float offset, float roll,
    float unused, float jitter, int mode);
extern void goal_controller_update(struct Moby *object);
extern int func_L05_00445980(void);
extern void iop_init_remote_buffer_server(void);
extern int is_nanotech_ball_target_line_clear(struct Moby *ball);
extern void lancer_init(struct Moby *object);
extern void level_run_per_frame_passes(void);
extern void list_page_init(struct UiListPage *object, struct UiPool *argument);
extern void load_relocate_data_table_offsets(void);
extern s32 load_start_disc_entry(s32 entry_index, s32 owner, s32 dest, s32 first_part_only);
extern void load_start_disc_entry_by_id(int id, int destBuffer);
extern int map_find_free_slot(int reverse);
extern void map_move_cache_slot(int dstSlot, int srcSlot);
extern int map_refresh_ready_flag(void);
extern void moby_compute_throw_velocity(float *start, float *destination, float *velocity, float gravity,
    float min_range, float limit);
extern void node_free_effect_object(int idx);
extern void node_free_slot(int idx);
extern void pad_decode_reading(struct PadState *pad_state, u8 *reading, s32 length);
extern int pad_presses_within_frames(int first_buttons, int second_buttons, int window_frames, int max_gap);
extern char *pair_choose_owner_for_key(char *key, char **candidates, int count, int *outFreePick, int kind);
extern void pair_clear_owner_key_entries(struct Moby *key);
extern s32 pair_find_owner_key_value(void *key, void *owner);
extern int pair_is_owner_key_free(struct Moby *key, void *owner);
extern int func_L05_004459B0(void *arg);
extern void protopet_init(struct Moby *object);
extern void quick_select_screen_init(struct UiQuickSelectScreen *self, struct UiPool *owner);
extern u32 save_test_flag_bit(s32 index);
extern int shooter_init(struct Moby *object);
extern void single_toggle_d_init(struct UiToggleScreen *object, struct UiPool *argument);
extern void single_toggle_e_init(struct UiToggleScreen *object, struct UiPool *argument);
extern void sound_screen_init(struct UiSoundScreen *object, struct UiPool *argument);
extern void sparkle_init_table(void *owner);
extern char *stream_spawn_piece(char *position, char *rotation, float scale, float phase);
extern void subtitles_screen_init(struct UiToggleScreen *object, struct UiPool *argument);
extern void text_format_localized_amount(int index, unsigned char *output);
extern void thread_accumulate_timer_ticks(void);
extern void timer_update_ticks_per_frame(void);
extern int vblankHandler(void);
extern void vibration_screen_init(struct UiToggleScreen *object, struct UiPool *argument);
extern void walker_init(struct Moby *object);

#endif /* GAME_SYSTEM_H */
