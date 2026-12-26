#ifndef GLOBALS_MOBY_DEFINITION_ENTRY_H
#define GLOBALS_MOBY_DEFINITION_ENTRY_H
#include "common.h"

/* One entry of g_moby_definition_table: indexed by moby index. */
typedef struct MobyDefinitionEntry {
    /* 0x000 */ u8 pad_000[0x1C];
    /* 0x01C */ char *definition;
} MobyDefinitionEntry;

#endif
