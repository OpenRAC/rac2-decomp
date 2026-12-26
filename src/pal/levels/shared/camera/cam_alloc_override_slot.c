#include "common.h"
#include "globals/cam_override_slots.h"
extern CamOverrideSlots g_cam_l16_override_slots[];

/* Finds a free camera override slot, fills it with starting values and returns it, or returns 0 if all are used. */
CamOverrideSlots *cam_alloc_override_slot_pal(int kind)
{
    CamOverrideSlots *p = g_cam_l16_override_slots;
    int i;

    for (i = 0; i < 32; i++) {
        if (p->unk_01D == 0) {
            p->unk_000 = -1.0f;
            p->unk_004 = -1.0f;
            p->unk_008 = -1.0f;
            p->unk_00C = -1.0f;
            p->unk_010 = -1.0f;
            p->unk_014 = -1.0f;
            p->unk_01C = kind;
            p->unk_034 = 6;
            p->unk_032 = 100;
            p->unk_01D = 1;
            p->unk_038 = -1;
            p->unk_018 = 0;
            p->unk_019 = 0;
            p->unk_01A = 0;
            p->unk_01E = 0;
            p->unk_01F = 0;
            p->unk_03C = 0;
            p->unk_030 = 0;
            return p;
        }
        p++;
    }
    return 0;
}
