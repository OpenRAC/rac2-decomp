#ifndef STRUCTS_LEVEL_MEMORY_H
#define STRUCTS_LEVEL_MEMORY_H
#include "common.h"

struct AnimSeq;

struct MobyClass;

/*
 * Where everything is in the memory (g_level_memory). InitMemSlots sets the first seven and those from `end` on; the
 * loader of a level sets the rest, in the order in which it fills the memory.
 */
typedef struct LevelMemory {
    /* 0x00 */ s32 ram_start;
    /* 0x04 */ s32 program;            /* 1 MB; also the size of `work` */
    /* 0x08 */ s32 start;              /* behind the program */
    /* 0x0C */ s32 draw_lists[2];      /* one is drawn while the other is filled */
    /* 0x14 */ s32 work;               /* 1 MB for things that are needed for a short time, such as the splash screens */
    /* 0x18 */ s32 assets;             /* the core file of the level, unpacked; the next ones are in it */
    /* 0x1C */ s32 tfrags;
    /* 0x20 */ s32 occlusion;
    /* 0x24 */ s32 sky;
    /* 0x28 */ s32 collision;
    /* 0x2C */ s32 textures;
    /* 0x30 */ s32 particle_textures;
    /* 0x34 */ s32 effect_textures;
    /* 0x38 */ struct MobyClass *moby_classes;
    /* 0x3C */ s32 tie_classes;
    /* 0x40 */ s32 shrub_classes;
    /* 0x44 */ struct AnimSeq *hero_sequences;
    /* 0x48 */ s32 assets_end;         /* what LoadLevelData makes from the level file starts here */
    /* 0x4C */ s32 help_texts;
    /* 0x50 */ s32 ties;
    /* 0x54 */ s32 shrubs;
    /* 0x58 */ s32 mobys;
    /* 0x5C */ s32 moby_vars;
    /* 0x60 */ s32 moby_groups;        /* then the paths, rails and shapes */
    /* 0x64 */ s32 particles;
    /* 0x68 */ s32 end;                /* of everything that the level uses */
    /* 0x6C */ s32 classes;            /* from here to the top: classes that are not in the core file */
    /* 0x70 */ struct MobyClass *ship_class;
    /* 0x74 */ s32 wrench_class;
    /* 0x78 */ s32 armor_class;        /* the class of the hero */
    /* 0x7C */ s32 unk_7C;             /* 400 KB */
    /* 0x80 */ s32 ui;                 /* 256 KB, for the menus (ui_init) */
    /* 0x84 */ s32 ui_end;
    /* 0x88 */ s32 stack;
    /* 0x8C */ s32 debug[4];           /* past the memory of a normal PS2 */
} LevelMemory;

#endif /* STRUCTS_LEVEL_MEMORY_H */
