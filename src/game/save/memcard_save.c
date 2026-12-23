#include "common.h"

/* Start a memory-card save. Adapted from RAC1 memcard_Save (GPL-3.0),
 * using RAC2's slot layout and the observed byte-sized entry field. */
extern char g_memcard_state[];
extern char g_cd_clock_buffer[] MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern int g_player_bolts MACRO_ADDR;
extern int g_frame_counter_2 MACRO_ADDR;
extern unsigned char g_extras_unlocked_flag MACRO_ADDR;
extern int g_save_menu_flags MACRO_ADDR;
extern unsigned char g_map_unlocked_flags[] MACRO_ADDR;
extern char g_map_occlusion_data[], g_memcard_save_buffer[], g_memcard_slot_buffer[];
extern int g_save_record_layout_main[], g_save_record_layout_slot[];
extern int sceCdReadClock(void *);
extern void clock_to_local_time(void *);
extern void map_copy_band_colours(void), map_fill_buffer(void *);
extern void *memcpy(void *, const void *, unsigned int);
extern int save_pack_records(void *, int, int *);
/* Prepares a memory card save: stamps the clock, packs the save records into the two buffers and
   starts the write countdown (15) for the active card. `request` is OR-ed into the word at
   +0x17C, and nothing is packed while that word stays 0. A non-negative `level` is saved as the
   current, unlocked level without changing the running game. Returns 1 while the countdown
   stands at 15; with no usable card, returns whether `request` is 0. */
int MemcardSave(int request, int level) {
 unsigned char was_unlocked;
 sceCdReadClock(g_cd_clock_buffer);
 clock_to_local_time(g_cd_clock_buffer);
 map_copy_band_colours();
 map_fill_buffer(g_map_occlusion_data + (g_current_map_index << 11));
 {
  char *card_state = g_memcard_state;
  int active_card = *(int *)(card_state + 0x148);
  int pending;
  if (active_card == -1 || *(short *)(card_state + active_card * 0xA0 + 0x18) < 0) return request == 0;
  pending = *(int *)(card_state + 0x17C) | request;
  *(int *)(card_state + 0x17C) = pending;
  if (pending == 0) goto done;
  if (request == 0) g_save_menu_flags |= 0x200;
  if (*(int *)(card_state + 0x15C) >= 3) goto done;
  if (*(int *)(card_state + 0x164) >= 0) goto done;
  *(int *)(card_state + 0x150) = g_current_map_index;
  was_unlocked = 0;
  if (level >= 0) {
   g_current_map_index = level;
   was_unlocked = g_map_unlocked_flags[level];
   if (was_unlocked == 0) g_map_unlocked_flags[level] = 1;
  }
 }
 {
  char *memcard = g_memcard_state;
  char *slot_dates = memcard + 0x40;
  *(int *)(memcard + *(short *)(memcard + 0x18) * 0x1C + 0x34) = g_player_bolts;
  *(int *)(memcard + *(short *)(memcard + 0x18) * 0x1C + 0x30) = g_current_map_index;
  *(int *)(memcard + *(short *)(memcard + 0x18) * 0x1C + 0x3C) = g_frame_counter_2;
  memcpy(slot_dates + *(short *)(memcard + 0x18) * 0x1C, g_cd_clock_buffer, 8);
  *(int *)(memcard + *(short *)(memcard + 0x18) * 0x1C + 0x38) = g_extras_unlocked_flag;
  save_pack_records(g_memcard_save_buffer, 0, g_save_record_layout_main);
  save_pack_records(g_memcard_slot_buffer, *(int *)(memcard + 0x150), g_save_record_layout_slot);
  if (level >= 0) {
   g_map_unlocked_flags[g_current_map_index] = was_unlocked;
   g_current_map_index = *(int *)(memcard + 0x150);
  }
  if (*(int *)(memcard + 0x164) < 0) {
   *(int *)(memcard + 0x164) = 0xF;
   *(int *)(memcard + 0x168) = *(int *)(memcard + 0x148);
  }
 }
 done:
 { char *final_state = g_memcard_state; return *(int *)(final_state + 0x164) == 0xF; }
}
