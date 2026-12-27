#ifndef STRUCTS_WATER_POOL_H
#define STRUCTS_WATER_POOL_H

#include "common.h"

struct Moby;

/* From rac1-decomp (include/structs/water_pool.h, GPL-3.0): only what the code here uses. */

#define POOL_NO_NEIGHBOR 255 /* in PoolTile.neighbor */
#define POOL_TILE_POINTS 16 /* points along each side of a tile */

/* PoolTile.height: behind its own 16 rows a tile keeps copies of the points of its neighbours that touch it. */
enum PoolEdgeRow {
    POOL_EDGE_ROW_BEFORE = 16,
    POOL_EDGE_COLUMN_BEFORE = 17,
    POOL_EDGE_ROW_AFTER = 18,
    POOL_EDGE_COLUMN_AFTER = 19,
    POOL_EDGE_ROW_AFTER_2 = 20,
    POOL_EDGE_COLUMN_AFTER_2 = 21,
    POOL_EDGE_CORNERS = 22,
    POOL_ROWS = 23
};

/* One square of a pool with waves (level_pool_draw_tiles). */
typedef struct PoolTile {
    f32 x, y; /* 0x00 */
    f32 z; /* 0x08 */
    u8 neighbor[8]; /* 0x0C numbers of the tiles next to it, POOL_NO_NEIGHBOR none */
    u32 texture; /* 0x14 */
    u32 second_texture; /* 0x18 drawn over it */
    u8 second_alpha; /* 0x1C 128 is all of it */
    u8 alpha; /* 0x1D */
    u16 blocks; /* 0x1E which blocks of 4 by 4 points are there, one bit for each; 0: the tile is not there */
    f32 scroll[2]; /* 0x20 of the textures, 0 to 1 */
    f32 scroll_speed[2]; /* 0x28 per frame */
    f32 wobble_angle[2]; /* 0x30 of each texture */
    f32 wobble_speed[2]; /* 0x38 */
    f32 wobble; /* 0x40 how far it moves the textures */
    u32 flat_edges; /* 0x44 POOL_FLAT_* */
    u32 is_frozen; /* 0x48 */
    f32 change_part; /* 0x4C 0 to 1 while it freezes or thaws */
    f32 height[3][POOL_ROWS][POOL_TILE_POINTS]; /* 0x50 how high the water stands: in this step, in the last one, and
                                                    between the two for the picture */
} PoolTile;

/* A model of a water class. It has two copies in WaterBody.model_words. */
typedef struct WaterModel {
    s32 oclass;
    s32 offsets[2]; /* 0 the water, 1 the ice */
    s32 size; /* words of one copy */
} WaterModel;

/* All the water of a level, as its update function gives it to the shared water code (water_init_object). */
typedef struct WaterBody {
    /* 0x00 */ s32 tile_total; /* tiles of the level */
    /* 0x04 */ s32 tile_end; /* the tiles of this object go from WaterControl.first_tile to here */
    /* 0x08 */ PoolTile *tiles;
    /* 0x0C */ s32 (*tile_places)[4]; /* where each tile is */
    /* 0x10 */ u16 *tile_blocks; /* PoolTile.blocks of each tile */
    /* 0x14 */ s32 *tile_counts; /* tiles of each group (WaterControl.tile_group) */
    /* 0x18 */ s32 *model_words;
    /* 0x1C */ WaterModel *models;
    /* 0x20 */ s32 *model_count;
    /* 0x24 */ s32 *model_words_used;
    /* 0x28 */ struct Moby *moby;
    /* 0x2C */ void *draw;
    /* 0x30 */ void *add_draw_callback;
} WaterBody;

/* The first part of the private data (Moby.pvars) of all water objects. The Thermanator freezes them. */
typedef struct WaterControl {
    /* 0x00 */ f32 high_z; /* the water goes up and down between the two */
    /* 0x04 */ f32 low_z;
    /* 0x08 */ f32 wave_angle;
    /* 0x0C */ f32 wave_speed;
    /* 0x10 */ s32 first_tile; /* -1: it has no tiles */
    /* 0x14 */ u8 is_frozen;
    /* 0x15 */ u8 shots_to_freeze;
    /* 0x16 */ s16 freeze_timer;
    /* 0x18 */ s32 tile_group;
    /* 0x1C */ s32 model;
    /* 0x20 */ s32 path; /* over this area it is the water of the hero, -1: none */
} WaterControl;

#endif /* STRUCTS_WATER_POOL_H */
