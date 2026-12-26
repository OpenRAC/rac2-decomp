#include "common.h"
#include "structs/voice.h"
#include "structs/disc_table.h"

extern DiscTable g_disc_table;
extern void load_store_callback_result(int, long);
extern void snd_BankLoadByLoc_CB(void *, int, void (*)(int, long), unsigned long);

/* Starts loading the first sound bank and stores the result in its status slot when done. */
void snd_load_first_bank(void) {
    char *statusBase = &g_sound_state;
    DiscTable *disc = &g_disc_table;
    *(unsigned int *)(statusBase + 0x17A0) = 0xFFFFFFFFu;
    snd_BankLoadByLoc_CB((void *)(disc->level_first_bank.sector + disc->level_base), 0, load_store_callback_result,
                  (unsigned long)(unsigned int)(statusBase + 0x17A0));
}
