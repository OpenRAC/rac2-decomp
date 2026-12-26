/* arena_get_challenge_name_text: a file of its own, because its switch table is not beside those of the arena file. */
#include "common.h"

/* Returns the text id for a challenge's name. */
s32 arena_get_challenge_name_text(u32 challenge) {
    switch (challenge) {
    case 0:
        return 0x2F48;
    case 2:
        return 0x2F49;
    case 4:
        return 0x2F4A;
    case 9:
        return 0x2F4B;
    case 6:
        return 0x2F4C;
    case 3:
        return 0x2F4D;
    case 1:
        return 0x2F4E;
    case 5:
        return 0x2F4F;
    case 7:
        return 0x2F6E;
    case 10:
        return 0x2F50;
    case 11:
        return 0x2F51;
    case 8:
        return 0x3240;
    case 12:
        return 0x3241;
    case 13:
        return 0x3242;
    default:
        return 0x2F48;
    }
}
