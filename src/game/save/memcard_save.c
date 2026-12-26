#include "common.h"
#include "structs/memcard.h"

/* Start a memory-card save. Adapted from RAC1 memcard_Save (GPL-3.0),
 * using RAC2's slot layout and the observed byte-sized entry field. */
extern MemoryCardState g_memcard_state;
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
  MemoryCardState *card_state = &g_memcard_state;
  int active_card = card_state->chosen_card;
  int pending;
  if (active_card == -1 || card_state->card[active_card].save_index < 0) return request == 0;
  pending = card_state->save_requests | request;
  card_state->save_requests = pending;
  if (pending == 0) goto done;
  if (request == 0) g_save_menu_flags |= 0x200;
  if (card_state->state >= CARD_FORMAT) goto done;
  if (card_state->job >= 0) goto done;
  card_state->level_index = g_current_map_index;
  was_unlocked = 0;
  if (level >= 0) {
   g_current_map_index = level;
   was_unlocked = g_map_unlocked_flags[level];
   if (was_unlocked == 0) g_map_unlocked_flags[level] = 1;
  }
 }
 {
  MemoryCardState *memcard = &g_memcard_state;
  SaveClock *slot_dates = &memcard->card[0].slots[0].clock;
  memcard->card[0].slots[memcard->card[0].save_index].bolts = g_player_bolts;
  memcard->card[0].slots[memcard->card[0].save_index].level = g_current_map_index;
  memcard->card[0].slots[memcard->card[0].save_index].time = g_frame_counter_2;
  memcpy((char *)slot_dates + memcard->card[0].save_index * sizeof(McSaveSlot), g_cd_clock_buffer, 8);
  memcard->card[0].slots[memcard->card[0].save_index].challenge_mode_count = g_extras_unlocked_flag;
  save_pack_records(g_memcard_save_buffer, 0, g_save_record_layout_main);
  save_pack_records(g_memcard_slot_buffer, memcard->level_index, g_save_record_layout_slot);
  if (level >= 0) {
   g_map_unlocked_flags[g_current_map_index] = was_unlocked;
   g_current_map_index = memcard->level_index;
  }
  if (memcard->job < 0) {
   memcard->job = CARD_SAVE_GAME;
   memcard->job_card = memcard->chosen_card;
  }
 }
 done:
 { MemoryCardState *final_state = &g_memcard_state; return final_state->job == CARD_SAVE_GAME; }
}
