#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FadingEffectUpdateVars {
    /* 0x00 */ u8 pad_00[0x36];
    /* 0x36 */ s16 unk_36;
} FadingEffectUpdateVars;

extern char g_barrel_entry_groups[];
extern void level_init_pending_slot(u8 *, char *);
extern void level_append_record_to_table(char *, s32, s32, float);
extern void moby_update_transform_history_followers(char *, s32);
extern void level_release_slot_list(char *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 cam_moby_update(u8 *);
extern void DeleteMoby(void *);

/* Fading effect: sets up its entry group, lets it linger, then fades it out in steps of two and removes it (PAL). */
void fading_effect_update_pal(Moby *moby)
{
    FadingEffectUpdateVars *state = moby->pvars;
    char *group_table;
    s32 n;
    s32 index;
    s32 k;

    switch (moby->state) {
    case 0:
        index = state->unk_36;
        n = 0x150;
        group_table = g_barrel_entry_groups;
        level_init_pending_slot(moby, &group_table[index * n]);
        level_append_record_to_table(&group_table[state->unk_36 * n], 0x28, 2, 0.0f);
        level_append_record_to_table(&group_table[state->unk_36 * n], 0x14, 4, 0.0f);
        level_append_record_to_table(&group_table[state->unk_36 * n], 0xA, 6, 0.0f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        k = 0x150;
        group_table = &g_barrel_entry_groups[state->unk_36 * k];
        moby_update_transform_history_followers(group_table, 0);
        n = cam_moby_update(moby);
        if (n != 0) {
            moby_set_state(moby, 2, -1);
            moby->flags |= 0x2800;
        }
        break;
    case 2:
        cam_moby_update(moby);
        group_table = &g_barrel_entry_groups[state->unk_36 * 0x150];
        level_release_slot_list(group_table);
        if (moby->alpha < 2) {
            DeleteMoby(moby);
        } else {
            moby->alpha -= 2;
        }
        break;
    }
}
