#include "common.h"


/* Newlib multibyte conversion; reconstructed against the retail library. */

typedef struct {
    u8 pad000[0x34];
    const char *_current_locale; /* 0x34 */
} MbtowcReent;

typedef enum {
    ESCAPE,
    DOLLAR,
    BRACKET,
    AT,
    B,
    J,
    NULCH,
    JIS_CHAR,
    OTHER,
    JIS_C_NUM
} JIS_CHAR_TYPE;

typedef enum {
    ASCII,
    A_ESC,
    A_ESC_DL,
    JIS,
    JIS_1,
    JIS_2,
    J_ESC,
    J_ESC_BR,
    J2_ESC,
    J2_ESC_BR,
    DONE,
    INV,
    JIS_S_NUM
} JIS_STATE;

typedef enum { COPY_A, COPY_J, COPY_J2, MAKE_A, MAKE_J, NOOP, EMPTY, ERROR } JIS_ACTION;

#define ESC_CHAR 0x1b

#define _issjis1(c) ((c) >= 0x81 && (c) <= 0x9f || (c) >= 0xe0 && (c) <= 0xef)
#define _issjis2(c) ((c) >= 0x40 && (c) <= 0x7e || (c) >= 0x80 && (c) <= 0xfc)
#define _iseucjp(c) ((c) >= 0xa1 && (c) <= 0xfe)
#define _isjis(c) ((c) >= 0x21 && (c) <= 0x7e)

extern JIS_STATE g_jis_state_table[JIS_S_NUM][JIS_C_NUM];
extern JIS_ACTION g_jis_action_table[JIS_S_NUM][JIS_C_NUM];
extern const char g_str_locale_name_c[];
extern const char g_str_locale_name_posix[];
extern const char g_str_locale_name_empty[];

extern unsigned int strlen(const char *);

extern int strcmp(const char *, const char *);

/* Reads one multibyte character (such as Shift-JIS or EUC-JP) and gives its code. */
int MultibyteToWideCharReentrant(MbtowcReent *reent, int *out_code, const char *src, unsigned int max_bytes, int *state) {
    int dummy;
    unsigned char *bytes = (unsigned char *)src;

    if (out_code == 0)
        out_code = &dummy;

    if (src != 0 && max_bytes == 0)
        return -1;

    if (reent->_current_locale == 0 || (strlen(reent->_current_locale) <= 1)) {
        /* fall-through */
    } else if (!strcmp(reent->_current_locale, g_str_locale_name_c)) {
        int char1 = *bytes;
        if (src == 0)
            return 0; /* not state-dependent */
        if (_issjis1(char1)) {
            int char2 = bytes[1];
            if (max_bytes <= 1)
                return -1;
            if (_issjis2(char2)) {
                *out_code = (((int)*bytes) << 8) + (int)(*(bytes + 1));
                return 2;
            } else
                return -1;
        }
    } else if (!strcmp(reent->_current_locale, g_str_locale_name_posix)) {
        int char1 = *bytes;
        if (src == 0)
            return 0; /* not state-dependent */
        if (_iseucjp(char1)) {
            int char2 = bytes[1];
            if (max_bytes <= 1)
                return -1;
            if (_iseucjp(char2)) {
                *out_code = (((int)*bytes) << 8) + (int)(*(bytes + 1));
                return 2;
            } else
                return -1;
        }
    } else if (!strcmp(reent->_current_locale, g_str_locale_name_empty)) {
        JIS_STATE curr_state;
        JIS_ACTION action;
        JIS_CHAR_TYPE ch;
        unsigned char *ptr;
        int i, curr_ch;

        if (src == 0) {
            *state = 0;
            return 1; /* state-dependent */
        }

        curr_state = (*state == 0 ? ASCII : JIS);
        ptr = bytes;

        for (i = 0; i < max_bytes; ++i) {
            curr_ch = bytes[i];
            switch (curr_ch) {
            case ESC_CHAR:
                ch = ESCAPE;
                break;
            case '$':
                ch = DOLLAR;
                break;
            case '@':
                ch = AT;
                break;
            case '(':
                ch = BRACKET;
                break;
            case 'B':
                ch = B;
                break;
            case 'J':
                ch = J;
                break;
            case '\0':
                ch = NULCH;
                break;
            default:
                if (_isjis(curr_ch))
                    ch = JIS_CHAR;
                else
                    ch = OTHER;
            }

            action = g_jis_action_table[curr_state][ch];
            curr_state = g_jis_state_table[curr_state][ch];

            switch (action) {
            case NOOP:
                break;
            case EMPTY:
                *state = 0;
                *out_code = 0;
                return i;
            case COPY_A:
                *state = 0;
                *out_code = (int)*ptr;
                return (i + 1);
            case COPY_J:
                *state = 0;
                *out_code = (((int)*ptr) << 8) + (int)(*(ptr + 1));
                return (i + 1);
            case COPY_J2:
                *state = 1;
                *out_code = (((int)*ptr) << 8) + (int)(*(ptr + 1));
                return (ptr - bytes) + 2;
            case MAKE_A:
            case MAKE_J:
                ptr = (unsigned char *)(bytes + i + 1);
                break;
            case ERROR:
            default:
                return -1;
            }
        }

        return -1; /* n < bytes needed */
    }

    /* otherwise this must be the "C" locale or unknown locale */
    if (src == 0)
        return 0; /* not state-dependent */

    *out_code = (int)*bytes;

    if (*bytes == '\0')
        return 0;

    return 1;
}
