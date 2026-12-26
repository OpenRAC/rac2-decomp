#ifndef GLOBALS_SPARK_BANK_H
#define GLOBALS_SPARK_BANK_H
#include "common.h"

/* The record of g_spark_bank: SparkBank bank. */
typedef struct SparkBank {
    /* 0x000 */ u8 pad_000[0xD4];
    /* 0x0D4 */ u8 *bank;
} SparkBank;

#endif
