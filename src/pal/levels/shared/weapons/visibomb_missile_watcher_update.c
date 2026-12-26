#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VisibombMissileVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
} VisibombMissileVars;

/* func_PAL_L00_003A3FC8 is defined in L00_003A3FC8-tile.c. */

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
void visibomb_missile_watcher_update_pal(Moby *object)
{
    VisibombMissileVars *state;
    Moby *target = 0;
    char *p;
    char *e;
    char *pos;
    int none;

    object->update_dist = 0xFF;
    state = object->pvars;
    if (g_hero.state.current != HERO_STATE_VISIBOMB)
        goto reset;
    for (p = g_moby_l00_list_head[0]; p != 0; p = *(char **)(p + 0x28)) {
        if (*(short *)(p + 0xAA) == 0xAC) {
            target = p;
            break;
        }
    }
    if (target == 0 || target->oclass != 0xAC) {
reset:
        state->unk_140 = 0;
        return;
    }
    pos = target->position;
    none = -1;
    state->unk_140 = state->unk_140 + 1;
    e = state;
    do {
        if (*(int *)e != none && target->position[2] > *(float *)(e + 4) &&
            target->position[2] < *(float *)(e + 8)) {
            char *t = g_object_pointer_table[*(int *)e];
            if (point_in_path_xy(pos, t + 0x10, *(int *)t) != 0) {
                state->unk_140 = 0;
                break;
            }
        }
        if (IsPointInCuboid(pos, *(int *)(e + 0xC)) != 0) {
            state->unk_140 = 0;
            break;
        }
        e += 0x10;
    } while ((int)e < (int)&state->unk_140);
    if (state->unk_140 > 0) {
        if (g_visibomb_watcher_flag != 0)
            ref_L00_003A0C00_00(g_visibomb_script_data, object);
        if (state->unk_140 >= 0x4C)
            tether_release(target, target->pvars);
    }
}

