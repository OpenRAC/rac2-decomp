#include "structs/moby.h"

/* The part of a moby class that this file reads. */
typedef struct {
    u8 unk_00[0xC];
    /* 0x0C */ u8 seq_count;
} MobyClass;

extern Moby *g_effect_object __attribute__((sda));
extern void moby_init_with_private_data(Moby *moby, int oclass);
extern void anim_start_immediate(Moby *moby, int seq, int frame);
extern void func_002A0F48(Moby *moby);

/* Makes the one shared preview moby anew as a class, far above the level, and starts an animation: the given one, or
   for a negative seq the class's second one if it has that. */
Moby *part_init_shared_effect_object(int oclass, int seq)
{
    Moby *moby;

    moby = g_effect_object;
    moby_init_with_private_data(moby, oclass);
    moby->flags &= 0xFFBC;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x20;
    moby->in_view = 1;
    moby->position[0] = 5.0f;
    moby->position[1] = 5.0f;
    moby->position[2] = 900.0f;
    moby->position[3] = 1.0f;
    qzero(moby->rot);
    if (seq >= 0) {
        anim_start_immediate(moby, seq, 0);
    } else {
        MobyClass *moby_class = moby->pclass;

        if ((moby_class != 0) && (moby_class->seq_count >= 2)) {
            anim_start_immediate(moby, 1, 0);
        }
    }
    if ((moby->flags & 4) == 0) {
        func_002A0F48(moby);
    }
    return moby;
}
