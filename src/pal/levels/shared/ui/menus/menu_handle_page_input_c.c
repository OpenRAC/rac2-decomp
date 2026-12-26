#include "include_asm.h"
#include "names.h"

extern int prompt_bar_construct(char *p);

extern void func_0033AE28_2(char *p);
extern void func_L00_00430948_3(char *p, float a, float b);
extern int func_002E5E58_3(int a, int b, int c);

extern void prompt_bar_update_us2 (char *object);
extern void mem_store_two_floats_through_cell (char *object, float x, float y);
extern int snd_play_from_global_bank (int a, int b, int c);


extern void Fc558ca70_FUN_0033AE28(char *p);
extern void Fc558ca70_FUN_0033B018(char *p, float a, float b);
extern int Fc558ca70_FUN_002E5E58(int a, int b, int c);
extern unsigned char g_pal_toggle_flags[] __attribute__((sda));

/* Input handler for the toggle page: moves the selection with the d-pad and flips the selected PAL toggle flag on X. */
int menu_handle_page_input_c_pal(char *object, int buttons)
{
    char *child = object + 8;
    float *pos;
    int choice;

    Fc558ca70_FUN_0033AE28(child);
    pos = *(float **)(object + 0x2DC);
    Fc558ca70_FUN_0033B018(child, pos[0], pos[1]);
    if (buttons & 0x1000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        choice = *(int *)(object + 0x2D8);
        *(int *)(object + 0x2D8) = (choice + 1) % 2;
    } else if (buttons & 0x4000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        choice = *(int *)(object + 0x2D8);
        *(int *)(object + 0x2D8) = (choice + 1) % 2;
    } else if (buttons & 0x40) {
        Fc558ca70_FUN_002E5E58(4, 0, 0);
        switch (*(int *)(object + 0x2D8)) {
        case 0:
            g_pal_toggle_flags[2] = g_pal_toggle_flags[2] == 0;
            break;
        case 1:
            g_pal_toggle_flags[3] = g_pal_toggle_flags[3] == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}


extern int Ffb202470_FUN_0033AB50(char *p);


extern void F5979c03f_FUN_0033AE28 (char *object);
extern void F5979c03f_FUN_0033B018 (char *object, float x, float y);
extern int F5979c03f_FUN_002E5E58 (int a, int b, int c);


extern void *prompt_bar_construct_us2(void *);
extern unsigned long long option_list_construct(void *);


extern void *cam_init_object_table_d(void *);


extern void prompt_bar_draw(char *p);