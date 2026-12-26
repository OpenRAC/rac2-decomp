#include "common.h"
#include "enums/snd_command.h"

extern int g_snd_cmd_result __attribute__((sda));
extern int g_snd_cd_read_active __attribute__((sda));

extern int snd_Pump(void);
extern int snd_SendCommandSync(int, int, void *);
extern int snd_CheckLoadInProgress(int);

/* Starts the streaming part of the IOP code with STREAMS streams of BUFFER_SIZE bytes each.
   From then on the disc belongs to that code. Waits first for everything that is on its way. Returns the answer, 0 also
   when streaming is on already. The game passes MODE 0 and FLAGS 1. */
int snd_InitVAGStreamingEx(int streams, int buffer_size, int mode, int flags) {
    int payload[4];

    if (g_snd_cmd_result == 1) {
        return 0;
    }
    if (g_snd_cd_read_active != 0) {
        while (snd_Pump() != 0) {
        }
    }
    snd_CheckLoadInProgress(0);
    payload[0] = streams;
    payload[1] = buffer_size;
    payload[2] = mode;
    payload[3] = flags;
    g_snd_cmd_result = snd_SendCommandSync(SND_CMD_INIT_VAG_STREAMING, 0x10, payload);
}
