#include "common.h"
#include "structs/memcard.h"



extern s32 g_menu_stream_chunk_keys[] __attribute__((sda));

extern u32 g_menu_stream_chunk_flags[] __attribute__((sda));


/* func_002DDEC8 is in 002DDEC8-g8.c (-G8 small data). */

/* func_002DE0D0 is in 002DDEC8-animation.c. */

/* The chunk table: a key and its flags, one pair per chunk. */
typedef struct {
    u32 key;
    u32 flags;
} Chunk;

extern int g_menu_chunk_table[] __attribute__((sda));
extern s32 g_pause_menu_state[];

/* Fills the chunk table at D_001B1F50 with (key, flags) pairs: the keys step
   by 0x11800 for the small chunks and by 0x4F000 for the large ones, and the
   flags say which. With a parameter it lays out four groups of chunks, without
   one only the first; the rest of the table is cleared. The retail function
   returns nothing, so it is void here (002D5E98.c declares it int and drops
   the result). */
void menu_stream_chunk_table_init(s32 param)
{
    s32 *state = g_pause_menu_state;
    u32 key_a = state[0x118 / 4];
    u32 key_b = state[0x11C / 4];
    s32 small_count_a, small_count_b, large_count_a, large_count_b;
    s32 slot, group_end;

    if (!param) {
        small_count_a = 1;
        small_count_b = 0;
        large_count_a = 0;
        large_count_b = 0;
    } else {
        small_count_a = 2;
        small_count_b = 1;
        large_count_a = 2;
        large_count_b = 1;
    }
    slot = 0;
    group_end = small_count_a;
    while (slot < group_end) {
        ((Chunk *)g_menu_chunk_table)[slot].key = key_a;
        ((Chunk *)g_menu_chunk_table)[slot].flags = 0;
        key_a += 0x11800;
        slot++;
    }
    group_end += small_count_b;
    while (slot < group_end) {
        ((Chunk *)g_menu_chunk_table)[slot].key = key_b;
        ((Chunk *)g_menu_chunk_table)[slot].flags = 0;
        key_b += 0x11800;
        slot++;
    }
    group_end += large_count_a;
    while (slot < group_end) {
        ((Chunk *)g_menu_chunk_table)[slot].key = key_a;
        ((Chunk *)g_menu_chunk_table)[slot].flags = 1;
        key_a += 0x4F000;
        slot++;
    }
    group_end += large_count_b;
    while (slot < group_end) {
        ((Chunk *)g_menu_chunk_table)[slot].key = key_b;
        ((Chunk *)g_menu_chunk_table)[slot].flags = 1;
        key_b += 0x4F000;
        slot++;
    }
    while (slot < 5) {
        ((Chunk *)g_menu_chunk_table)[slot].flags = 0;
        ((Chunk *)g_menu_chunk_table)[slot].key = 0;
        slot++;
    }
}


extern void load_request_disc_read_break(void);

/* The chunk table again, as signed (key, flags) pairs indexed directly: read
   through a Chunk cast of the int array, the loop compiles to another shape. */
typedef struct {
    int key;
    int flags;
} ChunkSlot;
extern ChunkSlot D_001B1F50_slots[] __asm__("D_001B1F50") __attribute__((sda));

/* rac1-decomp src/game/pause.c: release_menu_stream_buffer */
/* Releases the chunk whose key matches. Bit 1 means taken; bit 2 on top of it
   means the chunk also holds the latch at byte 0xDB of D_001F2840, which is
   handed back through func_002B7AD0 first. Always returns 0. */
int release_menu_stream_buffer(int key)
{
    int i;
    unsigned char *state;

    for (i = 0; i < 5; i++) {
        if (D_001B1F50_slots[i].key == key) {
            if ((D_001B1F50_slots[i].flags & 2) != 0) {
                if ((D_001B1F50_slots[i].flags & 4) != 0) {
                    state = (unsigned char *)g_pause_menu_state;
                    D_001B1F50_slots[i].flags ^= 4;
                    if (state[0xDB] != 0) {
                        load_request_disc_read_break();
                        state[0xDB] = 0;
                    }
                }
                D_001B1F50_slots[i].flags &= ~2;
                return 0;
            }
        }
    }
    return 0;
}

extern int g_menu_chunk_table[] __attribute__((sda));
extern int g_menu_chunk_flags[] __attribute__((sda));

/* Finds the stream chunk with this key and returns its size (large or small), or -1 if there is none. */
int menu_stream_chunk_get_size(int key)
{
    int count = 0;
    unsigned int large = 0x4F000;
    int *flags = g_menu_chunk_flags;
    int *keys = g_menu_chunk_table;
    do {
        count++;
        if (*keys == key)
            return (*flags & 1) ? large : 0x11800;
        flags += 2;
        keys += 2;
    } while (count < 5);
    return -1;
}

