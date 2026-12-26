#include "common.h"
#include "structs/moby.h"

/* Read the word at offset 0x 18 through the pointer stored at owner offset 0x 68. */
/* Reads a value from the object's private data. */
void *moby_get_vars_word_18(Moby *object)
{
    unsigned int vars;
    unsigned int result;

    vars = (unsigned int)object->pvars;
    result = *(unsigned int *)(vars + 0x18);
    return result;
}




/* func_L00_0032CF60 is in L00_0032CF60-g8.c (-G8 -g). */

/* Writes a value to the given memory address if it is not null. */
void mem_store_word_at_address(int value, long address) {
    int *target = (int *)(int)address;
    if (target != 0)
        *target = value;
}

typedef struct { char pad[0x17a0]; unsigned int handles[4]; } ResidentState;
extern ResidentState g_sound_state;
typedef struct { char pad[0x529c]; int base; char gap[0x40]; int entries[3][2]; } AddressBank;
extern AddressBank g_copy_setup_data;
extern void snd_UnloadBank(int handle);
extern void snd_release_command_batches(void);
extern int snd_Pump(void);
extern void snd_ResolveBankXREFS(void);
extern int snd_BankLoadByLoc(int address, int mode);
/* Unloads the three loaded sound banks, then loads the bank at the given index from disc if it
   has a location. Waits for the sound system to finish in between. */
void ReloadSoundBank(int bank_index)
{
    int i;
    int disc_location;
    for (i = 0; i < 3; i++) {
        ResidentState *sound_state = &g_sound_state;
        unsigned int *handle = &sound_state->handles[i + 1];
        if (*handle != 0) {
            snd_UnloadBank(*handle);
            *handle = 0;
        }
    }
    snd_release_command_batches();
    while (snd_Pump() != 0) { }
    snd_ResolveBankXREFS();
    while (snd_Pump() != 0) { }
    disc_location = g_copy_setup_data.entries[bank_index][0];
    if (disc_location != 0) {
        disc_location += g_copy_setup_data.base;
        g_sound_state.handles[bank_index + 1] = -1;
        g_sound_state.handles[bank_index + 1] = snd_BankLoadByLoc(disc_location, 0);
    }
    snd_ResolveBankXREFS();
}

