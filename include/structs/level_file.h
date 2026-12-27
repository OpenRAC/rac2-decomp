#ifndef STRUCTS_LEVEL_FILE_H
#define STRUCTS_LEVEL_FILE_H

#include "common.h"

/*
 * The index of the core file, which has what a level is made of: textures, models, collision and the sky. An offset is
 * from the start of the index when it goes to one of its lists, and from the start of the unpacked data
 * (LevelMemory.assets) when the comment says "data". It is RAC1's LevelIndex with other parts from 0x80 on.
 */
typedef struct LevelIndex {
    /* 0x00 */ s32 image_count;            /* pictures that stay in the memory of the GS */
    /* 0x04 */ s32 images;
    /* 0x08 */ s32 tfrags;                 /* data */
    /* 0x0C */ s32 occlusion;              /* data; 0: none */
    /* 0x10 */ s32 sky;                    /* data; 0: none */
    /* 0x14 */ s32 collision;              /* data */
    /* 0x18 */ s32 moby_class_count;
    /* 0x1C */ s32 moby_classes;           /* LevelClassRow */
    /* 0x20 */ s32 tie_class_count;
    /* 0x24 */ s32 tie_classes;            /* LevelClassRow */
    /* 0x28 */ s32 shrub_class_count;
    /* 0x2C */ s32 shrub_classes;          /* LevelShrubClassRow */
    /* 0x30 */ s32 tfrag_texture_count;
    /* 0x34 */ s32 tfrag_textures;         /* LevelTextureRow, as the next three */
    /* 0x38 */ s32 moby_texture_count;
    /* 0x3C */ s32 moby_textures;
    /* 0x40 */ s32 tie_texture_count;
    /* 0x44 */ s32 tie_textures;
    /* 0x48 */ s32 shrub_texture_count;
    /* 0x4C */ s32 shrub_textures;
    /* 0x50 */ s32 particle_texture_count;
    /* 0x54 */ s32 particle_textures;
    /* 0x58 */ s32 effect_texture_count;
    /* 0x5C */ s32 effect_textures;
    /* 0x60 */ s32 texture_data;           /* data: the pixels of the LevelTextureRows */
    /* 0x64 */ s32 particle_texture_data;  /* data */
    /* 0x68 */ s32 effect_texture_data;    /* data */
    /* 0x6C */ s32 particle_definitions;
    /* 0x70 */ s32 sounds;                 /* SoundListRow */
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 hero_sequences;         /* an offset in the data for each animation of the hero; 0: none */
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 item_texture;           /* the row in moby_textures for the texture of a held item */
    /* 0x84 */ s32 palette_count;          /* 32 bit pictures, behind the images */
    /* 0x88 */ s32 packed_size;            /* of the data; not read */
    /* 0x8C */ s32 unpacked_size;          /* not read */
    /* 0x90 */ s32 mirror_image;           /* places in the memory of the GS, as those below */
    /* 0x94 */ s32 mirror_palette;
    /* 0x98 */ s32 mirror_2_image;
    /* 0x9C */ s32 mirror_2_palette;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 height_map;             /* data; 0: none */
    /* 0xA8 */ s32 occlusion_octants;      /* data; 0: none */
    /* 0xAC */ s32 resident_classes;       /* u16 numbers of moby classes, below 0 at the end */
    /* 0xB0 */ s32 occlusion_directions;   /* data; 0: none */
} LevelIndex;

/* Where a class of mobys or ties is. */
typedef struct LevelClassRow {
    /* 0x00 */ s32 data;                   /* 0: there is only its number */
    /* 0x04 */ s32 class_id;
    /* 0x08 */ s32 in_item_place;          /* 1: its texture goes where that of a held item goes (assumed) */
    /* 0x0C */ s32 pad_0C;
    /* 0x10 */ u8 textures[16];            /* which texture of the level each of its textures is */
} LevelClassRow;

typedef struct LevelShrubClassRow {
    /* 0x00 */ s32 data;
    /* 0x04 */ s32 class_id;
    /* 0x08 */ s32 pad_08[2];
    /* 0x10 */ u8 textures[16];
    /* 0x20 */ u8 flat_picture[16];        /* for RegisterShrubRenderClass */
} LevelShrubClassRow;

typedef struct LevelTextureRow {
    /* 0x00 */ s32 pixels;                 /* from LevelIndex.texture_data on */
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s32 pad_08[2];
} LevelTextureRow;

/* The list at LevelIndex.sounds: a row for the sounds of the level itself, one for the numbers that they stand for, then
   one for each moby class. */
