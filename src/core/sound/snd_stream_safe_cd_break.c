#include "common.h"
#include "enums/snd_command.h"
#include "game/audio.h"

/* One $gp-relative global (gp - 0x7B64): this unit is built with -G8 by its
   file name and the symbol is declared sda. Boot-time switch - with the flag
   clear the handler runs, otherwise the 0x37 command goes to snd_SendIOPCommandNoWait
   with zero arguments. */
extern int g_snd_cmd_result __attribute__((sda));

extern int sceCdBreak(void);


/* sceCdBreak, through the IOP stream code when it owns the CD. */
int snd_StreamSafeCdBreak(void) {
    if (g_snd_cmd_result == 0)
        return sceCdBreak();
    snd_SendIOPCommandNoWait(SND_CMD_CD_BREAK, 0, 0, 0, 0);
    return 1;
}
