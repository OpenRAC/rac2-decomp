#include "common.h"
#include "structs/vector.h"
#include "structs/flight_motion.h"


extern FlightMotion *moby_get_flight_motion(unsigned char *owner);
extern unsigned int follower_get_state(unsigned char *owner);
extern void follower_clamp_push_vector(char *);

/* Copies the 16-byte vector at `src` to offset 0x60 of the owner's object, then runs follower_clamp_push_vector unless the
   state is 2 or 0xC. The destination is formed after the null test (in the branch's delay slot): formed before it,
   the `daddu $s0,$a0` of the prologue lands behind the second save instead of between the first two. */
/* Sets the follower's push vector and clamps its movement, except while it is in state 2 or 12. */
void follower_set_push_vector(unsigned char *owner, VecQuad *src)
{
    FlightMotion *object;
    unsigned int state;

    object = moby_get_flight_motion(owner);
    if (object == 0)
        return;
    *(VecQuad *)(object->goal) = *src;
    state = follower_get_state(owner);
    if (state == 2)
        return;
    if (state == 0xC)
        return;
    follower_clamp_push_vector(owner);
}
