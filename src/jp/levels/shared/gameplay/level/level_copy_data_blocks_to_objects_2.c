#include "common.h"
#include "enums/text_id_jp.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "globals/scene_playback_state.h"
#include "globals/hero_moby_default.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/font_window.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/text.h"
#include "game/ui.h"
#include "globals/sound_state_params.h"
#include "structs/disc_table.h"
#include "structs/vendor.h"
#include "structs/voice.h"
extern void shop_draw_purchase_affordability_prompt_jp(void);
extern void text_draw_window_small_l00_jp(void *layout, u64 style, void *text, int length);
extern void shop_draw_vendor_purchase_panel_jp(void);
extern void text_draw_right_aligned_small_l00_jp(int, int y, u64 style, void *text, int length);

/* The private data of the object, as far as this file uses it. */
typedef struct PickupVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s16 unk_0C;
} PickupVars;

extern int g_menu_call_number __attribute__((sda));
extern int g_player_bolts __attribute__((sda));
extern char g_str_menu_value_format[7];
extern char g_str_number_plain_format[3];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, char *, ...);
extern int GetSelectedShopItemPrice(void);

/* Layouts measured from the selected-item panel. */
typedef struct { unsigned int word[4]; } PanelColors;
extern PanelColors g_menu_panel_colors;
extern VendorState g_vendor_menu_state_l00;
extern float g_pal_aspect_scale_l00 __attribute__((sda));
extern int g_menu_call_state_words[] __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern int g_bolt_count __attribute__((sda));

extern void mem_copy_aligned(char *target, char *base, int len);

typedef struct {
    short key;
    short index;
    int value;
} Query;

typedef struct {
    int key;
    int value;
} KeyValueEntry;

extern SoundStateParams g_sound_state_params[];

extern char g_level_checkpoint_mobys_l00[];

extern int g_level_sound_count __attribute__((sda));

extern int g_level_sounds_alt __attribute__((sda));

extern int g_global_sound_count_alt __attribute__((sda));

extern char g_sound_slots[];

extern int AllocateSoundVoice(char *a0, int a1, int a2, int a3, int a4);

typedef struct {
    /* 0x00 */ u8 pad_00[0x7E];
    /* 0x7E */ s16 index;
    /* 0x80 */ u8 pad_80[0x8];
    /* 0x88 */ s32 moby;
} SndStartInSlotRecord;

typedef struct {
    /* 0x00 */ u8 pad_00[0x7E];
    /* 0x7E */ s16 index;
    /* 0x80 */ u8 pad_80[0xC];
    /* 0x8C */ s32 emitter;
} SndStartFromTableEntryRecord;

typedef struct {
    /* 0x00 */ u8 pad_00[0x7E];
    /* 0x7E */ s16 index;
    /* 0x80 */ u8 pad_80[0x8];
    /* 0x88 */ s32 moby;
} SndStartFromWeightsRecord;

extern KeyValueEntry g_sound_lookup_table[];

/* Sets the reverb and marks what changed, so that only this goes to the sound chip. */

typedef void (*DrawCallback)(void *);
extern int g_current_game_mode_l00 __attribute__((sda));
extern char *g_ship_parts_l00[];
extern short g_robot_part_ids_c_l00[2] MACRO_ADDR;
extern unsigned int g_ship_parts_shown __attribute__((sda));
extern CameraSystem g_camera_l00;
extern char g_hero_position[];

extern HeroMobyDefault g_hero_moby_default;
extern int g_pickup_request_pending __attribute__((sda));
extern void ship_update_parts(void *);
/* gfx_add_draw_callback_third in level 0; its address differs in levels 8, 9, 19 and 30. */
extern void gfx_draw_ground_shadow(void *);
extern int TryClaimNotice(int, int, int);
extern int level_release_matching_resource(int);

/* The hero's current vehicle (+0x2BC) is class 0xD54 and not in state 253 or 254. An inline
   function reading the pointer once compiles differently (964 bytes); retail matches the
   expression repeated at each use. */
#define HERO_VEHICLE (*(unsigned char **)(g_hero_position + 0x2BC))
#define HERO_RIDING_D54() \
    (HERO_VEHICLE && *(short *)(HERO_VEHICLE + 0xAA) == 0xD54 && \
     (unsigned char)HERO_VEHICLE[0x20] != 254 && (unsigned char)HERO_VEHICLE[0x20] != 253)

extern int load_start_disc_read(int value, char *target);

extern s16 snd_pump_music_and_disc_read(int value);

extern ScenePlaybackState g_scene_playback_state_l00;

extern DiscTable g_disc_table;

extern unsigned short g_state_flag_one;

#define NOT_SDA __attribute__((section(".data")))

extern void *level_libc_state_b NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
/* Original assembly: $at as a working register and trapping add/addi; the compiler cannot emit them. */
extern unsigned int g_save_menu_flags __attribute__((sda));

/* The level's own resident word and resident object: each place resolves its own value from
 * the retail bytes (0x001A8F00 and 0x001AC0C0 in 00_aranos_tutorial), so both are sda. */
