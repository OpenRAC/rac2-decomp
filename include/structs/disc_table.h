#ifndef STRUCTS_DISC_TABLE_H
#define STRUCTS_DISC_TABLE_H

#include "common.h"

/*
 * Where every file is on the disc. load_disc_table reads it from sectors 1001 to 1011 when the game
 * starts, load_level_disc_table replaces the three tables of the level when a level starts.
 *
 * The table is made of parts. Each part begins with its own size in bytes and the sector where its
 * files start; a DiscFile counts from there. A sector is 0x800 bytes.
 */

typedef struct DiscFile {
    /* 0x0 */ s32 sector; /* from the base of its part */
    /* 0x4 */ s32 size; /* in sectors */
} DiscFile;

/* The files of one scene: the voices, then the pieces that are read one after the other. */
typedef struct DiscScene {
    /* 0x00 */ s32 voice[6][2]; /* for each language, one sound for each ear; 0: none */
    /* 0x30 */ s32 chunks[71]; /* where each piece starts; it ends where the next one starts */
} DiscScene;

/* A model that is loaded when the hero takes it in the hand. */
typedef struct DiscHeldItem {
    /* 0x00 */ s32 oclass; /* of the moby */
    /* 0x04 */ DiscFile model;
    /* 0x0C */ DiscFile sound; /* size 0: none */
} DiscHeldItem;

typedef struct DiscSkin {
    /* 0x0 */ DiscFile model;
    /* 0x8 */ DiscFile textures;
} DiscSkin;

/* Where the three tables of a level are; these sectors count from the start of the disc. */
typedef struct DiscLevel {
    /* 0x00 */ DiscFile files;
    /* 0x08 */ DiscFile sounds;
    /* 0x10 */ DiscFile scenes;
} DiscLevel;

typedef struct DiscTable {
    /* 0x0000 */ s32 movies_size;
    /* 0x0004 */ s32 movies_base;
    /* 0x0008 */ DiscFile movies[100]; /* two for each scene, the second one is the movie */

    /* 0x0328 */ s32 misc_size;
    /* 0x032C */ s32 misc_base;
    /* 0x0330 */ DiscFile font; /* the texture that tex_load_pif_from_disc_table loads (assumed to be a font) */
    /* 0x0338 */ DiscFile iop_modules; /* the programs of the second processor, packed */
    /* 0x0340 */ DiscFile new_game; /* the saved game that a new game starts with */
    /* 0x0348 */ DiscFile level_common; /* read for every level (LoadLevelChunkFromDisc) */
    /* 0x0350 */ DiscFile boot; /* what the title screen needs, packed */
    /* 0x0358 */ DiscFile misc_unused[2];

    /* 0x0368 */ s32 menu_size;
    /* 0x036C */ s32 menu_base;
    /* 0x0370 */ DiscFile menu_files[332];
    /* 0x0DD0 */ DiscFile menu_pictures_1[5]; /* for each page of the menu, one for each half of the screen (assumed) */
    /* 0x0DF8 */ DiscFile menu_pictures_2[5];
    /* 0x0E20 */ DiscFile menu_files_1[218];
    /* 0x14F0 */ DiscFile maps[28]; /* one for each level */
    /* 0x15D0 */ DiscFile full_maps[28]; /* with the Mapper: the secrets too */
    /* 0x16B0 */ DiscFile help_log_pictures;
    /* 0x16B8 */ DiscFile menu_images;
    /* 0x16C0 */ DiscFile menu_files_2[163];

    /* 0x1BD8 */ s32 bonus_size;
    /* 0x1BDC */ s32 bonus_base;
    /* 0x1BE0 */ DiscFile bonus_files[183];
    /* 0x2198 */ DiscFile slides_text; /* read first by seq_update_disc_player */
    /* 0x21A0 */ DiscFile slides[20]; /* the pictures that it shows one after the other */
    /* 0x2240 */ DiscFile bonus_files_2[124];

    /* 0x2620 */ s32 speech_size;
    /* 0x2624 */ s32 speech_base;
    /* 0x2628 */ s32 speech[254]; /* sounds 1000 and up: one for each language, so an id counts in fives (assumed) */
    /* 0x2A20 */ s32 help_speech[5][256]; /* sounds 6000 and up, for each language; 0: none */

    /* 0x3E20 */ s32 scene_size;
    /* 0x3E24 */ s32 scene_base;
    /* 0x3E28 */ DiscFile scene_files[6];
    /* 0x3E58 */ DiscFile transitions[4]; /* what the flight between two levels shows */
    /* 0x3E78 */ DiscScene scenes[8]; /* sounds 4000 and up are the voices */
    /* 0x48D8 */ DiscFile hud_looks[23]; /* load_disc_table_entry_for_draw */
    /* 0x4990 */ DiscFile scene_music[53]; /* sounds 5000 and up */

    /* 0x4B38 */ s32 held_size;
    /* 0x4B3C */ s32 held_base;
    /* 0x4B40 */ DiscHeldItem held_items[48];

    /* 0x4F00 */ s32 skins_size;
    /* 0x4F04 */ s32 skins_base;
    /* 0x4F08 */ DiscSkin armor[9]; /* the hero with each armor, and the looks of the cheats */
    /* 0x4F98 */ DiscSkin wrenches[6]; /* one for each level of the wrench */

    /* 0x4FF8 */ DiscLevel levels[28];

    /* The tables of the level that is loaded. */
    /* 0x5298 */ s32 level_size;
    /* 0x529C */ s32 level_base;
    /* 0x52A0 */ DiscFile level_file_0;
    /* 0x52A8 */ DiscFile level_core; /* loaded to the top of the memory */
    /* 0x52B0 */ DiscFile level_first_bank; /* sounds */
    /* 0x52B8 */ DiscFile level_gameplay; /* where everything stands, packed; read again after a death */
    /* 0x52C0 */ DiscFile level_file_4;
    /* 0x52C8 */ DiscFile level_chunks[3]; /* the ground, when a level has more than one */
    /* 0x52E0 */ DiscFile level_banks[3]; /* the sounds of each chunk */

    /* 0x52F8 */ s32 level_sound_size;
    /* 0x52FC */ s32 level_sound_base;
    /* 0x5300 */ DiscFile level_sounds[514]; /* music; also sounds 2000 (one for each language) and 3000 and up */

    /* 0x6310 */ s32 level_scene_size;
    /* 0x6314 */ s32 level_scene_base;
    /* 0x6318 */ DiscScene level_scenes[15]; /* sounds 0 and up are the voices */
} DiscTable; /* 0x768C bytes */

#endif
