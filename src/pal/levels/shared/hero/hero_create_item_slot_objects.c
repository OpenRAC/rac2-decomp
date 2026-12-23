#include "include_asm.h"
#include "names.h"

typedef struct {
    unsigned char pad0[0xE98];
    char *objects[2];
    int unused;
    int pending;
    unsigned char pad1[0x2290 - 0xEA8];
    int resource;
    unsigned char pad2[0x22B4 - 0x2294];
    unsigned char disabled;
    unsigned char pad3[3];
    unsigned char enabled;
    unsigned char pad4;
    unsigned char active;
    unsigned char mode;
} StateAF3D8;
typedef struct {
    char pad[44];
    int id;
    char rest[176];
} EntryAF3D8;
typedef struct {
    char first[0x600];
    char second[0x600];
} BufferAF3D8;
extern unsigned char g_item_slot_to_record[];
extern StateAF3D8 g_hero_state_target_view;
extern int g_hero_item_anim_ids[2] __attribute__((sda));
extern BufferAF3D8 g_item_matrix_buffers[];
extern char g_weapon_l00_table[];
extern int hero_slot_item_id(int);
extern char *ref_L00_002AF3D8_0(int, int);
extern void ref_L00_002AF3D8_1(int, void *, int, int, int, int);

/* Creates the objects for the two item slots if they are missing, using the current item (PAL). */
void hero_create_item_slot_objects_pal(int inhibit, int request)
{
    int id, i;

    if (g_hero_state_target_view.disabled || !g_hero_state_target_view.enabled ||
        !g_hero_state_target_view.active || inhibit || !request)
        return;

    id = ((EntryAF3D8 *)g_weapon_l00_table)[g_item_slot_to_record[hero_slot_item_id(0)]].id;
    if (id == -1)
        return;

    for (i = 0; i < 2; i++) {
        char *object;

        if (g_hero_state_target_view.objects[i])
            continue;
        if (i == 1 && g_hero_state_target_view.mode != 2)
            break;

        object = ref_L00_002AF3D8_0(g_hero_state_target_view.resource, g_hero_item_anim_ids[i]);
        g_hero_state_target_view.objects[i] = object;
        if (object) {
            g_hero_state_target_view.pending = 0;
            *(int *)(object + 8) = 0;
            *(char **)(object + 56) = g_item_matrix_buffers[i].first;
            *(char **)(object + 60) = g_item_matrix_buffers[i].second;
            ref_L00_002AF3D8_1(g_hero_state_target_view.resource, object, id, 0, 12, 1);
            *(float *)(object + 40) = 1.0f;
        }
    }
}
