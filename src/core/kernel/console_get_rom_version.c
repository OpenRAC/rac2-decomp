#include "common.h"
#include "structs.h"


extern void printf_to_deci2_console();

/*
 * Fill the 14-byte rom0:ROMVER record at RomNameStateData once (open
 * scf_romver_path "rom0:ROMVER" read-only, read 0xE bytes, close; failures are
 * reported through printf_to_deci2_console) and hand the buffer back either way.
 * (The second printf_to_deci2_console gets only the format string: $a1 still holds
 * the buffer from the read call and retail never resets it, which is why
 * printf_to_deci2_console stays unprototyped here.)
 *
 * Exact under 2.9-ee. It was blocked under 2.95.3 (152/160 against 156):
 * that compiler's GCSE copies the kept %hi(RomNameStateData) into a saved
 * register (`move $19,$2`), where 2.9-ee loads the lui straight into $17
 * as retail does. RomNameStateData is `signed char` (the declaration below),
 * hence the cast on the return.
 */
extern int sceOpen(void *, int);

extern int sceRead(int, void *, int);

extern int sceClose(int);

extern signed char RomNameStateData[];

extern char scf_romver_path[], rom_version_open_error_message[], rom_version_read_error_message[];

extern char *console_get_rom_version(void);

/* rac1-decomp src/core/0012CC90.c: func_0012D2A0 */
/* Reads the console ROM version record once and returns it. */
char *console_get_rom_version(void) {
    int fd;
    if (RomNameStateData[0] == 0) {
        fd = sceOpen(scf_romver_path, 1);
        if (fd == -1) {
            printf_to_deci2_console(rom_version_open_error_message, RomNameStateData);
        }
        if (sceRead(fd, RomNameStateData, 0xE) == -1) {
            printf_to_deci2_console(rom_version_read_error_message);
        }
        sceClose(fd);
    }
    return (char *)RomNameStateData;
}
