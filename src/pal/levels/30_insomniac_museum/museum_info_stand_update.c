#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum_info.h"
#include "structs/pad.h"
extern PadState g_pad_state;
extern int g_current_map_index;
extern char *g_museum_entries __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);
extern void cam_reset_entry(int);
extern int TryClaimNotice(int, int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void museum_info_stand_advance_state(char *);

/* Updates an info stand in the museum: it waits to be used, shows a notice when the hero stands at it, and sends the hero to the stand's exhibit (PAL version). */
void museum_info_stand_update_pal(Moby *object) {
    Hero *hero;
    MuseumInfoVars *state = object->pvars;
    int notice_id;

    switch (object->state) {
    case 0:
        if (state->unk_004 != 0) {
            object->state = 1;
            if (object->next_seq != 0)
                anim_start_blended_pal(object, 0, 0, 5);
        } else {
            object->state = 3;
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, 5);
        }
        break;
    case 1:
        break;
    case 2:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            object->state = 5;
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, 5);
            if (state->unk_00C != -1)
                cam_reset_entry(state->unk_00C);
        }
        break;
    case 3:
        notice_id = -1;
        if (g_current_map_index != 0x15 && g_current_map_index != 0x1E) {
            switch (state->unk_008) {
            case 0:
                notice_id = 0x12EE;
                break;
            case 1:
                notice_id = 0x12EF;
                break;
            }
        } else {
            notice_id = 0x133F;
        }
        hero = &g_hero;
        if (hero->ground_moby == object && hero->grounded_frames != 0) {
            TryClaimNotice(8, notice_id, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                char *entry = g_museum_entries + (state->unk_000 << 8);

                museum_info_stand_advance_state(entry);
                hero_reset_position_and_direction_pal(entry + 0x10, entry + 0xF0, 0x6F, 1);
                hero->hide_hero = 1;
            }
        }
        break;
    case 4:
        break;
    case 5: {
        Hero *hero_now = &g_hero;

        if (hero_now->state.current == HERO_STATE_STAND_STILL) {
            hero_now->hide_hero = 0;
            hero_reset_position_and_direction_pal(&hero_now->motion, hero_now->motion.rot, 0, 0);
        }
        object->state = 3;
        break;
    }
    }
}
