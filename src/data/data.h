#ifndef DATA_H
#define DATA_H

#include "common.h"
#include "types.h"
#include "data_inc/symbols.h"   /* what the values point at, written by the build */

/* Data that tools/data_in_c.py places by itself: a section named after its address name. */
#define DATA_SECTION(label) __attribute__((section(".data." #label)))

#endif /* DATA_H */
