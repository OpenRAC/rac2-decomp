#include "common.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"

extern DiscTable g_disc_table;
extern char g_moby_animation_state_pool[];
extern int g_pif_vram_address __attribute__((sda));
extern unsigned long long g_disc_table_pif_word __attribute__((sda));
extern void LoadPifAsPSMT8H(char *, unsigned long long *, int, int);

void tex_load_pif_from_disc_table_pal(void)
{
    unsigned long long local[4];
    char *data = g_moby_animation_state_pool;
    load_read_disc_with_pause(data, g_disc_table.font.sector + g_disc_table.misc_base, g_disc_table.font.size);
    LoadPifAsPSMT8H(data, local, g_pif_vram_address, 0x3FFC00);
    g_disc_table_pif_word = local[0];
}
