#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pal_frames.h"

extern int cam_moby_update_pal(char *);
extern int coll_process_hit(float, void *, int, void *, int);
extern int g_level_frame_count_l03;
extern char *g_nearby_mobys_l03[];
extern int g_shared_trace_point __attribute__((sda));

/* Debris from a smashed trash can: waits for the spawn to finish, breaks when hit by a Ratchet
   weapon or touched, fades out after a while (PAL: 50 Hz timings). */
void trash_can_debris_update_pal(Moby *moby)
{
    switch (moby->state) {
    case 0:
        if (cam_moby_update_pal(moby)) {
            moby_set_state(moby, 1, -1);
            moby->flags |= 0x2000;
        }
        break;
    case 1:
        if ((g_level_frame_count_l03 & 15) == (((int)moby >> 8) & 15)) {
            int count = coll_process_hit(0.2f, moby->position, 0, moby, 0);
            if (count > 0) {
                int remaining = count;
                char **nearby_list = g_nearby_mobys_l03;
                do {
                    int type = ((Moby *)(*nearby_list))->oclass;
                    if (type == MOBY_CLASS_MEGACORP_SWEEPER_BOT || type == MOBY_CLASS_MEGACORP_LASER_BOT)
                        moby_set_state(moby, 3, -1);
                    --remaining;
                    ++nearby_list;
                } while (remaining);
            }
        }
        if (vec_distance_xy(moby->position, &g_shared_trace_point) < 0.3f)
            moby_set_state(moby, 3, -1);
        {
            u32 timer = moby->state_time;
            u32 old = timer++;
            moby->state_time = timer;
            if (old > PAL_FRAMES(600) && !moby->in_view)
                moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
    case 3: {
        int amount = moby->state == 2 ? 2 : 8;
        int alpha = moby->alpha;
        if (alpha < amount) DeleteMoby(moby);
        else moby->alpha = alpha - amount;
        break;
    }
    }
}
