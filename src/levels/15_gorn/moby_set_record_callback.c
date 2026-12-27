#include "common.h"
#include "structs/flight_motion.h"
#include "pvars/gorn_armed_enemy.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"


extern u32 g_moby_group_lists_l15[];
extern char *g_moby_pool_start_l15[] __attribute__((sda));


/* Stores the second argument into the record the lookup returned. */
void moby_set_record_callback(int id, void *value)
{
    FlightMotion *record = moby_get_flight_motion(id);

    if ((void *)record != 0) {
        *(void **)&record->has_big_marker = value;
    }
}

/* Counts list entries with an active object, a linked cursor and positive value. */
s32 CountActiveLinkedListObjects(char *list) {
    u16 *cursor;
    char *objectBase;
    Moby *entry;
    s32 *vars;
    u32 listAddr;
    FlightMotion *info;
    s32 count = 0;
    float threshold;

    listAddr = g_moby_group_lists_l15[(u8)list[0x21]];
    if (listAddr == 0)
        return 0;
    cursor = (u16 *)listAddr;
    threshold = 0.0f;
    do {
        objectBase = g_moby_pool_start_l15[0];
        entry = (char *)(((*cursor & 0x7FFF) << 8) + (u32)objectBase);
        if ((entry->flags & MOBY_HAS_BLOCKS) != 0) {
            vars = entry->pvars;
            info = moby_get_flight_motion(entry);
            if (*vars != 0 && info->is_active != 0 &&
                threshold < *(float *)(*vars))
                count++;
        }
    } while (*(s16 *)cursor++ >= 0);
    return count;
}


/* ResetGornStageCounters: attempt kept in drafts (148 bytes, +0x4 differs). */


/* snd_clamp_copy_volumes: attempt kept in drafts (176 bytes, 4 instructions over). */
extern unsigned char g_gorn_armed_data[];

extern void RebuildExpiredChannelCurves(void *id);

/* Per-frame update of this moby (class 4522): runs the level update once it is armed. */
void gorn_armed_update(Moby *moby)
{
    GornArmedEnemyVars *vars = moby->pvars;

    if (moby->state == 1) {
        RebuildExpiredChannelCurves(moby);
        gfx_add_draw_callback_third(g_gorn_armed_data, moby);
        if (fast_dec_word_timer(&vars->fire_delay) != 0) {
            DeleteMoby(moby);
        }
    }
}
