#include "common.h"
#include "structs/voice.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/ui.h"
#include "globals/player_bolts.h"
#include "structs/vendor.h"

/* Resident record reached through a fixed core symbol: the retail body keeps
   the base in a register and addresses every field by displacement. */
#ifndef RAC2_T_RESIDENT138180_F2144BF3D
#define RAC2_T_RESIDENT138180_F2144BF3D
#endif

/* Applies the current cutscene camera key and returns its flag byte. */
#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"

/* The table of contents read into 0x14B540: a base sector, then sector/size pairs, two per
   entry. The extent of the pairs is not known, so the buffer stays incomplete. */
typedef struct { int sector; int size; } TocFile;
typedef struct {
    int header;
    int base;
    TocFile files[0];
} Toc;
#define TOC_002F5D40 ((Toc *)g_disc_table)

#undef TOC_002F5D40

/* Plays the current FMV (g_movie_size, set up by mpeg_begin_movie_playback). With no stream it shows the
   message and ends the movie state. Otherwise it uploads the two movie textures into display
   slot 2, sets the slot's TEX0 word, waits for the sound streams to idle, then decodes frames into
   the two 64-aligned buffers until the stream or the scripted frame list ends, loading each
   chunk's sector and size from the table of contents. Finally it restores the texture, clears
   the slot and either chains the next scene or returns to the game. */
typedef unsigned long long U64_5FB8;
/* GetSelectedShopItemPrice: the copied records have the measured 0xE0-byte extent. */
typedef union {
    VecQuad raw[14];
    struct { char prefix[0x80]; int value; char tail[0x5C]; } fields;
} F6510Record;

extern VendorState g_vendor_menu_state;

extern PlayerBolts g_player_bolts MACRO_ADDR;

extern int g_shop_right_hold_timer, g_shop_left_hold_timer;
extern int g_shop_prev_buttons __attribute__((sda));
extern int g_item_ammo_counts[];
extern void shop_close_sub_menu_us2(void);

typedef struct { char pad[0x1C4]; int buttons; } Input_93;
/* Handles the shop menu buttons: scroll up and down, buy or select, and leave. */
void UpdateShopMenuInput_us2(void)
{
    VendorState *state = &g_vendor_menu_state;
    int cost;
    WeaponRow *record;
    if (state->buy_step) return;
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        if ((input->buttons & 0x2000) ||
                (g_shop_right_hold_timer >= 16 && g_shop_right_hold_timer % 10 == 1)) {
            if (state->row_scroll < 57) {
                int moved = 0;
                if (state->selected < state->row_count - 1) {
                    ++state->selected;
                    moved = 1;
                }
                if (moved) {
                    if (state->models_ready) {
                        int animation = 3;
                        if (state->mode != 2) animation = 1;
                        state->change_step = animation;
                    }
                    state->row_scroll += 56;
                    PlayMobySound(1, 17, state->moby);
                    if (state->ammo_hud != -1) {
                        if (state->mode == 0)
                            set_animation_parameter(state->ammo_hud, 0);
                    }
                    g_vendor_menu_state.ammo_hud = -1;
                }
            }
        }
    }
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        VendorState *state;
        if ((input->buttons & 0x8000) ||
                (g_shop_left_hold_timer >= 16 && g_shop_left_hold_timer % 10 == 1)) {
            state = &g_vendor_menu_state;
            if (state->row_scroll >= -56) {
                int moved = 0;
                if (state->selected > 0) {
                    --state->selected;
                    moved = 1;
                }
                if (moved) {
                    if (state->models_ready) {
                        int animation = 3;
                        if (state->mode != 2) animation = 1;
                        state->change_step = animation;
                    }
                    state->row_scroll -= 56;
                    PlayMobySound(1, 17, state->moby);
                    if (state->ammo_hud != -1) {
                        if (state->mode == 0)
                            set_animation_parameter(state->ammo_hud, 0);
                    }
                    g_vendor_menu_state.ammo_hud = -1;
                }
            }
        }
    }
    {
        Input_93 *input = (Input_93 *)&g_pad_state;
        VendorState *state;
        if (((input->buttons & 0x40) && !(g_shop_prev_buttons & 0x40) && g_vendor_menu_state.mode != 3) ||
            ((input->buttons & 0x40) && !(g_shop_prev_buttons & 0x40) && g_vendor_menu_state.mode == 3 &&
             g_vendor_menu_state.rows.armor[g_vendor_menu_state.selected].price != 0)) {
                state = &g_vendor_menu_state;
                if (state->mode == 0) {
                    int stride = sizeof(VendorItemRow);
                    int *kinds = &state->rows.items[0].is_ammo;
                    if (*(int *)((char *)kinds + state->selected * stride) == 0) {
                        cost = GetSelectedShopItemPrice();
                        if ((*(int *)&g_player_bolts) >= cost) goto activate;
                    }
                    if (*(int *)((char *)kinds + state->selected * stride) != 1) goto rejected;
                    {
                        int id = state->rows.items[state->selected].item;
                        int owned = g_item_ammo_counts[id];
                        record = (char *)&g_weapon_table[g_item_slot_to_record[id]];
                        if (owned >= record->max_ammo) goto rejected;
                    }
                    if ((*(int *)&g_player_bolts) < record->round_price) goto rejected;
                }
activate:
                {
                    VendorState *active = &g_vendor_menu_state;
                    if (active->models_ready) active->change_step = 1;
                    active->buy_step = 1;
                    PlayMobySound(0, 17, active->moby);
                    goto finish;
                }
rejected:
                PlayMobySound(2, 17, g_vendor_menu_state.moby);
        }
    }
finish:
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) shop_close_sub_menu_us2();
}

extern void UpdateShopMenuInput_us2(void);
