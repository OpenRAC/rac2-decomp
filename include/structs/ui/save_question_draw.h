#ifndef STRUCTS_UI_SAVE_QUESTION_DRAW_H
#define STRUCTS_UI_SAVE_QUESTION_DRAW_H

#include "common.h"

typedef struct {
    short s[12];
} PromptTextBox;

typedef struct {
    int words[4];
} PromptCornerColors;

typedef struct {
    char reserved00[0x18];
    int left, top, width, height;
} PromptMenuPrefix;

#endif
