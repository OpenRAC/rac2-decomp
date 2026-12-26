#include "common.h"
#include "structs/moby.h"
extern int func_2DC9B0(char *);
extern void func_31B920(char *, int, int);
extern int func_2E1C70(float, void *, int, void *, int);
extern float func_2EF190(void *, void *);
extern void func_311758(void *);
extern int g_frame_l03_counter;
extern char *g_nearby_l03_moby_list[];
extern int g_shared_trace_point __attribute__((sda));
/* Per-frame update of moby class 2516, a piece of debris thrown from a trash can: it flies, breaks when it hits a Megacorp bot or the hero, then fades away. */
void trash_can_debris_update(Moby *moby)
{
    switch (moby->state) {
    case 0:
        if (func_2DC9B0(moby)) {
            func_31B920(moby, 1, -1);
            moby->flags |= 0x2000;
        }
        break;
    case 1:
        if ((g_frame_l03_counter & 15) == (((int)moby >> 8) & 15)) {
            int count = func_2E1C70(0.2f, moby->position, 0, moby, 0);
            if (count > 0) {
                int remaining = count;
                char **nearby_list = g_nearby_l03_moby_list;
                do {
                    int type = *(s16 *)(*nearby_list + 0xAA);
                    if (type == MOBY_CLASS_MEGACORP_SWEEPER_BOT || type == MOBY_CLASS_MEGACORP_LASER_BOT)
                        func_31B920(moby, 3, -1);
                    --remaining;
                    ++nearby_list;
                } while (remaining);
            }
        }
        if (func_2EF190(moby->position, &g_shared_trace_point) < 0.3f)
            func_31B920(moby, 3, -1);
        {
            u32 timer = moby->state_time;
            u32 old = timer++;
            moby->state_time = timer;
            if (old > 600 && !moby->in_view)
                func_31B920(moby, 2, -1);
        }
        break;
    case 2:
    case 3: {
        int amount = moby->state == 2 ? 2 : 8;
        int alpha = moby->alpha;
        if (alpha < amount) func_311758(moby);
        else moby->alpha = alpha - amount;
        break;
    }
    }
}
