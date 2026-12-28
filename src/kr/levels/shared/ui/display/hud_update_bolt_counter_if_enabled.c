#include "common.h"
#include "structs/ui.h"
#include "structs/collision.h"

extern UiState *g_ui_l00;

extern void UpdateBoltCounter_kr(int);

/* Calls the bolt counter update only when the level has the counter enabled. */
void hud_update_bolt_counter_if_enabled_kr(int argument)
{
    if ((int)g_ui_l00 != 0) {
        UpdateBoltCounter_kr(argument);
    }
}

/* A relocatable pointer block: `count` items whose `ptr` fields hold offsets from the block start. */
typedef struct RelocItem {
    int pad00[3];
    int ptr;
} RelocItem;

typedef struct RelocBlock {
    int count;
    int pad04[3];
    RelocItem items[1];
} RelocBlock;

/* The same two pointers under two names: the stores of 0 are absolute `lui $at` stores in retail, the others $gp-relative. */
extern RelocBlock *g_reloc_block_first __attribute__((section(".sdata")));

extern RelocBlock *g_reloc_block_second __attribute__((section(".sdata")));
