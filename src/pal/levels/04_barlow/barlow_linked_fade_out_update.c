#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowLinkedFadeOutUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u32 unk_10;
} BarlowLinkedFadeOutUpdateVars;

extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern char *g_pHeroMoby[];
extern s32 moby_count_group_not_in_state(u32, s32);
extern int flag_is_byte_set(void);
extern int PlayMobySound(int, int, char *);

/* A pickup's states: 0 takes the hero's flags, 1 waits until none of its four
   vars is alive (or the zone byte says go), 2 fades it out, 4 is done. */
void barlow_linked_fade_out_update_pal(Moby *moby)
{
    BarlowLinkedFadeOutUpdateVars *vars = moby->pvars;
    s32 i;

    if (moby->state == 0) {
        moby->light = *(u64 *)(g_pHeroMoby[0] + 0x38);
        moby->flags |= 0x800;
        moby->state = 1;
    }
    if (moby->state == 1) {
        s32 found = 0;
        for (i = 0; i < 4; i++) {
            if (moby_count_group_not_in_state(*(u32 *)((u8 *)vars + 4 * i), -1))
                found = 1;
        }
        if (vars->unk_10 != 0) {
            if (flag_is_byte_set() != 0) {
                if (moby_count_group_not_in_state(*(u32 *)vars, -1) == 0)
                    found = 0;
            }
        }
        if (found == 0 || (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) {
            PlayMobySound(0, 0, (char *)moby);
            moby->state = 2;
        }
    }
    if (moby->state == 2) {
        f32 height = moby->position[2];
        if (height >= 30.0f)
            moby->position[2] = height - 0.34000003f;
        if (moby->position[2] < 30.0f)
            moby->state = 4;
    }
}
