#include "common.h"
#include "enums/level.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/math.h"
#include "globals/upload_slots.h"
#include "structs/disc_table.h"

extern int g_menu_panel_active[] __attribute__((sda));
extern int g_menu_panel_flag[] __attribute__((sda));

extern int *g_map_select_list __attribute__((section(".sdata")));
extern int *g_map_select_list_entries __attribute__((sda));
extern unsigned char g_map_overlay_flag __attribute__((section(".sdata")));
extern int map_is_entry_available(int);

extern DiscTable g_disc_table_bytes;

extern short g_load_entry_index[];

int load_start_disc_entry(int, int, int, int);

/* --- verbatim preprocessed fp-bit.c ends here --- */

extern u8 BOOT_D_001395B8[];

typedef struct {
    u8 prefix[0xa7];
    u8 fielda7;
} OrbitalBitmapView;

extern u8 g_game_flag_table[];

extern int g_map_used_slot_table[];

/* 28-entry table scan.  The table is reached through the resident pointer at
   0x1AA7F0; the caller's id is looked up from index 0, the first hit wins, and
   an index is rejected when its slot is empty while the small-data flag at
   0x1A79F0 is set.  The flag is read through $gp and the load sits in the delay
   slot of the bail-out branch, so the body needs the -G8 small-data profile.

   Measured shape note: the table pointer must be reached through the global
   itself (`g_map_id_table[i]`), not through a local `int *` copy.  With a local the
   allocator keeps one register for the whole live range (26 instructions);
   with the global gcc loads it into $v1, hoists the loop-invariant value and
   emits the retail `move $a2,$v1` copy at the block boundary (28 instructions,
   byte-identical). */
extern int *g_map_id_table __attribute__((sda));

extern int g_current_map_index_small __attribute__((sda));

extern int g_map_overlay_state[];

extern void F6df9730c_FUN_00282B50(char *dst, int *src, int count);

/* Substitute the first percent selector in a record's localized text. */
typedef struct {
    unsigned char gap0[10];
    short text_id;
    short mapped_key;
    unsigned char gap0e[26];
} DobboFormatRow396;

typedef struct {
    unsigned char gap0[32];
    DobboFormatRow396 *rows;
} DobboFormatRoot396;

extern DobboFormatRoot396 g_format_root;

extern const char g_str_amount_format[];

extern const char g_str_amount_plain[];

extern int sprintf(char *, const char *, ...);

/* scans a 48-entry table of 20-byte records for a record whose first word equals an argument, and when the scan succeeds stores the found index into a short counter and calls a helper with (index, -1, second argument, 1). */
void load_start_disc_entry_by_id(int id, int destBuffer)
{
    int i;

    for (i = 0; i < 48; i++) {
        if (g_disc_table_bytes.held_items[i].oclass == id)
            break;
    }
    if (i != 48) {
        g_load_entry_index[0] = (short)i;
        load_start_disc_entry(i, -1, destBuffer, 1);
    }
}

extern int g_vram_cursor[] __attribute__((sda));

extern int g_palette_upload_count[] __attribute__((sda));

extern UploadSlots g_upload_slots[];

typedef struct {
    char *clut;
    char *pix;
    char pad08[0xC];
    int clutSize;
    char pad18[0x34];
    int tw;
    int th;
    char pad54[0xC];
} TexDesc;

/* Loads a 256-colour texture file p (width at +8, height at +0xC, CLUT at +0x20,
   pixels after it): the CLUT and the pixels take the next VRAM space, the texture
   is queued in the 64-entry upload table and its GS TEX0 value is returned.  The
   TEX0 value is written with RAC1's mixed signed/unsigned grouping loaders.c:
   the casts stop fold's tree flattening, which keeps retail's term order. */
