typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#include "names.h"





/* Resident shared table reached through $gp (small-data symbol). */
extern f32 g_prompt_menu_data[2] __attribute__((sda));

extern void *func_00336E40_1(void *);

extern void *func_00336DA8_1(s32, void *);

extern void func_0033ABD8_1(u8 *, void *, f32 *);

extern char *func_00288FB8_1(s32);

extern void func_0033B050_1(u8 *, void *, void *, void *);

extern void func_0033B030_1(u8 *, f32, f32, f32, f32, f32, f32);

extern void func_0033B0A8_1(u8 *, f32);

extern int menu_handle_page_input_a(u8 *, s32);

/* Sets up a menu with a button prompt bar, its labels and position, then runs its first update. */
void prompt_menu_init(u8 *self, void *arg) {
    u8 *prompt;
    void *textA, *textB, *textC;
    *(void **)self = arg;
    if (arg != 0) {
        void *owner = func_00336E40_1(arg);
        void *allocation = func_00336DA8_1(16, owner);
        *(void **)(self + 684) = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = self + 8;
    ((f32 *)*(void **)(self + 684))[0] = 255.0f;
    ((f32 *)*(void **)(self + 684))[1] = 195.0f;
    func_0033ABD8_1(prompt, arg, g_prompt_menu_data);
    textA = func_00288FB8_1(11667);
    textB = func_00288FB8_1(11598);
    textC = func_00288FB8_1(11599);
    func_0033B050_1(prompt, textA, textB, textC);
    func_0033B030_1(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    func_0033B0A8_1(prompt, 0.2f);
    *(s32 *)(self + 680) = 0;
    menu_handle_page_input_a(self, 0);
}
