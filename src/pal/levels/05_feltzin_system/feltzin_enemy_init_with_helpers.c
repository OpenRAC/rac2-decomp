#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinEnemyInitWithHelpersVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0xE4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
} FeltzinEnemyInitWithHelpersVars;

extern void func_306630(char *dst, char *src, char *src2);
extern char *feltzin_helper_create(char *a0, int a1);
extern float func_332B50(float a, float b);
extern float func_332C18(void);
extern void func_33B330(char *dst, float a, float b, float c);
extern char *func_379CA0(char *object);
extern void func_37AEC0(char *object, int flag);
extern int g_feltzin_challenge_state[];
extern char *g_feltzin_enemy_table __attribute__((sda));

/* Sets up a new enemy: starts it at a random spot around its spawn point and creates its two helper objects when needed. */
void feltzin_enemy_init_with_helpers_pal(Moby *obj)
{
    FeltzinEnemyInitWithHelpersVars *state = obj->pvars;
    char *effect_rec;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    effect_rec = func_379CA0(obj);
    *(int *)(effect_rec + 0x148) = 5;
    func_37AEC0(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    state->unk_274 = -1;
    state->unk_180 = 5.0f;
    state->unk_268 = 0;
    radius = func_332B50(0.0f, *(float *)table);
    angle_a = func_332C18();
    angle_b = func_332C18();
    func_33B330(obj->position, radius, angle_a, angle_b);
    func_306630(obj->position, table + 0x30, obj->position);
    if (*(int *)(effect_rec + 0x110) == 1) {
        state->unk_26C = feltzin_helper_create(obj, 0);
        state->unk_270 = feltzin_helper_create(obj, 1);
    } else {
        state->unk_26C = 0;
        state->unk_270 = 0;
    }
    obj->scale = 0.02f;
}

