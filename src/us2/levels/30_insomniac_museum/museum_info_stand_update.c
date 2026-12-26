#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum_info.h"
typedef struct {
    unsigned char pad[0x1A0];
    unsigned int f1A0;
    unsigned int f1A4;
} D00138180_Flags;
extern D00138180_Flags g_pad_state;
extern int g_current_map_index;
extern char *g_museum_entries __attribute__((sda));
extern void anim_start_blended(void *, int, int, int);
extern void cam_reset_entry(int);
extern int TryClaimNotice(int, int, int);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void museum_info_stand_advance_state(char *);

/* Updates a museum info stand: waits for the player to look at it and press the button, then moves the hero to the exhibit and back. */
void museum_info_stand_update_us2(Moby *object) {
    Hero *hero;
    MuseumInfoVars *state = object->pvars;
    int id;

    switch (object->state) {
    case 0:
        if (state->unk_04 != 0) {
            object->state = 1;
            if (object->next_seq != 0)
                anim_start_blended(object, 0, 0, 5);
        } else {
            object->state = 3;
            if (object->next_seq != 2)
                anim_start_blended(object, 2, 0, 5);
        }
        break;
    case 1:
        break;
    case 2:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            object->state = 5;
            if (object->next_seq != 2)
                anim_start_blended(object, 2, 0, 5);
            if (state->unk_0C != -1)
                cam_reset_entry(state->unk_0C);
        }
        break;
    case 3:
        id = -1;
        if (g_current_map_index != 0x15 && g_current_map_index != 0x1E) {
            switch (state->unk_08) {
            case 0:
                id = 0x12EE;
                break;
            case 1:
                id = 0x12EF;
                break;
            }
        } else {
            id = 0x133F;
        }
        hero = &g_hero;
        if (hero->ground_moby == object && hero->grounded_frames != 0) {
            TryClaimNotice(8, id, 1);
            if (g_pad_state.f1A4 & 0x10) {
                char *entry = g_museum_entries + (*(int *)state << 8);

                museum_info_stand_advance_state(entry);
                hero_reset_position_and_direction(entry + 0x10, entry + 0xF0, 0x6F, 1);
                hero->hide_hero = 1;
            }
        }
        break;
    case 4:
        break;
    case 5: {
        Hero *h = &g_hero;

        if (h->state.current == HERO_STATE_STAND_STILL) {
            h->hide_hero = 0;
            hero_reset_position_and_direction(&h->motion, h->motion.rot, 0, 0);
        }
        object->state = 3;
        break;
    }
    }
}
