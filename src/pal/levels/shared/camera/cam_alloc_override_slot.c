#include "common.h"
#include "globals/cam_override_slots.h"
extern CamOverrideSlots g_cam_override_slots_l16[];

/* Finds a free camera override slot, fills it with starting values and returns it, or returns 0 if all are used. */
CamOverrideSlots *cam_alloc_override_slot_pal(int kind)
{
    CamOverrideSlots *slot = g_cam_override_slots_l16;
    int i;

    for (i = 0; i < 32; i++) {
        if (slot->active == 0) {
            slot->unk_000 = -1.0f;
            slot->unk_004 = -1.0f;
            slot->unk_008 = -1.0f;
            slot->unk_00C = -1.0f;
            slot->unk_010 = -1.0f;
            slot->unk_014 = -1.0f;
            slot->kind = kind;
            slot->unk_034 = 6;
            slot->unk_032 = 100;
            slot->active = 1;
            slot->unk_038 = -1;
            slot->unk_018 = 0;
            slot->unk_019 = 0;
            slot->unk_01A = 0;
            slot->unk_01E = 0;
            slot->unk_01F = 0;
            slot->unk_03C = 0;
            slot->unk_030 = 0;
            return slot;
        }
        slot++;
    }
    return 0;
}
