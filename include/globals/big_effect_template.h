#ifndef GLOBALS_BIG_EFFECT_TEMPLATE_H
#define GLOBALS_BIG_EFFECT_TEMPLATE_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_big_effect_template, g_small_effect_template: big template in effect spawn. */
typedef struct BigEffectTemplate {
    /* 0x000 */ Vec4 unk_000;
    /* 0x010 */ s8 rest[64];
} BigEffectTemplate;

#endif