extern int g_level_game_mode __attribute__((sda));

extern Moby *g_level_update_object __attribute__((sda));

extern void game_reset_frame_counters(void);

extern s32 UpdateSoundVoices(void);

extern void level_count_active_records(void);

/* The tick gate's callee is a neighbouring local function in six of the programs. */
extern unsigned int stub_return_zero_4_any_3(void);

extern void game_update_idle_frame_counters(void);

extern void subtitle_update_state_machine(void);

extern int g_menu_dispatch_mode;

extern void UpdateShopMenuInput(void);

/* Draws the selected purchase prompt, quantity, total price and bolt icon. */
void shop_draw_vendor_purchase_panel_jp(void) {
    FontWindow copy;
    /* This 24-byte workspace becomes the four-color array after drawing text. */
    union { FontWindow layout; unsigned int colors[4]; } seed;
    char text[256];
    VendorState *model = &g_vendor_menu_state_l00;
    int index;
    int message;
    unsigned short unit_price;
    if (model->buy_step == 0) return;
    memset(&seed.layout, 0, 24);
    seed.layout.top = 120;
    seed.layout.bottom = (short)(g_pal_aspect_scale_l00 * 200.0f + 0.5f);
    seed.layout.left = 160;
    seed.layout.right = 352;
    seed.layout.x = 256;
    seed.layout.y = (short)(g_pal_aspect_scale_l00 * 160.0f + 0.5f);
    seed.layout.text_width = 184;
    seed.layout.text_height = (short)(g_pal_aspect_scale_l00 * 72.0f + 0.5f);
    seed.layout.line_height = 16;
    seed.layout.flags = 3;
    copy = seed.layout;
    index = model->selected;
    if (model->rows.items[index].is_ammo == 1) {
        int selected_id = model->rows.items[index].item;
        unit_price = g_weapon_table_l00[g_item_slot_to_record[selected_id]].round_price;
        if ((int)unit_price <= g_player_bolts) {
            copy.flags = 1;
            copy.y = (short)((float)(copy.top + 12) * g_pal_aspect_scale_l00 + 0.5f);
            text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_HOW_MANY), -1);
            sprintf(text, g_str_menu_value_format, g_menu_call_number);
            copy.y = (short)((float)(copy.top + 40) * g_pal_aspect_scale_l00 + 0.5f);
            text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, text, -1);
            sprintf(text, g_str_number_plain_format, (unsigned int)g_menu_call_number *
                g_weapon_table_l00[g_item_slot_to_record[model->rows.items[model->selected].item]].round_price);
            text_draw_right_aligned_small_l00_jp(256, (int)(g_pal_aspect_scale_l00 * 180.0f + 0.5f), 0x80F0F0F0ULL, text, -1);
            seed.colors[0] = 0x60F0F0B0;
            seed.colors[1] = 0x60F0F0B0;
            seed.colors[2] = 0x60F0F0B0;
            seed.colors[3] = 0x60F0F0B0;
            hud_draw_sprite_gradient(GetIconFrame(0x7567, 0), 260, (int)(g_pal_aspect_scale_l00 * 180.0f + 0.5f),
                          16, (int)(g_pal_aspect_scale_l00 * 16.0f + 0.5f), seed.colors);
            return;
        }
        message = 0x1128;
    } else {
        if (g_player_bolts >= GetSelectedShopItemPrice()) {
            copy.flags = 1;
            copy.y = (short)((float)(copy.top + 6) * g_pal_aspect_scale_l00 + 0.5f);
            message = 0x1129;
        } else goto no_money;
    }
    text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(message), -1);
    return;
no_money:
    text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
}

/* The call must reach the compiler's builtin: its argument setup order differs from a plain call. */
extern void *memset(void *, int, unsigned int);

/* Draws the confirmation prompt, with another message and layout when the price is affordable. */
void shop_draw_purchase_affordability_prompt_jp(void) {
    FontWindow copy;
    FontWindow layout;
    VendorState *model = &g_vendor_menu_state_l00;
    int top;
    float scale;
    if (model->buy_step == 0) return;
    memset(&layout, 0, sizeof(layout));
    top = 314;
    scale = g_pal_aspect_scale_l00;
    layout.top = (short)(scale * 120.0f + 0.5f);
    layout.bottom = (short)(scale * top + 0.5f);
    layout.left = top;
    layout.right = 486;
    layout.x = 400;
    layout.y = (short)(scale * 217.0f + 0.5f);
    layout.text_width = 164;
    layout.text_height = (short)(scale * 186.0f + 0.5f);
    layout.line_height = 16;
    layout.flags = 3;
    copy = layout;
    if (g_player_bolts >= model->rows.armor[model->selected].price) {
        copy.flags = 1;
        copy.y = (short)((float)(copy.top + 40) * scale + 0.5f);
        text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_PURCHASE), -1);
    } else {
        text_draw_window_small_l00_jp(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
    }
}
