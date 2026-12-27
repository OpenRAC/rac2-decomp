#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "pvars/visibomb_missile.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/render.h"

extern char *g_moby_list_head_l00[] __attribute__((sda));
extern LevelPath *g_paths_alt[];
extern int g_underwater_alt __attribute__((sda));
extern char g_visibomb_script_data[];
extern void tether_release(char *a, char *b);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 cuboid;
} VisibombMissileWatcherUpdateSlot;

/* Marks the object not drawable, finds the first object of the global list with id 0xAC and
   counts one more frame in the object's state; checks the sixteen-byte regions of the state
   against the target's position and releases the count as soon as one holds. */
void visibomb_missile_watcher_update_pal(Moby *object)
{
    VisibombMissileVars *state;
    Moby *target = 0;
    Moby *node;
    char *slot;
    char *pos;
    int none;

    object->update_dist = 0xFF;
    state = object->pvars;
    if (g_hero.state.current != HERO_STATE_VISIBOMB)
        goto reset;
    for (node = g_moby_list_head_l00[0]; node != 0; node = node->next) {
        if (node->oclass == MOBY_CLASS_VISIBOMB_MISSILE) {
            target = node;
            break;
        }
    }
    if (target == 0 || target->oclass != MOBY_CLASS_VISIBOMB_MISSILE) {
reset:
        state->frames = 0;
        return;
    }
    pos = target->position;
    none = -1;
    state->frames = state->frames + 1;
    slot = state;
    do {
        if (*(int *)slot != none && target->position[2] > ((VisibombMissileWatcherUpdateSlot *)slot)->unk_04 &&
            target->position[2] < ((VisibombMissileWatcherUpdateSlot *)slot)->unk_08) {
            LevelPath *other = g_paths_alt[*(int *)slot];
            if (point_in_path_xy(pos, other->points, other->count) != 0) {
                state->frames = 0;
                break;
            }
        }
        if (IsPointInCuboid(pos, ((VisibombMissileWatcherUpdateSlot *)slot)->cuboid) != 0) {
            state->frames = 0;
            break;
        }
        slot += 0x10;
    } while ((int)slot < (int)&state->frames);
    if (state->frames > 0) {
        if (g_underwater_alt != 0)
            gfx_register_overlay_draw_callback(g_visibomb_script_data, object);
        if (state->frames >= 0x4C)
            tether_release(target, target->pvars);
    }
}
