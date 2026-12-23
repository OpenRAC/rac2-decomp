#include "common.h"

extern u8 **g_indexed_object_lists;

/* Adds an object with a value to the end of the numbered list. */
void AppendIndexedObjectRecord(void *object, int index, int value) {
    u8 **first, **second;
    int offset;

    if (!object)
        return;
    first = (u8 **)(index * 4 + (unsigned int)g_indexed_object_lists);
    offset = (*first)[4] * 8;
    *(void **)(offset + (unsigned int)*first) = object;
    *(u8 *)(offset + (unsigned int)*first + 5) = value;
    second = (u8 **)(index * 4 + (unsigned int)g_indexed_object_lists);
    *(unsigned short *)(offset + (unsigned int)(*second) + 6) = 0;
    ++(*second)[4];
}
