#include "common.h"
/* arena_get_challenge_name_text_pal, the PAL copy of arena_get_challenge_name_text: the same C, where 0x2F48 becomes 0xe6d;
   0x2F49 becomes 0xe6e; 0x2F4A becomes 0xe6f; 0x2F4B becomes 0xe70; 0x2F4C becomes 0xe71; 0x2F4D
   becomes 0xe72; 0x2F4E becomes 0xe73; 0x2F4F becomes 0xe74; 0x2F6E becomes 0xe93; 0x2F50 becomes
   0xe75; 0x2F51 becomes 0xe76; 0x3240 becomes 0x1409; 0x3241 becomes 0x140a; 0x3242 becomes
   0x140b. */



/* Maps a value below 14 to an id (0xe6d to 0xe76, 0xe93 and 0x1409 to 0x140b, in no regular
   order); any other value gives 0xe6d. */
s32 arena_get_challenge_name_text_pal(u32 challenge) {
    switch (challenge) {
    case 0:
        return 0xe6d;
    case 2:
        return 0xe6e;
    case 4:
        return 0xe6f;
    case 9:
        return 0xe70;
    case 6:
        return 0xe71;
    case 3:
        return 0xe72;
    case 1:
        return 0xe73;
    case 5:
        return 0xe74;
    case 7:
        return 0xe93;
    case 10:
        return 0xe75;
    case 11:
        return 0xe76;
    case 8:
        return 0x1409;
    case 12:
        return 0x140a;
    case 13:
        return 0x140b;
    default:
        return 0xe6d;
    }
}
