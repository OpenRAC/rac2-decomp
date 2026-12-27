#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/hero.h"
#include "game/audio.h"

/* kilonoid_spawn has a unit of its own: the four-slot table at gp+0x12C0 is a 16-byte
 * small-data object (-G16), and its three-row copy loop keeps retail's upward counter
 * only without the second loop pass (-fno-rerun-loop-opt, config/cflags.txt). */
extern char *g_kilonoid_slots[4] __attribute__((sda));
/* The hero moby pointer: resident data, not small data. */

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 *owner;
    /* 0x38 */ s32 slot;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s16 unk_44;
} KilonoidSpawnVars;

/* Spawn the owner's companion moby into the first free one of four slots. */
char *kilonoid_spawn(Moby *owner, VecQuad *position)
{
    Moby *moby;
    KilonoidSpawnVars *state;
    char *src, *dst;
    int slot = -1;
    int i, j;
    i = 0;
    do {
        Moby *m = g_kilonoid_slots[i];
        if (m == 0 || m->oclass != MOBY_CLASS_KILONOID || (unsigned char)m->state == MOBY_FREE
            || (unsigned char)m->state == MOBY_DELETED) {
            slot = i;
            break;
        }
        i++;
    } while (i < 4);
    if (slot < 0)
        return 0;
    if (weapon_spend_ammo(ITEM_SYNTHENOID, 1) == 0) {
        snd_play_from_class_bank(6, 0, owner, MOBY_CLASS_KILONOID);
        return 0;
    }
    moby = CreateMoby(MOBY_CLASS_KILONOID);
    if (moby != 0) {
        state = moby->pvars;
        state->owner = owner;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x7F;
        moby->in_view = 1;
        moby->light = owner->light;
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
        state->slot = -1;
        state->unk_3C = 0;
        state->unk_40 = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_SYNTHENOID]])->unk_58;
        state->unk_44 = 1;
        g_kilonoid_slots[slot] = moby;
        state->slot = slot;
        moby->state = 0;
    }
    return moby;
}