long load_texture_file(char *p)
{
    TexDesc t;
    int w;
    int cbp;
    int tbp;
    int addr;
    long reg;

    t.clut = p + 0x20;
    t.clutSize = 0x400;
    t.tw = log2dim(*(int *)(p + 8));
    t.th = log2dim(*(int *)(p + 0xC));
    t.pix = p + 0x20 + t.clutSize;
    addr = g_vram_cursor[0];
    cbp = addr >> 8;
    addr += 0x400;
    tbp = addr >> 8;
    g_vram_cursor[0] = addr + (1 << (t.tw + t.th));
    w = t.tw - 6;
    if (w < 0) {
        w = 0;
    }
    w = 1 << w;
    reg = (long)((unsigned long)((long)tbp | ((long)w << 14) | ((long)0x13 << 20)
                                 | ((long)t.tw << 26))
                 | ((unsigned long)t.th << 30) | ((unsigned long)1 << 34)
                 | ((unsigned long)cbp << 37))
        | ((long)4 << 61);
    if (g_palette_upload_count[0] < 0x40) {
        g_upload_slots[g_palette_upload_count[0]].palette = (int)t.clut;
        g_upload_slots[g_palette_upload_count[0]].palette_address = cbp;
        g_upload_slots[g_palette_upload_count[0]].zero = 0;
        g_upload_slots[g_palette_upload_count[0]].image = (int)t.pix;
        g_upload_slots[g_palette_upload_count[0]].width = t.tw;
        g_upload_slots[g_palette_upload_count[0]].height = t.th;
        g_upload_slots[g_palette_upload_count[0]].image_address = tbp;
        g_palette_upload_count[0]++;
    }
    return reg;
}

/* Sets one bit in the saved-flags bitmap and returns whether it was already set. */
s32 save_test_and_set_flag_bit(s32 index)
{
    s32 byteIndex = index / 8;
    s32 bit = index % 8;
    s32 wasSet;

    if ((u32)bit < 8) {
        wasSet = (BOOT_D_001395B8[byteIndex + 0xA7] >> bit) & 1;
    } else {
        wasSet = 0;
    }
    if ((u32)bit < 8) {
        BOOT_D_001395B8[byteIndex + 0xA7] |= 1 << bit;
    }
    return wasSet;
}

/* returns the indexed resident bit using signed division by eight and an unsigned remainder validity guard */
u32 save_test_flag_bit(s32 index) {
    s32 byteIndex=index/8;
    u32 bit=index%8;
    u32 previous=0;
    if(bit<8) {
        OrbitalBitmapView *state=(OrbitalBitmapView *)(g_game_flag_table+byteIndex);
        previous=((s32)state->fielda7>>bit)&1;
    }
    return previous;
}

/* shared native body of family 9306cc1f965a5c85 */
/* Finds the first used map slot out of five that is still unassigned, scanning forward or backward. */
int map_find_free_slot(int reverse)
{
    int *usedTable = g_map_used_slot_table;
    int *assignTable = usedTable + 5;
    int i;

    for (i = 0; i < 5; i++) {
        int slot = reverse ? 4 - i : i;
        if (usedTable[slot] == 0)
            continue;
        if (assignTable[slot] != -1)
            continue;
        return slot;
    }
    return -1;
}

/* Moves the cached map data from one of the five slots into another and frees the first one. */
void map_move_cache_slot(int dstSlot, int srcSlot)
{
    extern int g_map_overlay_state[];
    int *base = g_map_overlay_state;
    int *bufferPtrs = (int *)((char *)base + 0x288);
    int *sizes = (int *)((char *)base + 0x2B4);
    int *ids;

    FastMemCopy((void *)bufferPtrs[dstSlot], (void *)bufferPtrs[srcSlot], sizes[srcSlot] << 4);
    ids = (int *)((char *)base + 0x29C);
    ids[dstSlot] = ids[srcSlot];
    sizes[dstSlot] = sizes[srcSlot];
    ids[srcSlot] = -1;
}

/* Returns which of the five map cache slots holds the given map id, or -1. */
int map_find_cache_slot_by_id(int id) {
    extern int g_map_overlay_state[];
    int *base = g_map_overlay_state;
    int *p = base + 0x29C / 4;
    int i = 0;
    do {
        if (p[-5] != 0 && p[0] == id) return i;
        i++;
        p++;
    } while (i < 5);
    return -1;
}

