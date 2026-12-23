#include "common.h"


/* Shared retail scratch. Requested precision is not bounded here. */
extern char g_float_digits_buffer[];

extern char g_str_float_special_a[];
extern char g_str_float_special_b[];
extern char g_str_float_special_c[];
extern char g_str_float_special_d[];

extern int RoundDecimalDigits(char *buf, int len);

extern char *IntegerToAscii(int value, char *buf, unsigned int base);

extern double floor(double);

extern double __ieee754_fmod(double, double);

/* Formats a double for the printf conversions e, f and g into a shared static buffer and returns
   it; infinities and not-a-number give fixed strings instead. precision_arg digits follow the
   point, and a non-zero strip_zeros removes trailing zeros. */
char *str_format_float_digits(double value, int precision_arg, char format, int strip_zeros) {
    union {
        double d;
        int i[2];
    } bits;
    char *digits;
    char digit_char;
    double integer_part;
    double tolerance;
    int integer_count;
    int exponent;
    int n;
    int i;
    int right;
    int digit;
    int length;
    int precision;

    do {
    /* Retail tests the low word, not the general IEEE high-word classifier. */
    bits.d = value;
    /* n holds the low word of the value here; from the next block on it counts the characters
       written. */
    n = bits.i[0];
    n &= ~0xFFFF;
    switch (n) {
    case 0x7FF00000:
        return g_str_float_special_a;
    case 0xFFF00000:
        return g_str_float_special_b;
    case 0x7FF80000:
    case 0x7FFC0000:
    case 0xFFFC0000:
        return g_str_float_special_c;
    case 0xFFF80000:
        return g_str_float_special_d;
    }
    } while (0);

    precision = precision_arg;
    integer_count = 0;
    n = 0;
    if (value < 0) {
        g_float_digits_buffer[0] = '-';
        digits = g_float_digits_buffer + 1;
        value = -value;
    } else {
        digits = g_float_digits_buffer;
    }

    if (value >= 1.0) {
        integer_part = floor(value);
        value = value - integer_part;
        while (++integer_count < 163) {
            digit = (int)__ieee754_fmod(integer_part, 10.0);
            /* Encode and emit the digit before the next numeric conversion. */
            do {
                digit_char = digit + '0';
                digits[n] = digit_char;
            } while (0);
            integer_part = (integer_part - (double)digit) * 0.1;
            n++;
            if (integer_part < 1.0)
                break;
        }
        for (digit = 0, right = n - 1; digit < right; digit++, right--) {
            digit_char = digits[digit];
            digits[digit] = digits[right];
            digits[right] = digit_char;
        }
    }
    exponent = n;

    if (exponent == 0) {
        if (format != 'f') {
            if (value != 0) {
                while ((value *= 10.0) < 1.0 && exponent >= -1020)
                    exponent--;
                exponent--;
            }
            if (value >= 1.0) {
                value = value * 0.1;
                precision = precision + 1;
            }
        } else {
            digits[0] = '0';
            n = 1;
        }
    }

    if (exponent < 0) {
        length = precision;
    } else if (format != 'f') {
        length = precision + 1;
    } else {
        length = precision + (exponent > 0 ? exponent : 1);
    }

    tolerance = 5.5511151231257827e-17;
    for (;;) {
        value *= 10.0;
        digit = (int)value;
        value -= (double)digit;
        tolerance *= 10.0;
        if (n >= length || value < tolerance || value > 1.0 - tolerance)
            goto round;
        digits[n++] = digit + '0';
    }
round:
    if (value >= 0.5)
        digit = digit + 1;
    digits[n] = digit + '0';
    n++;
    while (n <= length) {
        digits[n] = '0';
        n++;
    }
    if (RoundDecimalDigits(digits, length + 1) == 0) {
        digits[0] = '1';
        exponent = exponent + 1;
        length = length + 1;
    }
    if (precision_arg != 0) {
        i = 1;
        if (format == 'f' && exponent > 0)
            i = exponent;
        for (n = length; i < n; n--)
            digits[n] = digits[n - 1];
        digits[i] = '.';
    } else {
        length = length - 1;
    }
    if (strip_zeros == 0)
        goto skip;
    while (length != 0 && digits[length] == '0') length--;
    if (digits[length] == '.') length--;
skip:
    if (format != 'f') {
        digits[++length] = format;
        if (exponent >= 0) {
            if (exponent != 0) exponent--;
            digits[++length] = '+';
            if (exponent < 10) digits[++length] = '0';
        } else {
            digits[++length] = '-';
            if (exponent > -10) digits[++length] = '0';
            exponent = -exponent;
        }
        IntegerToAscii(exponent, digits + ++length, 10);
    } else {
        digits[length + 1] = 0;
    }
    return g_float_digits_buffer;
}
