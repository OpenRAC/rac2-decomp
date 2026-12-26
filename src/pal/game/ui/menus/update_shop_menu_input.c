#include "common.h"
#include "structs/voice.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"

extern void UpdateViewContext(void);


/* Resident record reached through a fixed core symbol: the retail body keeps
   the base in a register and addresses every field by displacement. */
#ifndef RAC2_T_RESIDENT138180_F2144BF3D
#define RAC2_T_RESIDENT138180_F2144BF3D
#endif

extern PadState g_pad_state;


/* Applies the current cutscene camera key and returns its flag byte. */
#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"


extern void UpdateViewContext(void);


/* The table of contents read into 0x14B540: a base sector, then sector/size pairs, two per
   entry. The extent of the pairs is not known, so the buffer stays incomplete. */
typedef struct { int sector; int size; } TocFile;
typedef struct {
    int header;
    int base;
    TocFile files[0];
} Toc;
#define TOC_002F5D40 ((Toc *)D_0014B540)


#undef TOC_002F5D40


/* Plays the current FMV (D_001B220C, set up by func_002F5E20). With no stream it shows the
   message and ends the movie state. Otherwise it uploads the two movie textures into display
   slot 2, sets the slot's TEX0 word, waits for the sound streams to idle, then decodes frames into
   the two 64-aligned buffers until the stream or the scripted frame list ends, loading each
   chunk's sector and size from the table of contents. Finally it restores the texture, clears
   the slot and either chains the next scene or returns to the game. */
typedef unsigned long long U64_5FB8;
extern void resident_msg_box_init_short_alt(int, int);
/* func_002F6510: the copied records have the measured 0xE0-byte extent. */
typedef union {
    VecQuad raw[14];
    struct { char prefix[0x80]; int value; char tail[0x5C]; } fields;
} F6510Record;
extern u8 g_item_slot_to_record[];

extern WeaponRow g_weapon_table[];
typedef struct { char pad[0x140]; int rows[96][4]; int count; } F73StateType;
extern F73StateType D_0021F240_rows __asm__("D_0021F240");


/* 0x40-byte block that func_002DE990 saves and restores whole. */
typedef struct { char pad0[0x20]; short level; char pad22[0x1E]; } Settings;
extern Settings g_player_bolts MACRO_ADDR;
extern int PlayMobySound(int, int, void *);
extern void resident_msg_box_init_short_alt(int, int);

extern int g_shop_right_hold_timer, g_shop_left_hold_timer;
extern int g_shop_prev_buttons __attribute__((sda));
extern int g_item_ammo_counts[];
extern void set_animation_parameter(int, unsigned int);
extern int GetSelectedShopItemPrice(void);
extern void shop_close_sub_menu_pal(void);

typedef struct { int id, kind; int fields[4]; } ShopRow_93;
typedef struct {
    char pad0[0x28]; char *moby; char pad2C[0x24];
    int mode; char pad54[0x18]; int scroll;
    char pad70[8]; int handle; char pad7C[4]; int selected;
    int busy; int animated; char pad8C[4]; int animation;
    char pad94[0xAC]; ShopRow_93 rows[64]; int count;
} ShopInput_93;
extern ShopInput_93 F93State __asm__("D_0021F240");
typedef struct { char pad[0x1C4]; int buttons; } Input_93;
/* Handles the shop menu buttons: scroll up and down, buy or select, and leave. */
void UpdateShopMenuInput_pal(void)
{
    ShopInput_93 *state = &F93State;
    int cost;
    char *record;
    if (state->busy) return;
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        if ((input->buttons & 0x2000) ||
                (g_shop_right_hold_timer >= 16 && g_shop_right_hold_timer % 10 == 1)) {
            if (state->scroll < 57) {
                int moved = 0;
                if (state->selected < state->count - 1) {
                    ++state->selected;
                    moved = 1;
                }
                if (moved) {
                    if (state->animated) {
                        int animation = 3;
                        if (state->mode != 2) animation = 1;
                        state->animation = animation;
                    }
                    state->scroll += 56;
                    PlayMobySound(1, 17, state->moby);
                    if (state->handle != -1) {
                        if (state->mode == 0)
                            set_animation_parameter(state->handle, 0);
                    }
                    F93State.handle = -1;
                }
            }
        }
    }
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        ShopInput_93 *state;
        if ((input->buttons & 0x8000) ||
                (g_shop_left_hold_timer >= 16 && g_shop_left_hold_timer % 10 == 1)) {
            state = &F93State;
            if (state->scroll >= -56) {
                int moved = 0;
                if (state->selected > 0) {
                    --state->selected;
                    moved = 1;
                }
                if (moved) {
                    if (state->animated) {
                        int animation = 3;
                        if (state->mode != 2) animation = 1;
                        state->animation = animation;
                    }
                    state->scroll -= 56;
                    PlayMobySound(1, 17, state->moby);
                    if (state->handle != -1) {
                        if (state->mode == 0)
                            set_animation_parameter(state->handle, 0);
                    }
                    F93State.handle = -1;
                }
            }
        }
    }
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        ShopInput_93 *state;
        if (((input->buttons & 0x40) && !(g_shop_prev_buttons & 0x40) && F93State.mode != 3) ||
            ((input->buttons & 0x40) && !(g_shop_prev_buttons & 0x40) && F93State.mode == 3 &&
             *(int *)((char *)&F93State + 0x144 + F93State.selected * 12) != 0)) {
                state = &F93State;
                if (state->mode == 0) {
                    int stride = sizeof(ShopRow_93);
                    int *kinds = &state->rows[0].kind;
                    if (*(int *)((char *)kinds + state->selected * stride) == 0) {
                        cost = GetSelectedShopItemPrice();
                        if ((*(int *)&g_player_bolts) >= cost) goto activate;
                    }
                    if (*(int *)((char *)kinds + state->selected * stride) != 1) goto rejected;
                    {
                        int id = state->rows[state->selected].id;
                        int owned = g_item_ammo_counts[id];
                        record = (char *)&g_weapon_table[g_item_slot_to_record[id]];
                        if (owned >= *(unsigned short *)(record + 0x8E)) goto rejected;
                    }
                    if ((*(int *)&g_player_bolts) < *(unsigned short *)(record + 0x88)) goto rejected;
                }
activate:
                {
                    ShopInput_93 *active = &F93State;
                    if (active->animated) active->animation = 1;
                    active->busy = 1;
                    PlayMobySound(0, 17, active->moby);
                    goto finish;
                }
rejected:
                PlayMobySound(2, 17, F93State.moby);
        }
    }
finish:
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) shop_close_sub_menu_pal();
}

extern void UpdateShopMenuInput_pal(void);


