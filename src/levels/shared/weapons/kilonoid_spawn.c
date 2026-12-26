#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_L00_003D3DE0 has a unit of its own: the four-slot table at gp+0x12C0 is a 16-byte
 * small-data object (-G16), and its three-row copy loop keeps retail's upward counter
 * only without the second loop pass (-fno-rerun-loop-opt, config/cflags.txt). */
typedef int Quad __attribute__((mode(TI)));
/* One 0xE0-byte entry of the weapon table at D_L00_00262570. */
typedef struct { char pad[0x58]; int value; char tail[0x84]; } ClassEntry;
extern char *g_kilonoid_slots[4] __attribute__((sda));
/* The hero moby pointer: resident data, not small data. */
extern unsigned char g_item_slot_to_record[];
extern ClassEntry g_weapon_l00_table[];
extern int weapon_spend_ammo(int, int);
extern int snd_play_from_class_bank(int, int, char *, int);

/* Spawn the owner's companion moby into the first free one of four slots. */
char *kilonoid_spawn(char *owner, Quad *position)
{
    Moby *moby;
    char *state;
    char *src, *dst;
    int slot = -1;
    int i, j;
    i = 0;
    do {
        char *m = g_kilonoid_slots[i];
        if (m == 0 || *(short *)(m + 0xAA) != MOBY_CLASS_KILONOID || (unsigned char)m[0x20] == 0xFE
            || (unsigned char)m[0x20] == 0xFD) {
            slot = i;
            break;
        }
        i++;
    } while (i < 4);
    if (slot < 0)
        return 0;
    if (weapon_spend_ammo(0x1F, 1) == 0) {
        snd_play_from_class_bank(6, 0, owner, MOBY_CLASS_KILONOID);
        return 0;
    }
    moby = CreateMoby(MOBY_CLASS_KILONOID);
    if (moby != 0) {
        state = moby->pvars;
        *(char **)(state + 0x34) = owner;
        moby->update_dist = 0xFF;
        *(short *)((u8 *)moby + 0x32) = 0x7F;
        moby->in_view = 1;
        *(long long *)&moby->light = *(long long *)(owner + 0x38);
        src = g_hero.moby->rot_rows;
        dst = moby->rot_rows; /* the moby's 3x4 rotation matrix takes the hero's */
        for (j = 0; j < 3; j++) {
            qcopy(dst + j * 16, src);
            src += 16;
        }
        qzero(moby->rot);
        moby->flags |= MOBY_OWN_MATRIX;
        qcopy(moby->position, position);
        moby->scale *= 0.1f;
        *(int *)(state + 0x38) = -1;
        *(int *)(state + 0x3C) = 0;
        *(int *)(state + 0x40) = ((ClassEntry *)((unsigned int)g_weapon_l00_table
                                   + g_item_slot_to_record[0x1F] * sizeof(ClassEntry)))->value;
        *(short *)(state + 0x44) = 1;
        g_kilonoid_slots[slot] = moby;
        *(int *)(state + 0x38) = slot;
        moby->state = 0;
    }
    return moby;
}
