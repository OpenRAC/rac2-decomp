#include "include_asm.h"
#include "names.h"

typedef struct {
    char reserved[0x28];
    int active;
} ActiveData;
typedef struct {
    char reserved[0x68];
    ActiveData *data;
} ActiveRoot;
extern ActiveRoot *g_active_root_object __attribute__((sda));

/* Turns on the active flag in the data of the global root object, if there is one. */
void object_set_root_data_active(void) {
    if (g_active_root_object != 0) g_active_root_object->data->active = 1;
}
