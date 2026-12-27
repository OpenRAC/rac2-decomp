#include "common.h"
#include "missions.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "pvars/barlow_linked_fade.h"
#include "structs/moby.h"

extern int g_current_map_index __attribute__((sda));
extern u8 g_saved_mission_flags[];
extern char *g_pHeroMoby[];

/* A pickup's states: 0 takes the hero's flags, 1 waits until none of its four
   vars is alive (or the zone byte says go), 2 fades it out, 4 is done. */
void barlow_linked_fade_out_update_pal(Moby *obj)
{
    BarlowLinkedFadeVars *links = obj->pvars;
    s32 i;

    if (obj->state == 0) {
        obj->light = ((Moby *)g_pHeroMoby[0])->light;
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
            if (is_challenge_mode() != 0) {
                if (moby_count_group_not_in_state(links->group, -1) == 0)
                    found = 0;
            }
        }
        if (found == 0 || MISSION_IS_DONE(obj->mission)) {
            PlayMobySound(0, 0, obj);
            obj->state = 2;
        }
    }
    if (obj->state == 2) {
        f32 height = obj->position[2];
        if (height >= 30.0f)
            obj->position[2] = height - PAL_SPEED(PER_SEC(17));
        if (obj->position[2] < 30.0f)
            obj->state = 4;
    }
}
