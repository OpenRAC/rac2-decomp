#include "common.h"
#include "enums/snd_command.h"

/* One $gp-relative global (gp - 0x7B64): this unit is built with -G8 by its
   file name and the symbol is declared sda. Boot-time switch - with the flag
   clear the handler runs, otherwise the 0x37 command goes to func_00132DF0
   with zero arguments. */
extern int g_snd_cmd_result __attribute__((sda));

extern int sceCdBreak(void);

extern void snd_SendIOPCommandNoWait(int arg0, int arg1, int arg2, int arg3, int arg4);

/* sceCdBreak, through the IOP stream code when it owns the CD. */
int snd_StreamSafeCdBreak(void) {
    if (g_snd_cmd_result == 0)
        return sceCdBreak();
    snd_SendIOPCommandNoWait(SND_CMD_CD_BREAK, 0, 0, 0, 0);
    return 1;
}

