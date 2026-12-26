#include "common.h"
#include "game/gameplay.h"
#include "structs/disc_table.h"

typedef struct {
    s32 file;
    s32 slot;
    u8 *buf;
    s32 *hdr;
} StreamLoad;

typedef struct {
    void *data;
    void *addr;
    s32 size;
    s32 mode;
} SifDma;

extern DiscTable g_disc_table;
extern u8 *g_sound_bank_buffer MACRO_ADDR;

extern int load_start_disc_read_with_callback(void *, int, int, void (*)(int *, int), StreamLoad *);

/* Continues a streamed disc load. With go set to 0 it marks the load as finished; otherwise it sends the first chunk to the sound processor and starts reading the file. */
void load_continue_stream(StreamLoad *load, s32 go) {
    SifDma dma;
    u8 *buf;
    s32 *hdr;
    s32 slot_offset;
    s32 dma_id;

    if (go == 0) {
        load->file = -1;
    } else {
        if (g_disc_table.held_items[load->file].sound.size != 0) {
            slot_offset = load->slot * 0xC800;
            buf = load->buf;
            hdr = (s32 *)(buf + 0x18);
            dma.size = g_disc_table.held_items[load->file].sound.size << 11;
            dma.data = buf;
            dma.mode = 0;
            dma.addr = g_sound_bank_buffer + slot_offset;
            *(s32 *)(buf + 0x14) = 0xC000;
            hdr[0x28 / 4] = 0xC000;
            hdr[0x2C / 4] = 0xC000;
            FlushCache(0);
            dma_id = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(dma_id) >= 0) {
            }
        }
        load_start_disc_read_with_callback(load->buf, g_disc_table.held_items[load->file].model.sector + g_disc_table.held_base,
                      g_disc_table.held_items[load->file].model.size, load_release_class_cache_slot, load);
    }
}
