#ifndef CORE_NEWLIB_TYPES_H
#define CORE_NEWLIB_TYPES_H

#include "common.h"

/* From rac1-decomp (include/core/newlib_types.h, GPL-3.0): only what the code here uses. */

struct __sbuf_nl {
    unsigned char *_base;
    int _size;
};

struct _atexit_nl {
    struct _atexit_nl *_next;
    int _ind;
    void (*_fns[32])(void);
};

typedef struct {
    unsigned char *_p;          /* 0x00 */
    int _r;
    int _w;
    short _flags;               /* 0x0C */
    short _file;
    struct __sbuf_nl _bf;       /* 0x10 */
    int _lbfsize;
    void *_cookie;              /* 0x1C */
    int (*_read)(void *, char *, int);
    int (*_write)(void *, const char *, int);
    long (*_seek)(void *, long, int);
    int (*_close)(void *);
    struct __sbuf_nl _ub;       /* 0x30 */
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct __sbuf_nl _lb;       /* 0x44 */
    int _blksize;
    int _offset;
    struct _reent_nl *_data;    /* 0x54 */
} FILE_nl;

/* newlib's list of FILE blocks. */
struct _glue_nl {
    struct _glue_nl *_next; /* 0x00 */
    int _niobs; /* 0x04 */
    FILE_nl *_iobs; /* 0x08 */
};

/* newlib's struct _reent: only the fields this code uses. */
struct _reent_nl {
    int _errno;                                 /* 0x00 */
    FILE_nl *_stdin;                            /* 0x04 */
    FILE_nl *_stdout;                           /* 0x08 */
    FILE_nl *_stderr;                           /* 0x0C */
    char _pad10[40];
    int __sdidinit;                             /* 0x38 */
    void (*__cleanup)(struct _reent_nl *);      /* 0x3C */
    char _pad40[8];
    struct Bigint_1154D0 *_p5s;                 /* 0x48 */
    struct Bigint_1154D0 **_freelist;           /* 0x4C */
    char _pad50[8];
    unsigned int _rand_next;                    /* 0x58: rand's state */
    char _pad5C[0x148 - 0x5C];
    struct _atexit_nl *_atexit;                 /* 0x148 */
    char _pad14C[0x1D8 - 0x14C];
    struct _glue_nl __sglue;                    /* 0x1D8 */
    FILE_nl __sf[3];                            /* 0x1E4: stdin, stdout, stderr */
};

typedef struct Bigint_1154D0 {
    struct Bigint_1154D0 *next;
    int k, maxwds, sign, wds;
    unsigned int x[1];
} Bigint_1154D0;

#endif /* CORE_NEWLIB_TYPES_H */
