#include "common.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/ui.h"
#include "structs/movie.h"


extern void mem_store_two_floats_through_cell(float x, float y, char *p);


extern volatile unsigned char g_option_toggle_b __attribute__((sda));


void* menu_init_two_sub_objects(void* param_1);


extern unsigned long long option_list_construct(unsigned long long);


extern char *cam_init_object_table_a(char *p);

extern char *cam_init_object_table_d(char *p);

extern char *cam_init_object_table_c(char *p);

/* Updates and positions the page's prompt bar; cross on row 0 toggles an option byte. Returns 1
   when cross is pressed. */
int menu_update_two_part_flags_a(char *page, int buttons)
{
    float *position;

    prompt_bar_update(page + 8);
    position = *(float **)(page + 0x2AC);
    mem_store_two_floats_through_cell(position[0], position[1], page + 8);

    if ((buttons & 0x40) && *(int *)(page + 0x2A8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_sub_object_a(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Updates and positions the page's prompt bar; cross on row 0 toggles an option byte. Returns 1
   when cross is pressed. */
int menu_update_two_part_flags_b(char *page, int buttons)
{
    float *position;

    prompt_bar_update(page + 8);
    position = *(float **)(page + 0x2AC);
    mem_store_two_floats_through_cell(position[0], position[1], page + 8);

    if ((buttons & 0x40) && *(int *)(page + 0x2A8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *menu_init_sub_object_b(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}


/* Updates and positions the page's prompt bar; cross on row 0 toggles an option byte. Returns 1
   when cross is pressed. */
int menu_update_two_part_flags_c(char *page, int buttons)
{
    float *position;

    prompt_bar_update(page + 8);
    position = *(float **)(page + 0x2AC);
    mem_store_two_floats_through_cell(position[0], position[1], page + 8);

    if ((buttons & 0x40) && *(int *)(page + 0x2A8) == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_option_toggle_b = (g_option_toggle_b < 1);
    }

    return (buttons >> 6) & 1;
}

/* Initialize the owner subviews at 8 and 0x 2B 0, then return the supplied owner pointer. */
void* menu_init_two_sub_objects(void* menu)
{
  prompt_bar_construct((int)menu + 8);
  option_list_construct((int)menu + 0x2b0);
  return menu;
}


/* Visits both sub-objects, then hands back the same pointer. */
char *menu_visit_two_sub_objects(char *menu) {
    prompt_bar_construct(menu + 0x8);
    cam_init_object_table_d(menu + 0x2B0);
    return menu;
}


/* Asks the sub-object 8 bytes in for a value and passes it back. */
void menu_get_sub_object_value(char *p)
{
    prompt_bar_draw(p + 8);
}


/* Does nothing. */
void noop_a(void)
{
}


/* Asks the sub-object 16 bytes in for a value and passes it back. */
int sub_object_get_value_near(char *p)
{
    return option_list_get_selected(p + 16);
}

/* Does nothing. */
void stub_l00_noop(void)
{
}

/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

unsigned long stub_l00_return_arg(unsigned long value)
{
  return value;
}


/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
void stub_store_two_floats(float first, float second, float **cell)
{
    (*cell)[0] = first;
    (*cell)[1] = second;
}

extern int item_list_fill(char *p);

/* Asks a sub-object for a value and passes it back. */
int sub_object_get_value_far(char *p)
{
    return item_list_fill(p + 664);
}


/* Return the measured signed-word getter result for the owner subview at 0x 298. */
int sub_object_get_signed_word(unsigned char *owner)
{
    return item_list_get_selected(owner + 0x298);
}

/* Invoke the measured cleanup helper on the owner subview at 0x 298. */
void sub_object_cleanup(unsigned char *owner)
{
    item_list_reset(owner + 0x298);
}


/* Calls a fixed chain of sub-object initialisers at 76-byte steps and returns the base pointer. */
char *sub_object_init_chain(char *p)
{
    cam_init_object_table_a(p);
    cam_init_object_table_a(p + 76);
    cam_init_object_table_a(p + 152);
    cam_init_object_table_a(p + 228);
    cam_init_object_table_a(p + 304);
    cam_init_object_table_a(p + 380);
    cam_init_object_table_d(p + 456);
    cam_init_object_table_d(p + 528);
    cam_init_object_table_c(p + 600);
    cam_init_object_table_d(p + 664);
    cam_init_object_table_d(p + 736);
    cam_init_object_table_d(p + 808);
    cam_init_object_table_d(p + 880);
    cam_init_object_table_d(p + 952);
    return p;
}

/* Calls a fixed chain of sub-object initialisers at 76-byte steps and returns the base pointer. */
char *sub_object_init_chain_copy(char *p)
{
    cam_init_object_table_a(p);
    cam_init_object_table_a(p + 76);
    cam_init_object_table_a(p + 152);
    cam_init_object_table_a(p + 228);
    cam_init_object_table_a(p + 304);
    cam_init_object_table_a(p + 380);
    cam_init_object_table_d(p + 456);
    cam_init_object_table_d(p + 528);
    cam_init_object_table_c(p + 600);
    cam_init_object_table_d(p + 664);
    cam_init_object_table_d(p + 736);
    cam_init_object_table_d(p + 808);
    cam_init_object_table_d(p + 880);
    cam_init_object_table_d(p + 952);
    return p;
}


/* Store the supplied unsigned 32-bit word at owner byte offset 0xB 8. */
void owner_set_word(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0xb8) = value;
  return;
}


/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

unsigned long stub_l00_return_arg_2(unsigned long value)
{
  return value;
}


/* Stores a value in one of the object's fields. */
void object_set_field_first(char *object, int value) {
    *(int *)(object + 0x157C) = value;
}

/* Stores a value in the next field after the one set by the previous function. */
void object_set_field_next(char *object, int value) {
    *(int *)(object + 0x1580) = value;
}


/* Does nothing. */
void stub_l00_noop_2(void)
{
}

extern void text_panel_update_mode(char *p);

/* Asks a sub-object for a value and passes it back. */
void sub_object_get_value_first(char *p)
{
    text_panel_update_mode(p + 0x1D6C);
}

extern void text_panel_draw_scaled(char *p);

/* Asks the same sub-object for a different value and passes it back. */
void sub_object_get_value_second(char *p)
{
    text_panel_draw_scaled(p + 0x1D6C);
}

/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

unsigned long stub_l00_return_arg_3(unsigned long value)
{
  return value;
}

/* The fixed resident address load_forward_resident_address forwards. */
extern char g_str_forward_resident_name[];

extern void func_2A48F0(void *a0, void *a1);

/* Passes a fixed resident address, and the argument, on to the callee. */
void load_forward_resident_address(void *arg)
{
    func_2A48F0(g_str_forward_resident_name, arg);
}


/* Does nothing. */
void stub_l00_noop_3(void)
{
}

/* Return the constant signed integer one. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
int stub_l00_return_one_2(void) {
    return 1;
}


/* Asks a sub-object for a value and passes it back. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
void sub_object_get_value_a(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    mpeg_vibuf_get_free_regions(&dec->input, first, first_size, second, second_size);
}


/* Asks the same sub-object for another value and passes it back. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
void sub_object_get_value_b(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    mpeg_vibuf_add_pending_bytes(&dec->input, first, first_size, second, second_size);
}


/* Asks the same sub-object for yet another value and passes it back. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
void sub_object_get_value_c(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    mpeg_vibuf_get_queued_bytes(&dec->input, first, first_size, second, second_size);
}


/* Does nothing. */
void stub_l00_noop_4(void)
{
}
