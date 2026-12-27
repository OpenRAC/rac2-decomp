#ifndef STRUCTS_MAP_OVERLAY_H
#define STRUCTS_MAP_OVERLAY_H

#include "common.h"

#define MAP_LEVELS 21     /* levels that have a map */
#define MAP_PICTURES 5    /* pictures that the menu keeps in memory */
#define MAP_CACHED_ROWS 8 /* rows of the mask that are unpacked */

/* A mark on the map: the player, a mission, a door (g_map_overlay_state.icons). The last one has flag 4. */
typedef struct MapIcon {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 mission; /* it is shown while this mission runs, -1: always */
    /* 0x04 */ s16 flags;
    /* 0x06 */ u16 texture_id;
    /* 0x08 */ s16 frame_index;
    /* 0x0A */ s16 text_id; /* its label, 0: none */
    /* 0x0C */ s16 item; /* whose price goes in the label */
    /* 0x0E */ s16 label_width;
    /* 0x10 */ s16 label_height;
    /* 0x12 */ s16 label_offset_x;
    /* 0x14 */ s16 label_offset_y;
    /* 0x16 */ u16 pad_16;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 angle;
    /* 0x24 */ s32 active;
} MapIcon;

/* One unpacked row of the map; the last one that was used is the first. */
typedef struct MapCachedRow {
    /* 0x0 */ s32 row; /* -1: empty */
    /* 0x4 */ s32 frame; /* when it was used */
    /* 0x8 */ u8 *pixels;
    /* 0xC */ s32 pad_C;
} MapCachedRow;

/* The map of a level: the picture of the level that runs, and the pictures of the other levels that the
   menu reads from the disc (g_map_overlay_state). */
typedef struct MapOverlay {
    /* 0x000 */ u8 *rows; /* packed rows of the picture */
    /* 0x004 */ s16 *row_offsets;
    /* 0x008 */ u8 *row_buffer; /* for cached_rows, 0x200 bytes each */
    /* 0x00C */ u8 *mask; /* a bit for each place where the player was */
    /* 0x010 */ s32 unk_010; /* only set to 1 */
    /* 0x014 */ u8 *chunks;
    /* 0x018 */ s32 z;
    /* 0x01C */ s32 grid;
    /* 0x020 */ MapIcon *icons;
    /* 0x024 */ s32 enabled;
    /* 0x028 */ s32 has_picture; /* this level has a map */
    /* 0x02C */ s32 show_markers;
    /* 0x030 */ MapCachedRow cached_rows[MAP_CACHED_ROWS];
    /* 0x0B0 */ u8 pad_0B0[0x4];
    /* 0x0B4 */ f32 zoom[MAP_LEVELS];
    /* 0x108 */ s32 offset_x[MAP_LEVELS];
    /* 0x15C */ s32 offset_y[MAP_LEVELS];
    /* 0x1B0 */ u8 circle[32][4]; /* a bit for each pixel of a circle: what is uncovered around the player */
    /* 0x230 */ s32 level; /* that the menu shows */
    /* 0x234 */ s32 loaded_level; /* that is in the memory of the GS */
    /* 0x238 */ s32 own_picture; /* of the level that runs, -1: none */
    /* 0x23C */ s32 own_is_full; /* it is the picture for the Mapper */
    /* 0x240 */ s32 own_size;
    /* 0x244 */ u8 pad_244[0x4];
    /* 0x248 */ s32 unpacked; /* memory for one picture */
    /* 0x24C */ s32 image_vram;
    /* 0x250 */ s32 clut_vram;
    /* 0x254 */ s32 texture_vram[4];
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ u64 texture[3];
    /* 0x280 */ u8 pad_280[0x8];
    /* 0x288 */ s32 pictures[MAP_PICTURES]; /* memory of each, 0: none */
    /* 0x29C */ s32 picture_ids[MAP_PICTURES]; /* the level; + 0x100 for the Mapper, + 0x1000 while it is read */
    /* 0x2B0 */ s32 reading; /* the one that is read from the disc, -1: none */
    /* 0x2B4 */ s32 picture_sizes[MAP_PICTURES];
} MapOverlay;

#endif /* STRUCTS_MAP_OVERLAY_H */
