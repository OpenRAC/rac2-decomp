#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowLinkedFadeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u32 unk_10;
} BarlowLinkedFadeVars;

extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern char *g_pHeroMoby[];
extern s32 moby_count_group_not_in_state(u32, s32);
extern int flag_is_byte_set(void);
extern int PlayMobySound(int, int, char *);

/* A pickup's states: 0 takes the hero's flags, 1 waits until none of its four
   links is alive (or the zone byte says go), 2 fades it out, 4 is done. */
void barlow_linked_fade_out_update(Moby *obj)
{
    BarlowLinkedFadeVars *links = obj->pvars;
    s32 i;

    if (obj->state == 0) {
        obj->light = *(u64 *)(g_pHeroMoby[0] + 0x38);
        obj->flags |= 0x800;
        obj->state = 1;
    }
    if (obj->state == 1) {
        s32 found = 0;
        for (i = 0; i < 4; i++) {
            if (moby_count_group_not_in_state(*(u32 *)((u8 *)links + 4 * i), -1))
                found = 1;
        }
        if (links->unk_10 != 0) {
            if (flag_is_byte_set() != 0) {
                if (moby_count_group_not_in_state(*(u32 *)links, -1) == 0)
                    found = 0;
            }
        }
        if (found == 0 || (g_moby_group_flags[obj->mission + (g_current_map_index << 4)] & 0x80)) {
            PlayMobySound(0, 0, (char *)obj);
            obj->state = 2;
        }
    }
    if (obj->state == 2) {
        f32 height = obj->position[2];
        if (height >= 30.0f)
            obj->position[2] = height - 0.28333336f;
        if (obj->position[2] < 30.0f)
            obj->state = 4;
    }
}
