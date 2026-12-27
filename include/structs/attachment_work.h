#ifndef STRUCTS_ATTACHMENT_WORK_H
#define STRUCTS_ATTACHMENT_WORK_H

#include "common.h"
#include "structs/vector.h"

/* Work space for the two guns that Ratchet holds. */

typedef struct {
    Vec4 basis[2];
    Vec4 motion[2];
    int timers[2];
    char *objects[2];
} AttachmentWork;

#endif
