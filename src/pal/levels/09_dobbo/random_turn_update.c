#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern float FastAddRotations(float, float);

/* The record's state byte is a small switch, not an if/else chain: the retail
   compares it against 0 and 1 in turn and falls straight out for anything else.
   State 0 draws a random duration in 150..200 and marks the record active;
   state 1 converts the drawn duration to a signed angle and folds it into the
   record's angle through the resident step body. */
void random_turn_update_pal(Moby *moby) {
    switch (moby->state) {
    case 0:
        moby->command = math_random_int_range(0x96, 0xC8);
        if (math_random_int_below(2) != 0) {
            moby->behavior = 1;
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->behavior != 0) {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], -((float)moby->command * 0.0003490659f));
        } else {
            moby->rot[1] = FastAddRotations(
                moby->rot[1], (float)moby->command * 0.0003490659f);
        }
        break;
    }
}
