#include "common.h"
#include "enums/level.h"
#include "structs/memcard.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/disc_table.h"
#include "globals/hero_moby_default.h"

extern DiscTable g_disc_table;
extern char g_is_pal_video[] __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_iop_block_table __attribute__((sda));
extern int g_current_weapon_channel __attribute__((sda));
extern int g_save_menu_flags __attribute__((sda));
extern HeroMobyDefault g_hero_moby_default;
extern int mem_compute_sized_offset(int, void *);
extern void save_load_packet(char *);

/* Loads the saved game data into memory, restores it, and then resets the save menu state back to its starting values. */
void save_load_game_data_reset_menu_pal(void)
{
    char buf[40];
    char *p;
    char *data;

    mem_compute_sized_offset(g_disc_table.new_game.size << 11, &p);
    snd_pump_music_and_disc_read(1);
    load_read_disc_with_pause((int)p, g_disc_table.new_game.sector + g_disc_table.misc_base, g_disc_table.new_game.size);
    data = p;
    data += *(int *)(data + 0x10);
    mem_copy_aligned(buf, g_is_pal_video, 40);
    save_load_packet(data);
    mem_copy_aligned(g_is_pal_video, buf, 40);
    g_current_map_index = LEVEL_ARANOS_TUTORIAL;
    if (g_memcard_state.save_requests != 0)
        g_memcard_state.save_requests = 0;
    if (g_memcard_state.card[0].save_index >= 0)
        g_memcard_state.card[0].save_index = CARD_SLOT_NONE;
    g_iop_block_table = -1;
    g_save_menu_flags &= ~0x200;
    g_current_weapon_channel = -1;
    g_hero_moby_default.audio = -1;
    g_hero_moby_default.format = -1;
}
