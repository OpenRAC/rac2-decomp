#include "include_asm.h"

#include "common.h"
#include "pvars/hoverbike_racer.h"
#include "structs/moby.h"
#include "structs/hero.h"
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern int ref_L04_00418A58_01;
extern int g_pad_pressed_flags[];
extern int ref_L04_00418A58_04[];
extern int ref_L04_00418A58_00 __attribute__((sda));
extern u8 *g_hoverbike_linked_moby_pool __attribute__((sda));
extern int ref_L04_00418A58_02(char *, int);
extern int ref_L04_00418A58_03(int, int, char *);
extern void ref_L04_00418A58_05(char *, char *);
extern void ref_L04_00418A58_06(char *, char *);
extern void ref_L04_00418A58_07(char *);
extern void ref_L04_00418A58_08(void);
extern void ref_L04_00418A58_09(char *, char *);
extern void ref_L04_00418A58_10(char *);
extern float ref_L04_00418A58_12(char *, char *, char *, char *, int, int);

/* Retargets the hero's entry state (clears its cached pointer record, scales both position records by a quarter), then refreshes each of the 21 linked object slots. */
void hoverbike_update_rider_entry_state_pal(Moby *obj, HoverbikeRacerVars *aux) {
    Moby *rec;
    char *e;
    int *slot;
    int i;
    int none;

    if (ref_L04_00418A58_00 != 0 && ref_L04_00418A58_01 < 10 && (g_pad_pressed_flags[0] & 0x40)) {
        aux->unk_278 = 200;
        aux->unk_650 = 200;
        if (ref_L04_00418A58_02(obj, aux->unk_714) == 0) {
            aux->unk_714 = ref_L04_00418A58_03(15, 4, obj);
        }
        ref_L04_00418A58_00 = 0;
    }
    g_hero.camera_id = 26;
    ref_L04_00418A58_04[0] = 0;
    g_hero.item_select_blocked = 1;
    g_hero.hide_hero = 1;
    FLD((char *)g_hero.moby, int, 0x98) = 0;
    g_hero.quick_drops = 1;
    obj->scale = FLD((char *)obj->pclass, float, 0x24) * 0.25f;
    rec = g_hero.moby;
    rec->scale = FLD((char *)rec->pclass, float, 0x24) * 0.25f;
    ref_L04_00418A58_05(obj, aux);
    ref_L04_00418A58_06(obj, aux);
    ref_L04_00418A58_07(obj);
    ref_L04_00418A58_08();
    ref_L04_00418A58_09(obj, aux);
    if (obj->state == 3) {
        none = -1;
        ref_L04_00418A58_10(obj);
        for (slot = (int *)((char *)aux + 0x1E4), i = 20; i >= 0; i--) {
            if (*slot != none) {
                char *entry = (char *)g_hoverbike_linked_moby_pool + (*slot << 8);
                e = FLD(entry, char *, 0x68);
                FLD(e, float, 0x11C) = ref_L04_00418A58_12(entry, aux, e + 0x120, e + 0x124, FLD(e, int, 0x160), FLD(e, int, 0x244));
            }
            slot++;
        }
    }
}
