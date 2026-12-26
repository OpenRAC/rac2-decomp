#ifndef GAME_SAVE_H
#define GAME_SAVE_H

/* The memory card. See docs/game/memory_card.md. */

#include "common.h"

extern int MemcardSave(int request, int level);
extern void level_forward_draw_args(int box, int style, int text, int mode, int center, int length, int single,
    int first, int second, int third);
extern void level_forward_value(int value);
extern void level_store_value_pair(int, void *);
extern void mc_update_state(void);
extern int memcard_GetDataSize(void *records);
extern int request_begin_slot(int index, int mode, int arg_a, int arg_b, void *flag);
extern int request_end_slot(int value, int index);
extern void save_build_packet(void *packet);
extern int save_count_filled_slots(void);
extern int save_count_items_above_baseline(void);
extern int save_count_nonzero_flags(void);
extern int save_get_baseline_count(void);
extern int save_is_record_value(int value, int index);
extern void save_load_game_data_reset_menu(void);
extern int slot_find_active_in_chain(int index);

#endif /* GAME_SAVE_H */
