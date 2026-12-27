#include "common.h"
#include "structs.h"
#include "game/gameplay.h"

extern int sceOpen(void *path, int mode);

extern int sceRead(int fd, void *buf, int len);

extern int sceClose(int fd);

extern int atoi(void *arg0);

extern char romver_path[];

/* rac1-decomp src/core/00121D18.c: func_00121D18 */
/* Read a small text file a byte at a time into a 0x100-byte stack buffer,
 * stopping at a NUL or the buffer limit, then strtol() the tail starting
 * 9 bytes before the end and compare it against a build number. Same
 * open/read/close triplet as scf_read_romver above. */
/* Reads a small text file from disc and checks if the build number in it is newer than a fixed number. */
int load_check_build_number_file(void) {
    int fd;
    char buf[0x100];
    char *write_ptr;
    unsigned int length;

    fd = sceOpen(romver_path, 1);
    if (fd < 0) {
        return -1;
    }
    length = 0;
    write_ptr = buf;
    while (length < 0x100) {
        sceRead(fd, write_ptr, 1);
        if (*write_ptr++ == 0) {
            break;
        }
        length++;
    }
    sceClose(fd);
    return 0x1315670 < atoi(&buf[length - 9]);
}

ASM_FUNC("asm/core", get_gs_display_offsets);

typedef struct {
    short interMode;
    short outMode;
    short ffMode;
    short version;
} GsGParam;
typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    unsigned long dispfb;
    unsigned long display;
    unsigned long bgcolor;
} GsDispEnv;
extern void get_gs_display_offsets(int, int *, int *, int *, int *);
extern char gs_def_disp_env_mode_error_msg[];
extern int load_check_build_number_file(void);

/* rac1-decomp src/core/00121D18.c: func_00125A20 */
/* Fills a display settings structure for the given picture format, size and position, based on the TV mode. */
void sceGsSetDefDispEnv(GsDispEnv *disp, short psm, short w, short h, short dx, short dy) {
    GsGParam *g_param;
    int dx1, dy1, dx2, dy2;
    int mode;
    short outMode;
    unsigned short interMode;

    g_param = gfx_get_data_block_address();
    if (g_param->outMode != 2 && g_param->outMode != 3 && load_check_build_number_file() != 0) {
        get_gs_display_offsets(g_param->outMode, &dx1, &dy1, &dx2, &dy2);
    } else {
        dy2 = 0;
        dx2 = 0;
        dy1 = 0;
        dx1 = 0;
    }
    interMode = g_param->interMode;
    disp->pmode = 0x66;
    if (g_param->interMode != 0) {
        if (g_param->ffMode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((unsigned long)(psm & 0xF) << 15) |
                   ((unsigned long)(((w + 63) >> 6) & 0x3F) << 9);
    outMode = g_param->outMode;
    if (outMode == 2) {
        if ((short)interMode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            disp->display = ((((unsigned long)(magh - 1) << 23) |
                            (((dx * magh + dxo) & 0xFFF) |
                             ((unsigned long)(g_param->ffMode ? (h << 1) - 1 : h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 50) & 0xFFF) << 12)) |
                            ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            magh = (w + 2559) / w;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                            (((dx * ((w + 2559) / w) + dxo) & 0xFFF) |
                             ((unsigned long)(h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (outMode == 3) {
        if ((short)interMode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            disp->display = ((((unsigned long)(magh - 1) << 23) |
                            (((dx * magh + dxo) & 0xFFF) |
                             ((unsigned long)(g_param->ffMode ? (h << 1) - 1 : h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 72) & 0xFFF) << 12)) |
                            ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            magh = (w + 2559) / w;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                            (((dx * ((w + 2559) / w) + dxo) & 0xFFF) |
                             ((unsigned long)(h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (outMode == 0x50) {
        unsigned long dxo = (unsigned long)(dx * 2) + 232;
        disp->display = ((((unsigned long)(h - 1) << 44) |
                          ((((720 - w) / 2 * 2 + (unsigned long)dx1 + dxo) & 0xFFF) | 0x800000)) |
                         (((unsigned long)(dy + dy1 + 35) & 0xFFF) << 12)) |
                        ((unsigned long)(w * 2 - 1) << 32);
    } else {
        printf_to_deci2_console(gs_def_disp_env_mode_error_msg);
    }
    disp->bgcolor = 0;
}

/* rac1-decomp src/core/00122140.c: func_00122140 */
/* Push a GS display-environment struct's quadword fields to the GS
 * privileged registers, picking the register set by the mode flag at
 * offset 6 of the GParam block (gfx_get_data_block_address's return). */
/* Writes the display settings to the graphics chip registers. */
void sceGsPutDispEnv(GsDispEnv *env) {
    GsGParam *g_param = gfx_get_data_block_address();

    if (g_param->version == 1) {
        GS_PMODE = env->pmode;
        GS_DISPFB1 = env->dispfb;
        GS_DISPLAY1 = env->display;
        GS_EXTDATA = env->bgcolor;
    } else {
        GS_PMODE = env->pmode;
        GS_SMODE2 = env->smode2;
        GS_DISPFB2 = env->dispfb;
        GS_DISPLAY2 = env->display;
        GS_BGCOLOR = env->bgcolor;
    }
}