/* looks the level up in the map's table and then walks the levels next to it */
int PickNextMap(void)
{
    int flag = g_map_overlay_flag ? 0x100 : 0;
    unsigned int id = g_map_overlay_state[0x230 / 4] + flag;
    int level;
    int *p;
    int index;
    unsigned int delta;
    int notfound;
    int limit;
    int one;
    int offset;
    int entry;

    if ((int)map_find_cache_slot_by_id(id) == -1) {
        if (map_is_entry_available(id) != 0)
            return id;
    }
    level = g_map_overlay_state[0x230 / 4];
    index = 0;
    if (level < 0x1C) {
        p = g_map_select_list;
        while (*p != level) {
            p++;
            index++;
        }
    }
    delta = 1;
    notfound = -1;
    one = 1;
    limit = 4;
    do {
        offset = index + delta;
        if (offset >= 0) {
            if (offset < 0x1C) {
                {
                    entry = g_map_select_list_entries[offset];
                    if (entry != 0) {
                        id = entry + flag;
                        if (map_find_cache_slot_by_id(id) == notfound && map_is_entry_available(id) != 0)
                            return id;
                    }
                }
            }
        }
        delta = ((int)delta > 0) ? -(int)delta : (one - delta);
    } while (delta != limit);
    return -1;
}

/* shared native body of family 490e2c59eb9d7105 */
/* Looks up a map's position in the 28-entry level table, or -1 if it is not there. */
int map_find_table_index(int mapId)
{
    int index = -1;
    int i;

    for (i = 0; i < 28; i++)
        if (g_map_id_table[i] == mapId) { index = i; break; }

    if (g_map_id_table[index] == 0)
        index = g_current_map_index_small ? -1 : index;

    return index;
}

/* Chooses which of the five map cache slots to reuse: a free one if there is one, otherwise the one farthest from the current map. */
int map_choose_slot_to_reuse(void)
{
    int i;
    int currentIndex;
    int bestDistance = 0;
    int best = -1;

    if (g_map_overlay_state[0x8C] == 0) {
        int j;

        for (j = 4; j >= 0; j--) {
            if (g_map_overlay_state[0xA2 + j] != 0 &&
                j != g_map_overlay_state[0xAC] &&
                g_map_overlay_state[0xA7 + j] == -1)
                return j;
        }
    }
    currentIndex = map_find_table_index(g_map_overlay_state[0x8C]);
    if (currentIndex == -1)
        return 1;
    for (i = 0; i < 5; i++) {
        int distance;

        if (g_map_overlay_state[0xA2 + i] == 0)
            continue;
        if (i == g_map_overlay_state[0xAC])
            continue;
        if (g_map_overlay_state[0xA7 + i] == -1)
            return i;
        distance = subtract_integer_with_clamp(map_find_table_index(g_map_overlay_state[0xA7 + i] & 0xFF) - currentIndex);
        if (bestDistance < distance) {
            bestDistance = distance;
            best = i;
        }
    }
    if (best == -1)
        best = 0;
    {
        int off = 0x29C;
        char *base = (char *)g_map_overlay_state;
        *(int *)(base + off + best * 4) = -1;
    }
    return best;
}

/* Builds a bitmap by taking each byte from one of two sources depending on the bits of a mask. */
/* rac1-decomp src/game/ui/map.c: compose_bitmap_from_mask() */
void compose_bitmap_from_mask(unsigned char *dst, unsigned char *a, unsigned char *b, unsigned char *mask) {
    int i;
    int j;
    int bit;
    unsigned char *next;

    for (i = 0; i <= 512 * 512 / 8 - 1; i++) {
        bit = 1;
        next = mask + 1;
        for (j = 7; j >= 0; j--) {
            if (*mask & bit) {
                *dst = *a;
            } else {
                *dst = *b;
            }
            bit <<= 1;
            a++;
            b++;
            dst++;
        }
        mask = next;
    }
}

extern int g_selected_map_index;
extern int map_refresh_ready_flag(void);

/* Stores the current map number and refreshes the map-ready flag. */
void map_set_current_and_refresh(int mapId) {
    g_selected_map_index = mapId;
    map_refresh_ready_flag();
}

extern int map_is_entry_available(int);

