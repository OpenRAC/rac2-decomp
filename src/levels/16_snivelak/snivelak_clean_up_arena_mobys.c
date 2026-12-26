#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"

extern u8 *g_moby_instance_table[] __attribute__((sda));

extern u8 *g_moby_instance_limit[] __attribute__((sda));


/* Walks the level's entity list and reports the classes that need a second pass. */
void snivelak_clean_up_arena_mobys(u8 *moby)
{
    u8 *entity;
    TargetInfo *record;
    u32 class_id;
    s16 class_short;

    entity = g_moby_instance_table[0];
    if (g_moby_instance_limit[0] < entity)
        return;
    do {
        class_id = (u16)((Moby *)entity)->oclass;
        if (class_id - 0xE71 < 3 || (s16)class_id == 0xC87 || (s16)class_id == 0xC86
            || (s16)class_id == 0x113A || (s16)class_id == 0x1162 || (s16)class_id == 0x7FB) {
            DeleteMoby(entity);
        }
        class_short = ((Moby *)entity)->oclass;
        if (class_short == 0xF35 || class_short == 0xEA3 || class_short == 0xEA4 || class_short == 0xEBB) {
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
    } while (g_moby_instance_limit[0] >= entity);
}
