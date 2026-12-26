#ifndef GLOBALS_SKY_SHELL_DEFINITION_H
#define GLOBALS_SKY_SHELL_DEFINITION_H
#include "common.h"

/* One entry of g_sky_shell_definition: sky shell pages. */
typedef struct SkyShellDefinition {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ s16 count;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s16 npages;
    /* 0x00E */ s16 unk0_E;
    /* 0x010 */ void *pages;
    /* 0x014 */ char *unk_014;
    /* 0x018 */ char *unk_018;
    /* 0x01C */ char *unk1_C;
    /* 0x020 */ void *entries[1];
} SkyShellDefinition;

#endif
