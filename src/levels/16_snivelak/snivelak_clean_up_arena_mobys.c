#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"

extern Moby *g_moby_pool_start_l16[] __attribute__((sda));

extern u8 *g_moby_pool_end_l16[] __attribute__((sda));


/* Walks the level's entity list and reports the classes that need a second pass. */
void snivelak_clean_up_arena_mobys(u8 *moby)
{
    u8 *entity;
    TargetInfo *record;
    u32 class_id;
    s16 class_short;

    entity = g_moby_pool_start_l16[0];
    if (g_moby_pool_end_l16[0] < entity)
        return;
    do {
        class_id = (u16)((Moby *)entity)->oclass;
        if (class_id - 0xE71 < 3 || (s16)class_id == MOBY_CLASS_DECAYING_ENEMY || (s16)class_id == MOBY_CLASS_EXPLODING_ENEMY
            || (s16)class_id == 0x113A || (s16)class_id == 0x1162 || (s16)class_id == 0x7FB) {
            DeleteMoby(entity);
        }
        class_short = ((Moby *)entity)->oclass;
        if (class_short == MOBY_CLASS_SNIVELAK_ACTIVATION_AND_DEBRIS || class_short == MOBY_CLASS_GUARD || class_short == MOBY_CLASS_GUARD_ALT || class_short == 0xEBB) {
            record = moby_get_target_info(entity);
            if (record != 0) {
                if (record->morph == 1) {
                    ((Moby *)entity)->full_bolts = 0;
                    ((Moby *)entity)->bolts = 0;
                    record->morph = 2;
                } else {
                    DeleteMoby(entity);
                }
            }
        }
        entity += 0x100;
    } while (g_moby_pool_end_l16[0] >= entity);
}
