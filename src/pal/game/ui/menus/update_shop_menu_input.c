#include "common.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/memcard.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/hero_moby_default.h"
#include "globals/view_params.h"
#include "globals/player_bolts.h"
#include "globals/shop_close_table.h"
#include "globals/shop_preview_data.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"
#include "structs/camera.h"
#include "structs/vector.h"


/* Resident record reached through a fixed core symbol: the retail body keeps
   the base in a register and addresses every field by displacement. */
#ifndef RAC2_T_RESIDENT138180_F2144BF3D
#define RAC2_T_RESIDENT138180_F2144BF3D
#endif


/* Applies the current cutscene camera key and returns its flag byte. */
#include "common.h"
#include "globals/scene_playback_state.h"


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


extern VendorState g_vendor_menu_state;
/* Its address is one `la` (assembler lui/addiu pair), not a split %hi/%lo: retail
   schedules the pair as one insn ahead of dst + 0x220. */
extern PlayerBolts g_player_bolts MACRO_ADDR;

extern int g_shop_right_hold_timer, g_shop_left_hold_timer;
extern int g_shop_prev_buttons __attribute__((sda));
extern int g_item_ammo_counts[];
extern void shop_close_sub_menu_pal(void);

/* Handles the shop menu buttons: scroll up and down, buy or select, and leave. */
void UpdateShopMenuInput_pal(void)
{
    VendorState *state = &g_vendor_menu_state;
    int cost;
    WeaponRow *record;
    if (state->buy_step) return;
    {
        PadState *input = (PadState *)&g_pad_state;
        if ((input->pressed_unmasked & PAD_RIGHT) ||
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
        PadState *input = (PadState *)&g_pad_state;
        VendorState *state;
        if ((input->pressed_unmasked & PAD_LEFT) ||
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
        PadState *input = (PadState *)&g_pad_state;
        VendorState *state;
        if (((input->pressed_unmasked & PAD_CROSS) && !(g_shop_prev_buttons & 0x40) && g_vendor_menu_state.mode != 3) ||
            ((input->pressed_unmasked & PAD_CROSS) && !(g_shop_prev_buttons & 0x40) && g_vendor_menu_state.mode == 3 &&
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
                if (g_vendor_menu_state.models_ready) g_vendor_menu_state.change_step = 1;
                g_vendor_menu_state.buy_step = 1;
                PlayMobySound(0, 17, g_vendor_menu_state.moby);
                goto finish;
rejected:
                PlayMobySound(2, 17, g_vendor_menu_state.moby);
        }
    }
finish:
    if (g_pad_state.pressed_unmasked & PAD_TRIANGLE) shop_close_sub_menu_pal();
}