/* authored C for independently verified level-native body */
/* Marks the stream chunk with this key as holding the latch. Returns 0 if found, 1 if not. */
s32 menu_stream_chunk_set_latch(s32 key) {
 s32 count=0;
 u32 *flags=g_menu_stream_chunk_flags;
 s32 *keys=g_menu_stream_chunk_keys;
 do {
  count++;
  if(*keys!=key) {flags+=2;keys+=2;continue;}
  *flags|=4;return 0;
 }while(count<5);
 return 1;
}

/* Clears the latch mark of the stream chunk with this key. Returns 0 if found, 1 if not. */
int menu_stream_chunk_clear_latch(int key)
{
    int count = 0;
    int mask = -5;
    int *flags = g_menu_chunk_flags;
    int *keys = g_menu_chunk_table;
    do {
        count++;
        if (*keys != key) {
            flags += 2;
            keys += 2;
            continue;
        }
        *flags &= mask;
        return 0;
    } while (count < 5);
    return 1;
}

/* Sets up a menu text box rectangle that covers the whole menu, with the text centred. */
void pack_image_descriptor(unsigned short *box,u8 *menu) {
 box[0]=0;
 box[1]=*(unsigned short *)(menu+0x24);
 box[2]=0;
 box[3]=*(unsigned short *)(menu+0x20);
 box[4]=*(s32 *)(menu+0x20)>>1;
 box[5]=*(s32 *)(menu+0x24)>>1;
 box[8]=0x10;box[9]=0;
}


typedef struct {
    char b[8];
} CdClock;

extern int sceCdReadClock(CdClock *);
extern void clock_to_local_time(unsigned char *);
extern void map_copy_band_colours(void);
extern void map_fill_buffer(void *);
extern void save_build_packet(int);
extern unsigned char g_cd_clock_buffer[8] __attribute__((sda));
extern unsigned char g_map_occlusion_data[];
extern int g_current_map_index __attribute__((sda));
extern MemoryCardState g_memcard_state;
extern void save_load_game_data_reset_menu(int, int);

/* Starts saving the game into a slot: stores the time, queues the save job and remembers which slot is used. */
void save_start_to_slot(int saveName, int slotIndex)
{
    unsigned char *state = &g_memcard_state;
    sceCdReadClock((CdClock *)g_cd_clock_buffer);
    clock_to_local_time(g_cd_clock_buffer);
    map_copy_band_colours();
    map_fill_buffer(g_map_occlusion_data + (g_current_map_index << 11));
    save_build_packet(saveName);
    *(int *)&((MemoryCardState *)state)->buf = saveName;
    ((MemoryCardState *)state)->card[0].save_index = slotIndex;
    ((MemoryCardState *)state)->chosen_card = 0;
    if (((MemoryCardState *)state)->job < 0) {
        ((MemoryCardState *)state)->job_card = 0;
        ((MemoryCardState *)state)->job = CARD_JOB_SAVE;
    }
}

/* Clears the chosen slot, then starts saving the game into it. */
void save_clear_slot_and_start(int saveName, int slotIndex)
{
    unsigned char *state;
    save_load_game_data_reset_menu(saveName, slotIndex);
    sceCdReadClock((CdClock *)g_cd_clock_buffer);
    clock_to_local_time(g_cd_clock_buffer);
    save_build_packet(saveName);
    state = &g_memcard_state;
    ((MemoryCardState *)state)->chosen_card = 0;
    ((MemoryCardState *)state)->card[0].save_index = slotIndex;
    *(int *)(state + slotIndex * 0x1C + 0x30) = 0;
    *(int *)&((MemoryCardState *)state)->buf = saveName;
    if (((MemoryCardState *)state)->job < 0) {
        ((MemoryCardState *)state)->job_card = 0;
        ((MemoryCardState *)state)->job = CARD_JOB_SAVE;
    }
}



/* If scoring is switched on, adds an amount to the running total and passes it on. */
void hud_add_to_active_total(s32 object, s32 amount)
{
    extern s32 g_pause_menu_state[];
    extern void tex_upload_object_textures(s32, s32);
    if (g_pause_menu_state[0x168 / 4] != 0) {
        g_pause_menu_state[0x16C / 4] += amount;
        tex_upload_object_textures(object, amount);
    }
}

/* func_002DF190 is matched in 002DDEC8-g8.c (-G8 small data). */
