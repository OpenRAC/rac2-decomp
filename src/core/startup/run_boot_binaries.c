#include "common.h"
#include "game/gameplay.h"
#include "game/system.h"

typedef void (*OverlayEntry)(void);

extern void __main(void);
extern OverlayEntry load_boot_bin_chunks(void);

/* Run each overlay entry, install the next binary, and synchronize its caches. */
/* Runs each boot program in turn, loading the next one after each, forever. */
void run_boot_binaries(void)
{
    OverlayEntry entry;

    __main();
    entry = RunBootTitleLoop;
    do {
        entry();
        entry = load_boot_bin_chunks();
        FlushCache(0);
        FlushCache(2);
    } while (1);
}

/* The separately called sound initializer begins at the next eight-byte boundary. */
__asm__(".align 3");
