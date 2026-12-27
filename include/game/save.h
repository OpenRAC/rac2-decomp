#ifndef GAME_SAVE_H
#define GAME_SAVE_H

/* The memory card. See docs/game/memory_card.md. */

#include "common.h"

extern int MemcardSave(int request, int level);
extern void level_forward_draw_args(void *box, int style, int text, int mode, int center, int length, int single, int first, void *second, void *third);
extern void level_forward_value(int value);
extern void level_store_value_pair(int, void *);
extern void mc_update_state(void);
extern int memcard_GetDataSize(void *records);
extern int func_002B49E0(int index, int mode, int arg_a, int arg_b, void *flag);
extern int func_002B4B70(int value, int index);
extern void save_build_packet(void *packet);
extern int save_count_filled_slots(void);
extern int save_count_items_above_baseline(void);
extern int save_count_nonzero_flags(void);
extern int save_get_baseline_count(void);
extern int save_is_record_value(int value, int index);
extern void save_load_game_data_reset_menu(void);
extern int func_L05_0037AA88(int index);
extern void FillSaveSlotInfo(char *src, int slot, int entry);
extern int FindSlotTableKey(int id, int *out);
extern void level_forward_pair(int first, int second);
extern void level_run_update(void);
extern void mc_show_message_on_problem(void);
extern void save_build_file_names(void *record);
extern void save_load_packet(int *packet);
extern void save_mark_matching_level_slots(void);
extern int save_pack_records(char *saveBuf, int slotIndex, int *records);
extern void save_reset_slot_ids(void);
extern int save_verify_block_checksum(char *buf);
extern s32 slot_release_by_key(struct Moby *slotKey);
extern void update_nanotech_ball_slot_offsets(void);

#endif /* GAME_SAVE_H */
