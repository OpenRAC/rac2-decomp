#include "common.h"
#include "game/camera.h"
#include "game/gameplay.h"

#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum_info.h"
#include "structs/pad.h"
extern int g_current_map_index;
extern Moby *g_moby_pool_start_alt2 __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void museum_info_stand_advance_state(char *);

/* Updates an info stand in the museum: it waits to be used, shows a notice when the hero stands at it, and sends the hero to the stand's exhibit (PAL version). */
void museum_info_stand_update_pal(Moby *object) {
    MuseumInfoVars *state = object->pvars;
    int notice_id;

    switch (object->state) {
    case 0:
        if (state->is_open != 0) {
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
            if (state->camera != -1)
                cam_reset_entry(state->camera);
        }
        break;
    case 3:
        notice_id = -1;
        if (g_current_map_index != 0x15 && g_current_map_index != LEVEL_INSOMNIAC_MUSEUM) {
            switch (state->page) {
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
        if (g_hero.ground_moby == object && g_hero.grounded_frames != 0) {
            TryClaimNotice(8, notice_id, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                Moby *entry = &g_moby_pool_start_alt2[state->entry];

                museum_info_stand_advance_state(entry);
                hero_reset_position_and_direction_pal(entry->position, entry->rot, 0x6F, 1);
                g_hero.hide_hero = 1;
            }
        }
        break;
    case 4:
        break;
    case 5: {

        if (g_hero.state.current == HERO_STATE_STAND_STILL) {
            g_hero.hide_hero = 0;
            hero_reset_position_and_direction_pal(&g_hero.motion, g_hero.motion.rot, 0, 0);
        }
        object->state = 3;
        break;
    }
    }
}