/* Picks the next free slot of the resident table and reports whether that
   slot is in use.  The resident flag at D_001A79F0_3 vetoes the slot while
   the table's counter is still empty.  The counter sits at the table's +0x230
   and the slot's own flag at its +0x24, so both are reached through the one
   base the retail uses (the array's indices 0x8C and 0x9). */
int map_refresh_ready_flag(void)
{
    if (g_map_overlay_state[0x8C] >= 0x1C)
        g_map_overlay_state[0x8C] = 0x1B;
    if (map_is_entry_available(g_map_overlay_state[0x8C]))
        g_map_overlay_state[0x9] = 1;
    else
        g_map_overlay_state[0x9] = 0;
    if (g_map_overlay_state[0x8C] == 0) {
        if (g_current_map_index_small != LEVEL_ARANOS_TUTORIAL)
            g_map_overlay_state[0x9] = 0;
    }
    return g_map_overlay_state[0x9] != 0;
}

extern void decode_map_rle_row(u8 *, s32, u8 *, short *);

/* The 16 KB of fast memory in the CPU. */
#define SCRATCHPAD 0x70000000

/* packs a mask of the non-zero nibbles of every 32-nibble group of the
   4-bit-per-pixel bitmap that decode_map_rle_row leaves at 0x70000000 */
/* rac1-decomp src/game/ui/map.c: decode_map_mask() */
void map_build_mask_bitmap(int *dst, unsigned char *src, short *offs) {
    int row;
    unsigned char *points = (unsigned char *)SCRATCHPAD;

    for (row = 0; row < 256; row++) {
        int *p;
        int j;

        decode_map_rle_row(points, row, src, offs);
        {
            int column = row % 16;
            int square_row = row / 16;
            p = dst + (column + square_row * 512);
        }
        for (j = 0; j < 32; j++) {
            int bits = 0;
            int k;

            for (k = 0; k < 32; k++) {
                unsigned char b = points[j * 16 + (k >> 1)];
                int v;

                if (k & 1) {
                    v = b >> 4;
                } else {
                    v = b & 0xF;
                }
                if (v != 0) {
                    bits |= 1 << k;
                }
                if ((k & 31) == 31) {
                    *p++ = bits;
                    bits = 0;
                }
            }
            p += 15;
        }
    }
}

/* Unpacks one run-length coded row of the map picture into 4-bit pixels. */
/* rac1-decomp src/game/ui/map.c: decode_map_rle_row() */
void decode_map_rle_row(unsigned char *dst, int row, unsigned char *src, short *offs) {
    int half = 0;
    unsigned char *p;
    int n;
    int i;

    if (row != 0) {
        p = src + offs[row - 1];
    } else {
        p = src + 0x200;
    }
    n = (src + offs[row] - p) * 2 / 3;
    for (i = 0; i < n; i++) {
        int nib = i * 3;
        unsigned char *q = p + (nib >> 1);
        unsigned char v = q[0];
        unsigned char c = q[1];
        unsigned char pair;
        int count;

        if (nib & 1) {
            v >>= 4;
        } else {
            c = (c << 4) | (v >> 4);
            v &= 0xF;
        }
        pair = v | (v << 4);
        count = 256;
        if (c != 0) {
            count = c;
        }
        if (half) {
            *dst |= v << 4;
            dst++;
            half = 0;
            count--;
        }
        if (count != 0) {
            do {
                *dst = pair;
                count -= 2;
                dst++;
            } while (count > 0);
            if (count != 0) {
                dst--;
                half = 1;
                *dst = v;
            }
        }
    }
}

extern int g_current_map_index_elements[] __attribute__((sda));

extern int g_map_fill_max_counts[];

extern int compress_map_coverage(void *, int, int, int);

extern void map_build_occlusion_from_image(void *);

/* Passes the 0x800-byte buffer to FastMemSet when the table's field at +0x28 is
   clear or its field at +0x238 is negative.  Otherwise goes through compress_map_coverage
   and keeps the largest count per flag value.  The flag has no size here, so it is
   a macro load: $gp in a delay slot, absolute elsewhere. */