typedef struct SoundListRow {
    /* 0x00 */ s16 offset;                 /* from the first row on */
    /* 0x02 */ s16 count;
} SoundListRow;

/*
 * The file with everything that is placed in a level, as LoadLevelData reads it: a table with the offset of each part, 0
 * for none, then the parts. A part mostly starts with a count and 12 bytes more (PART_HEAD_SIZE). It is RAC1's gameplay
 * file with four parts more. The parts that LoadLevelData does not read have their names from RAC1's order.
 */
typedef struct LevelFile {
    /* 0x00 */ s32 settings;              /* background, fog, death height, the place of the ship */
    /* 0x04 */ s32 directional_lights;
    /* 0x08 */ s32 cameras;
    /* 0x0C */ s32 sound_boxes;           /* sounds that belong to places */
    /* 0x10 */ s32 help_texts[8];         /* by language */
    /* 0x30 */ s32 tie_classes;           /* a count and the numbers of the classes; not read */
    /* 0x34 */ s32 ties;                  /* LevelTieRecord */
    /* 0x38 */ s32 tie_groups;            /* lists of ties that belong together */
    /* 0x3C */ s32 shrub_classes;         /* not read */
    /* 0x40 */ s32 shrubs;                /* LevelShrubRecord */
    /* 0x44 */ s32 shrub_groups;
    /* 0x48 */ s32 moby_classes;          /* not read */
    /* 0x4C */ s32 mobys;
    /* 0x50 */ s32 moby_groups;
    /* 0x54 */ s32 shared_vars;           /* data that the variables of several mobys point to */
    /* 0x58 */ s32 moby_links;            /* VarFixup: variables that hold the number of a moby */
    /* 0x5C */ s32 var_table;             /* VarPart: the variables of each moby, camera and sound box, in var_data */
    /* 0x60 */ s32 var_data;
    /* 0x64 */ s32 var_pointers;          /* VarFixup: variables that hold an offset from the first of them */
    /* 0x68 */ s32 cuboids;
    /* 0x6C */ s32 spheres;
    /* 0x70 */ s32 cylinders;
    /* 0x74 */ s32 clip_volumes;
    /* 0x78 */ s32 paths;
    /* 0x7C */ s32 rails;                 /* to grind on */
    /* 0x80 */ s32 circle_zones;          /* 0x800 bytes with where the zones of each cell are, then the zones */
    /* 0x84 */ s32 environment_zones;
    /* 0x88 */ s32 camera_collision_grid;
    /* 0x8C */ s32 environment_samples;
    /* 0x90 */ s32 occlusion;             /* what can be seen from where */
    /* 0x94 */ s32 tie_colors;            /* the light on each corner of a tie, worked out beforehand */
    /* 0x98 */ s32 areas;                 /* parts of the level, with the lists of what is in them */
} LevelFile;

#define PART_HEAD_SIZE 16

/* How a tie and a shrub are in the file. After a tie comes a row with its directional lights, after a shrub two rows with
   its colour and its lights. */
typedef struct LevelTieRecord {
    /* 0x00 */ s32 class_id;
    /* 0x04 */ s32 draw_distance;
    /* 0x08 */ s32 pad_08;
    /* 0x0C */ s32 occlusion;
    /* 0x10 */ f32 matrix[4][4];
} LevelTieRecord;

typedef struct LevelShrubRecord {
    /* 0x00 */ s32 class_id;
    /* 0x04 */ f32 draw_distance;
    /* 0x08 */ s32 pad_08[2];
    /* 0x10 */ f32 matrix[4][4];
} LevelShrubRecord;

/* A row of the var_table: where in var_data, or later in the memory, and how large. */
typedef struct VarPart {
    s32 offset;
    s32 size;
} VarPart;

/* An entry of a fixup list. The list ends with one whose row is below 0. */
typedef struct VarFixup {
    s32 row;    /* in the var_table */
    s32 offset; /* of the variable */
} VarFixup;

/* When a moby of the level file is there. 0: always. */
enum MobySpawnFlags {
    MOBY_SPAWN_UNTIL_MISSION = 0x1, /* until its mission is done */
    MOBY_SPAWN_AFTER_MISSION = 0x2, /* once its mission is done, with other bolts */
    MOBY_SPAWN_UNTIL_KILLED = 0x4,  /* gone for good once it is killed */
    MOBY_SPAWN_ONCE_A_VISIT = 0x8   /* not again until the hero comes back to the level */
};

#endif /* STRUCTS_LEVEL_FILE_H */
