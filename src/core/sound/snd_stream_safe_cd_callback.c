#include "common.h"
extern int g_snd_cmd_result __attribute__((sda));
extern int g_snd_stop_callback __attribute__((sda));
extern void *sceCdCallback(void);
/* Sets the function that is called at the end of a read and returns the old one. While the stream code owns the disc it
   is kept here, and snd_FlushSoundCommands calls it; else sceCdCallback gets it, in the register it came in. */
void *snd_StreamSafeCdCallback(int callback) {
    int oldValue;
    if (g_snd_cmd_result == 0)
        return sceCdCallback();
    oldValue = g_snd_stop_callback;
    g_snd_stop_callback = callback;
    return oldValue;
}