void map_fill_buffer(void *buffer)
{
    int *table = g_map_overlay_state;
    int count;

    if (table[0x10 / 4] == 0)
        return;
    if (table[0x28 / 4] == 0 || table[0x238 / 4] < 0) {
        FastMemSet(buffer, 0, 0x800);
        return;
    }
    save_test_and_set_flag_bit(g_current_map_index_elements[0]);
    count = compress_map_coverage(buffer, 0x800, table[0x14 / 4], table[0xC / 4]);
    if (count == -1)
        map_build_occlusion_from_image(buffer);
    if (g_map_fill_max_counts[g_current_map_index_elements[0]] < count)
        g_map_fill_max_counts[g_current_map_index_elements[0]] = count;
}

/* Expands a 1-bit mask picture into 4-bit pixels and writes it out in repeated 64-byte pieces. */
void map_expand_mask_to_pixels(char *dst, unsigned char *src)
{
    int nibbleTable[256];
    int chunk[16];
    int *chunkPtr;
    int i, j, k;

    for (i = 0; i < 256; i++) {
        nibbleTable[i] = 0;
        if (i & 0x01) nibbleTable[i] = 0x0000000f;
        if (i & 0x02) nibbleTable[i] |= 0x000000f0;
        if (i & 0x04) nibbleTable[i] |= 0x00000f00;
        if (i & 0x08) nibbleTable[i] |= 0x0000f000;
        if (i & 0x10) nibbleTable[i] |= 0x000f0000;
        if (i & 0x20) nibbleTable[i] |= 0x00f00000;
        if (i & 0x40) nibbleTable[i] |= 0x0f000000;
        if (i & 0x80) nibbleTable[i] |= 0xf0000000;
    }
    for (j = 0; j < 128; j++) {
        char *next;
        chunkPtr = chunk;
        next = dst + 64;
        for (k = 15; k >= 0; k--) {
            *chunkPtr++ = nibbleTable[*src++];
        }
        F6df9730c_FUN_00282B50(dst, chunk, 64);
        dst = next;
        F6df9730c_FUN_00282B50(dst, chunk, 64);
        dst += 64;
        F6df9730c_FUN_00282B50(dst, chunk, 64);
        dst += 64;
        F6df9730c_FUN_00282B50(dst, chunk, 64);
        dst += 64;
    }
}

/* localized row40 textID10 firstpercent selector b formats signedmappedword80 with original decimalformatter; other selector formats original error string, preserve prefix/tail */
void text_format_localized_amount(int index, unsigned char *output)
{
    unsigned char temporary[80];
    const unsigned char *source = GetLocalizedString(g_format_root.rows[index].text_id);
    unsigned char *p = temporary;
    if (!source)
        return;
    while (*source && *source != '%')
        *output++ = *source++;
    if (!*source) {
        *output = *source;
        return;
    }
    ++source;
    if (*source == 'b') {
        int key = g_format_root.rows[index].mapped_key;
        WeaponRow *record = (WeaponRow *)&g_weapon_l00_table[g_item_slot_to_record[key]].is_weapon;
        sprintf((char *)temporary, g_str_amount_format, record->price);
    } else {
        sprintf((char *)temporary, g_str_amount_plain);
    }
    ++source;
    while (*p)
        *output++ = *p++;
    while (*source)
        *output++ = *source++;
    *output = 0;
}

extern int g_map_band_offsets[];
extern void *g_map_band_colours[];
extern float g_map_marker_table[];

/* Copies the colour entries of one band of the resident table.
   The two base addresses are taken in the retail's order - the source
   table's first - and the two pointers in the retail's order, the
   destination's first: that is what puts the two lui/addiu pairs and the
   two argument registers where the retail has them. */
void map_copy_band_colours(void)
{
    int band = g_current_map_index_small;
    int first;
    int last;
    float *colours;
    void **table;
    float *dst;
    void **src;

    if ((unsigned)band >= 0x13)
        return;
    first = g_map_band_offsets[band];
    last = g_map_band_offsets[band + 1];
    if (first >= last)
        return;
    table = g_map_band_colours;
    colours = g_map_marker_table;
    dst = &colours[first * 4];
    src = &table[first];
    first = last - first;
    do {
        float *entry = (float *)src[0];
        if (entry != 0) {
            dst[0] = entry[4];
            dst[1] = entry[5];
            dst[2] = entry[0x3E];
        }
        dst += 4;
        src += 1;
    } while (--first != 0);
}

