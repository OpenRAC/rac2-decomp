#include "common.h"
/* Rounds a string of decimal digits up when the next digit is 5 or more, carrying to the left. */
int RoundDecimalDigits(char *buf, int len) {
    char *p;
    if (len > 0) {
        --len;
        p = buf + len;
        if (*p >= '5') {
            do {
                *p = '0';
                --p;
            } while (--len > 0 && *p == '9');
            buf += len;
            if (*buf == '9') return 0;
            ++*buf;
        }
    }
    return 1;
}
