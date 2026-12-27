#ifndef STRUCTS_ATTACHMENT_ENTRY_H
#define STRUCTS_ATTACHMENT_ENTRY_H

#include "common.h"

/* One object that hangs on a joint of another. */

typedef struct {
    char transform[48];
    float position[4];
    void *offset;
    void *attachment;
    short index;
    unsigned char end, joint, type, copy_matrix, period, phase;
} AttachmentEntry;

#endif
