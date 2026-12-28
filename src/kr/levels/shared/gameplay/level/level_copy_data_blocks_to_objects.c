#include "common.h"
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
extern void subtitle_update_state_machine_kr(void);

/* Runs one frame of the main update steps, then calls the update function of the level object. */
void update_puzzle_frame_kr(void)
{
    Moby *object;

    SetBackgroundColor(0, 0, 0);
    if (g_level_game_mode == GAME_MODE_PLAY && (g_save_menu_flags & SAVE_FLAG_CARD_REMOVED)) {
        if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0) == 0)
            return;
    }
    if (stub_return_zero_4_any_3() != 0)
        return;
    game_reset_frame_counters();
    UpdateSoundVoices();
    part_update_all();
    level_count_active_records();
    object = g_level_update_object;
    object->update(object);
    game_update_idle_frame_counters();
    subtitle_update_state_machine_kr();
}

extern int g_menu_dispatch_mode;

/* Picks what to do for the current mode of the menu. */
void menu_dispatch_by_mode_kr(void)
{
    switch (g_menu_dispatch_mode) {
    case 0:
        UpdateShopMenuInput_kr();
        break;
    case 1:
        menu_call_update_kr();
        break;
    case 2:
        UpdateShopMenuInput_kr();
        break;
    case 3:
        UpdateShopMenuInput_kr();
        break;
    }
}

extern void UpdateShopMenuInput(void);
extern void UpdateShopMenuInput_kr(void);

/* Calls the menu update function. */
void menu_call_update_kr(void) {
    UpdateShopMenuInput_kr();
}

/* The call must reach the compiler's builtin: its argument setup order differs from a plain call. */

