#include "common.h"
#include "structs/moby.h"
typedef struct { unsigned int unknown; int data_offset, length, extra; } PackedHeaderCountView;
extern int gfx_get_packed_header_block_count(const PackedHeaderCountView *);
extern void water_select_table_slot(void *, int, int);
extern void STUB_printf(void *, ...);
extern void raise_kernel_trap(void);
extern char g_str_water_header_msg[], g_str_water_header_fmt[], g_str_water_header_register[];
extern char g_str_water_header_count_fmt[], g_str_water_header_register_b[], g_str_water_header_size_fmt[];
extern void water_set_tag_bits(void *, int);
typedef struct { int id; int offsets[2]; int size; } WaterHeaderSlot;
/* Register a model header and initialize both alternating water buffers. */
int water_register_model_header(Moby *obj, int *count, int *used, WaterHeaderSlot *slots, int *buffer) {
    char *state = obj->pvars;
    int i = 0, size, twice, n;
    int *src, *dst, *dst2;
    for (; i < *count; i++) {
        if (slots[i].id == obj->oclass) {
            *(int *)((u8 *)state + 0x1C) = i;
            *(char **)&obj->collision = (char *)(buffer + slots[i].offsets[*(unsigned char *)((u8 *)state + 0x14) & 1]);
            return i;
        }
    }
    if (!(char *)obj->collision) {
        STUB_printf(g_str_water_header_msg);
        STUB_printf(g_str_water_header_fmt, obj->uid, obj->oclass);
        raise_kernel_trap();
    }
    if (*count >= 6) {
        STUB_printf(g_str_water_header_register);
        STUB_printf(g_str_water_header_fmt, obj->uid, obj->oclass);
        STUB_printf(g_str_water_header_count_fmt, *count, *used, 0x2000);
        raise_kernel_trap();
    }
    i = *count;
    *(int *)((u8 *)state + 0x1C) = i;
    size = gfx_get_packed_header_block_count((PackedHeaderCountView *)(char *)obj->collision);
    twice = size * 2;
    if (*used + twice > 0x2000) {
        STUB_printf(g_str_water_header_register_b);
        STUB_printf(g_str_water_header_size_fmt, obj->uid, obj->oclass, size);
        STUB_printf(g_str_water_header_count_fmt, *count, *used, 0x2000);
        raise_kernel_trap();
    }
    slots[i].id = obj->oclass;
    slots[i].offsets[0] = *used;
    slots[i].offsets[1] = *used + size;
    slots[i].size = size;
    ++*count;
    *used += twice;
    src = (int *)(char *)obj->collision;
    dst = buffer + slots[i].offsets[0];
    dst2 = buffer + slots[i].offsets[1];
    for (n = 0; n < size; n++) {
        *dst++ = *src;
        *dst2++ = *src++;
    }
    *(char **)&obj->collision = (char *)(buffer + slots[i].offsets[0]);
    water_set_tag_bits(obj, 0);
    *(char **)&obj->collision = (char *)(buffer + slots[i].offsets[1]);
    water_set_tag_bits(obj, 7);
    water_select_table_slot(obj, (int)slots, (int)buffer);
    return i;
}