/* Does nothing. */
void map_empty_stub(void)
{
}

typedef struct {
    char reserved00[0x10];
    int field10;
    char reserved14[0x150];
    int field164;
    int field168;
    char reserved16c[0x10];
    int field17c;
} SharedState;
extern int g_save_menu_screen[] __attribute__((sda));

extern unsigned int g_save_menu_flags[] __attribute__((sda));
extern int g_map_state_flag __attribute__((sda));
extern int g_map_state_timer __attribute__((sda));
extern void (*g_map_state_handlers[])(void);
/* Runs the current state's update function once per frame and counts how long the state has lasted; flag bits can first switch to state 20 or 21. */
void map_update_state_machine(void)
{
    int prevState;
    int flags;
    if (g_memcard_state.error != 0 ||
        g_memcard_state.card[0].result != 0 || g_memcard_state.card[0].outdated_parts > 0)
        g_map_state_flag = 1;
    flags = *(int *)g_save_menu_flags;
    prevState = g_save_menu_screen[0];
    if (flags & 0x80) {
        g_save_menu_screen[0] = 21;
        *(int *)g_save_menu_flags = (flags & ~0x80) | 0x40;
    }
    flags = *(int *)g_save_menu_flags;
    if (flags & 0x100) {
        g_save_menu_screen[0] = 20;
        *(int *)g_save_menu_flags = (flags & ~0x100) | 0x40;
    }
    g_map_state_handlers[g_save_menu_screen[0]]();
    g_map_state_timer++;
    if (g_save_menu_screen[0] != prevState)
        g_map_state_timer = 0;
}

/* Goes back to the default state 3 and clears the shared state fields. */
void map_reset_state(void) {
    g_save_menu_screen[0] = 3;
    g_memcard_state.save_requests = 0;
    g_memcard_state.card[0].result = 0;
}

/* Resolve pending state requests after clearing the two transient flag bits. */
void map_resolve_state_requests(void)
{
    int flags = g_save_menu_flags[0];
    int cleared = flags & ~4;
    int kept_flags = cleared & ~2;
    int new_flags, new_screen;

    g_save_menu_flags[0] = kept_flags;
    if (g_memcard_state.save_requests == 0) {
        g_save_menu_screen[0] = 3;
        return;
    }
    if ((flags & 0x80) || g_memcard_state.error != 0) {
        int other_flags = kept_flags & ~0x80;
        g_save_menu_screen[0] = 21;
        g_save_menu_flags[0] = other_flags | 0x40;
        return;
    }
    if (flags & 0x100) {
        int card_flags = (kept_flags ^ 0x100) | 0x40;
        g_save_menu_screen[0] = 20;
        g_save_menu_flags[0] = card_flags;
        return;
    }
    if (g_memcard_state.card[0].result != 0) {
        g_memcard_state.save_requests = 0;
        if (g_menu_panel_active[0] != 0 || g_menu_panel_flag[0] != 0) {
            g_save_menu_screen[0] = 3;
            return;
        }
        new_flags = kept_flags | 1;
        new_screen = 2;
    } else if (flags & 0x200) {
        new_flags = kept_flags ^ 0x200;
        new_screen = 25;
    } else {
        return;
    }
    g_save_menu_flags[0] = new_flags;
    g_save_menu_screen[0] = new_screen;
}

extern unsigned int g_save_menu_flags[] __attribute__((sda));
extern int g_save_menu_screen[] __attribute__((sda));

/* Goes to state 3 when bit 0 of the flags is clear. */
void map_return_to_default_state(void) {
    if (((g_save_menu_flags[0] ^ 1) & 1) != 0)
        g_save_menu_screen[0] = 3;
}

/* Enters state 4 and sets two shared fields to -1. */
void map_set_alt_state(void) {
    g_memcard_state.job = CARD_NO_JOB;
    g_save_menu_screen[0] = 4;
    g_memcard_state.job_card = -1;
}
