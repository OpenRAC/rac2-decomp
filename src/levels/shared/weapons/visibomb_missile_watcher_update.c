#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VisibombMissileVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
} VisibombMissileVars;

extern char *g_moby_l00_list_head[] __attribute__((sda));
extern char *g_object_pointer_table[];
extern int g_visibomb_watcher_flag __attribute__((sda));
extern char g_visibomb_script_data[];

extern int point_in_path_xy(char *a, char *b, int c);
extern int IsPointInCuboid(char *a, int b);
extern void ref_L00_003A0C00_00(char *a, char *b);
extern void tether_release(char *a, char *b);

/* Marks the object not drawable, finds the first object of the global list with id 0xAC and
   counts one more frame in the object's state; checks the sixteen-byte regions of the state
   against the target's position and releases the count as soon as one holds. */
void visibomb_missile_watcher_update(Moby *object)
{
    VisibombMissileVars *state;
    Moby *target = 0;
    char *node;
    char *slot;
    char *pos;
    int none;

    object->update_dist = 0xFF;
    state = object->pvars;
    if (g_hero.state.current != HERO_STATE_VISIBOMB)
        goto reset;
    for (node = g_moby_l00_list_head[0]; node != 0; node = *(char **)(node + 0x28)) {
        if (*(short *)(node + 0xAA) == MOBY_CLASS_VISIBOMB_MISSILE) {
            target = node;
            break;
        }
    }
    if (target == 0 || target->oclass != MOBY_CLASS_VISIBOMB_MISSILE) {
reset:
        state->unk_140 = 0;
        return;
    }
    pos = target->position;
    none = -1;
    state->unk_140 = state->unk_140 + 1;
    slot = state;
    do {
        if (*(int *)slot != none && target->position[2] > *(float *)(slot + 4) &&
            target->position[2] < *(float *)(slot + 8)) {
            char *other = g_object_pointer_table[*(int *)slot];
            if (point_in_path_xy(pos, other + 0x10, *(int *)other) != 0) {
                state->unk_140 = 0;
                break;
            }
        }
        if (IsPointInCuboid(pos, *(int *)(slot + 0xC)) != 0) {
            state->unk_140 = 0;
            break;
        }
        slot += 0x10;
    } while ((int)slot < (int)&state->unk_140);
    if (state->unk_140 > 0) {
        if (g_visibomb_watcher_flag != 0)
            ref_L00_003A0C00_00(g_visibomb_script_data, object);
        if (state->unk_140 >= 0x5B)
            tether_release(target, target->pvars);
    }
}
