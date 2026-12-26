#include "common.h"
#include "structs/voice.h"

/* A -G8 unit (the profile from the file's name): a plain extern of at most eight bytes is then
   one assembler operand, and with its .extern only at the end of the file the assembler
   expands it to the retail's absolute lui + load through the destination register. -G0
   splits the address into a high-part register of its own. */

extern s32 g_music_volume;
extern s32 g_effects_volume;

/* Sets the starting volume of each of the six sound groups. */
void snd_set_default_group_volumes(void)
{
    int max_volume = g_effects_volume;
    g_sound_state.group_volume[0] = max_volume * 7 / 10;
    g_sound_state.group_volume[1] = g_music_volume;
    g_sound_state.group_volume[2] = max_volume;
    g_sound_state.group_volume[3] = max_volume * 6 / 10;
    g_sound_state.group_volume[4] = 614;
    g_sound_state.group_volume[5] = max_volume * 25 / 32;
}
