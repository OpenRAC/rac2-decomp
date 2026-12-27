#include "common.h"
#include "game/render.h"


/* Loads a class into a cache slot, waiting for pending disc reads before and after. */
void load_class_into_cache_slot_synced_pal(void *id, void *slotIndex)
{
    snd_pump_music_and_disc_read(1);
    load_class_into_cache_slot(id, slotIndex);
    snd_pump_music_and_disc_read(1);
}
