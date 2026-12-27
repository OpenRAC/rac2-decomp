#include "common.h"
#include "enums/text_id.h"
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

/* Walks up to 25 records of 10 bytes; for each record whose 16-bit key is non-negative and whose table byte is set, resolves an object through a helper and copies/relocates it with the record's 16-bit length, capping the destination table at 25 entries. */
/* Copies each listed block of data into the object it belongs to when the level is set up. */
void level_copy_data_blocks_to_objects(char *table)
{
    int i = 0;

    if (i < *(int *)table) {
        int absolute_flag = 1;
        char *data_cursor = table + 8;
        char *record_cursor = table + 4;

        do {
            Moby *owner = record_find_by_id(*(short *)(record_cursor + 0xE), *(short *)(record_cursor + 0xC));
            if (owner != 0) {
                char *dest;
                if (*(short *)(record_cursor + 0xA) == absolute_flag)
                    dest = (char *)(*(int *)record_cursor + (int)owner);
                else
                    dest = (char *)(*(int *)record_cursor + (int)owner->pvars);
                mem_copy_aligned(dest, data_cursor, *(unsigned short *)(record_cursor + 8));
            }
            i++;
            data_cursor += 16;
            record_cursor += 16;
        } while (i < *(int *)table);
    }
}

extern char g_level_checkpoint_mobys_l00[];

/* Applies the level data blocks from the standard table. */
void level_apply_data_blocks(void)
{
    level_copy_data_blocks_to_objects(g_level_checkpoint_mobys_l00);
}

extern int g_level_sound_count __attribute__((sda));

extern int g_level_sounds_alt __attribute__((sda));

extern int g_global_sound_count_alt __attribute__((sda));

extern char g_sound_slots[];

extern int AllocateSoundVoice(char *a0, int a1, int a2, int a3, int a4);

/* Shared slot table: the first free record of a 112-byte table is filled with the index and the
 * caller's value; returns the record number, or -1 when the index is out of range. */
/* Starts a sound or effect in a free slot and remembers its index, returning the slot or -1. */
int snd_start_in_slot(int index, int flags, void *moby)
{
    int slot;
    char *record;

    if (g_level_sounds_alt == 0)
        return -1;
    index = index + g_global_sound_count_alt;
    if (index >= g_level_sound_count)
        return -1;
    slot = AllocateSoundVoice((char *)(g_level_sounds_alt + index * 32), flags, moby, 0, 1024);
    if (slot >= 0) {
        record = g_sound_slots + slot * 112;
        *(int *)(record + 0x88) = moby;
        *(short *)(record + 0x7E) = index;
    }
    return slot;
}

/* Same slot table as snd_start_in_slot, but with the caller's own record: the helper gets the
 * slot's record, the value goes in at 0x40 and the helper's second value becomes the fifth
 * argument; the record's index word is written at 126 and the value word at 140. */
/* Starts a sound or effect from a given table entry, filling a free slot and returning it or -1. */
int snd_start_from_table_entry(int index, int flags, void *emitter, int volume)
{
    int slot;
    char *record;

    if (index >= g_level_sound_count)
        return -1;
    if (index == 0xFFFFFFFF) {
        return -1;
    } else {
        slot = AllocateSoundVoice((char *)(g_level_sounds_alt + index * 32), flags, 0, emitter + 0x40, volume);
        if (slot >= 0) {
            record = g_sound_slots + slot * 112;
            *(int *)(record + 0x8C) = emitter;
            *(short *)(record + 0x7E) = index;
        }
        return slot;
    }
}

/* Builds a slot index out of three weight/kind arguments and fills the same 112-byte record as
 * above; the record's value word comes from the fifth argument, the helper's from the sixth. */
/* Works out a table entry from three small values, then starts it in a free slot, returning the slot or -1. */
int snd_start_from_weights(int set_index, int pair_index, int variant, int flags, struct Moby *moby, int volume)
{
    int index;
    int sum;
    int slot;
    char *record;

    if (set_index == 0xFFFFFFFF)
        return -1;
    sum = set_index * 4 + pair_index * 2;
    sum += variant;
    index = sum + g_global_sound_count_alt;
    if (index >= g_level_sound_count)
        return -1;
    slot = AllocateSoundVoice((char *)(g_level_sounds_alt + index * 32), flags, moby, 0, volume);
    if (slot >= 0) {
        record = g_sound_slots + slot * 112;
        *(int *)(record + 0x88) = moby;
        *(short *)(record + 0x7E) = index;
    }
    return slot;
}

extern KeyValueEntry g_sound_lookup_table[];

/* Table search: walks the 8-byte records of g_sound_lookup_table until the key is
 * found or the -1 terminator is met, and stores the record's index and value. */
void resolve_lookup_record(Query *query)
{
    int i = 0;

    if (g_sound_lookup_table[0].key != -1 && g_sound_lookup_table[0].key != query->key) {
        do {
            i++;
        } while (g_sound_lookup_table[i].key != -1 && g_sound_lookup_table[i].key != query->key);
    }
    query->index = i;
    query->value = g_sound_lookup_table[i].value;
}

/* Sets the reverb and marks what changed, so that only this goes to the sound chip. */
/* rac1-decomp src/overlays/shared/requested_state_changes.c: set_reverb() */
void snd_set_reverb(int owner, int type, int depth, int delay, int feedback) {
    SoundVoices *voices = &g_sound_state_params;
    voices->reverb_owner = (SoundUpdater *)owner;
    if (voices->reverb_type != type) {
        voices->reverb_type = type;
        voices->reverb_commands |= REVERB_NEW_TYPE;
    }
    if (voices->reverb_depth != depth) {
        voices->reverb_depth = depth;
        voices->reverb_commands |= REVERB_AUTO;
    }
    if (voices->reverb_delay != delay || voices->reverb_feedback != feedback) {
        voices->reverb_feedback = feedback;
        voices->reverb_delay = delay;
        voices->reverb_commands |= REVERB_NEW_DELAY;
    }
}

/* Stores a number at an address unless the address is empty. */
void mem_store_int_if_not_null(int value, long address) {
    int *target = (int *)(int)address;
    if (target != 0)
        *target = value;
}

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

/* Updates a pickup that glows and can be used when Ratchet stands close, or is riding the vehicle. */
void pickup_update_interactive(Moby *object) {
    Vec4 position;
    Vec4 offset;
    Vec4 angles;
    PickupVars *private = object->pvars;
    char **slot;
    int index;
    short key;
    char *spawn;
    unsigned int shade;
    int available;
    if (!g_current_game_mode_l00) ship_update_parts(object);
    if ((unsigned char)object->in_view) {
        ((unsigned char *)private)[0xE] = (unsigned char)((unsigned char *)private)[0xE] + 2;
        key = g_robot_part_ids_c_l00[(g_ship_parts_shown >> 4) & 1];
        for (index = 0; g_ship_parts_l00[index]; index++) {
            slot = g_ship_parts_l00 + index;
            if (((Moby *)g_ship_parts_l00[index])->oclass == key) {
                shade = (int)(FastCos(IntToFloat((unsigned char)((unsigned char *)private)[0xE] - 128) * 0.024543693f) * 50.0f) + 140;
                *(unsigned int *)(*slot + 0x78) = shade | (shade << 8) | (shade << 16);
                *(unsigned short *)(*slot + 0x34) |= 0x10;
                break;
            }
        }
        gfx_register_overlay_draw_callback(render_environment_mapped_object, object);
        if (vec_distance_xy(object->position, g_camera_l00.pos) < 32.0f)
            gfx_add_draw_callback_first(gfx_draw_ground_shadow, object);
    }
    if (private->unk_0C != 0) {
        if (fast_vec_dist(object->position, &g_hero_position) > 6.1f && !HERO_RIDING_D54())
            private->unk_0C = 0;
    } else {
        if (vec_distance_xy(object->position, &g_hero_position) < 8.0f || HERO_RIDING_D54()) {
            if (fast_vec_dist(object->position, &g_hero_position) < 6.0f || HERO_RIDING_D54())
                private->unk_0C = 1;
        }
    }
    if (object->flags & MOBY_HIDDEN) private->unk_0C = 0;
    if (private->unk_0C) {
        available = TryClaimNotice(2, TEXT_ENTER_SHIP, 1) != 0;
        if ((g_pad_state.pressed & PAD_TRIANGLE) && available) {
            offset.q = 0;
            angles.q = 0;
            offset.f[0] = 1.48f;
            offset.f[1] = 2.64f;
            angles.f[0] = -0.021118486f;
            angles.f[1] = 0.0588176f;
            angles.f[2] = 1.2252212f;
            matrix_mul_vec3(&position, &offset, object->rot_rows);
            FastVecAdd(&position, &position, object->position);
            position.f[2] = coll_probe_ground_height_below(&position, 0, 0.5f);
            angles.f[2] = FastAddRotations(angles.f[2], object->rot[2]);
            spawn = (char *)((u8 *)&g_hero_moby_default + 0x70);
            qcopy(spawn, &position);
            qcopy(spawn + 0x10, &angles);
            level_release_matching_resource(2);
            *(short *)(spawn - 0x4A) = 0;
            g_pickup_request_pending = 1;
        }
    }
}

extern int load_start_disc_read(int value, char *target);

extern s16 snd_pump_music_and_disc_read(int value);

extern ScenePlaybackState g_scene_playback_state_l00;

extern DiscTable g_disc_table;

/* Same body as load_queue_level_data_chunk: compares two words of a 332-byte-stride table and calls the
 * two helpers when the entry ahead is greater; returns 1. */
/* Moves to the next cutscene chunk if it holds data, and starts it playing. */
int cutscene_start_next_chunk(int index)
{
    int next_index = index + 1;
    ScenePlaybackState *sequence = &g_scene_playback_state_l00;
    DiscTable *base = &g_disc_table;
    int *table = base->scenes[0].chunks;
    int row_offset = sequence->selected * 332;
    int hold = sequence->destination;
    int next_offset = next_index * 4;
    int current = *(int *)((char *)table + (row_offset + index * 4));
    int following = *(int *)((char *)table + (next_offset + row_offset));

    row_offset = following - current;
    if (row_offset > 0) {
        load_start_disc_read(hold, (char *)(current + base->scene_base));
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}

extern unsigned short g_state_flag_one;

/* Sets a flag to 1. */
void state_set_flag_one(void) {
    g_state_flag_one = 1;
}

#define NOT_SDA __attribute__((section(".data")))

extern void *level_libc_state_b NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Returns a stored pointer value as a number. */
void *state_get_stored_pointer_value(void) {
    return (int)level_libc_state_b;
}

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036BE28);

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036C9AC);

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036C9D4);

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036D274);

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036D29C);

/* Original assembly: $at as a working register (lw $at,off($a0)) and lui $ra in the return delay slot. */
ASM_FUNC("asm/levels", func_L00_0036EF40);

/* Original assembly: $at as a working register and trapping add/addi; the compiler cannot emit them. */
ASM_FUNC("asm/levels", set_shrub_color);

/* Does nothing and returns 0. */
unsigned int stub_return_zero_4_l00(void)
{
    return 0;
}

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

/* Runs the level's tick chain once: the three-argument engine reset, a gate on the resident
 * word and the boot flag, then the subsystem updates and the resident object's callback. */
/* Runs one frame of the main update steps, then calls the update function of the level object. */
void update_puzzle_frame(void)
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
    subtitle_update_state_machine();
}

/* Empty function that does nothing. */
void stub_nop_l00(void)
{
}

extern int g_menu_dispatch_mode;

/* Dispatch on a mode word: mode 1 goes through the recording wrapper, the other modes replay. */
/* Picks what to do for the current mode of the menu. */
void menu_dispatch_by_mode(void)
{
    switch (g_menu_dispatch_mode) {
    case 0:
        UpdateShopMenuInput();
        break;
    case 1:
        menu_call_update();
        break;
    case 2:
        UpdateShopMenuInput();
        break;
    case 3:
        UpdateShopMenuInput();
        break;
    }
}

extern void UpdateShopMenuInput(void);

/* Calls the menu update function. */
void menu_call_update(void) {
    UpdateShopMenuInput();
}

/* Draws the selected-item panel, its value and label, and the top counter. */
void DrawSelectedItemInfoPanel(void) {
    PanelColors colors;
    char text[256];
    VendorState *model = &g_vendor_menu_state_l00;
    int index = model->selected;
    colors = g_menu_panel_colors;
    g_menu_call_state_words[1] = 0;
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, (int)(g_pal_aspect_scale_l00 * 51.0f + 0.5f),
                  192, (int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, (int)(g_pal_aspect_scale_l00 * 51.0f + 0.5f),
                  -192, (int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, (int)(g_pal_aspect_scale_l00 * 243.0f + 0.5f),
                  192, -(int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, (int)(g_pal_aspect_scale_l00 * 243.0f + 0.5f),
                  -192, -(int)(g_pal_aspect_scale_l00 * 96.0f + 0.5f), colors.word);
    text_draw_right_aligned_medium(270, (int)(g_pal_aspect_scale_l00 * 218.0f + 0.5f), 0x80F0F0F0ULL,
                  (unsigned char *)GetLocalizedString(TEXT_COST_RARITANIUM), -1);
    text_format_number_with_separators(text, g_vendor_menu_state_l00.rows.ship_parts[index].price);
    text_draw_medium(270, (int)(g_pal_aspect_scale_l00 * 218.0f + 0.5f), 0x80F0F0F0ULL, text, -1);
    text_draw_centered_medium(g_screen_width >> 1, (int)(g_pal_aspect_scale_l00 * 277.0f + 0.5f), 0x80F0F0F0ULL,
                  g_vendor_menu_state_l00.rows.ship_parts[index].name, -1);
    colors.word[3] = 0x60F0F0B0;
    colors.word[2] = 0x60F0F0B0;
    colors.word[1] = 0x60F0F0B0;
    colors.word[0] = 0x60F0F0B0;
    text_format_number_with_separators(text, g_bolt_count);
    text_draw_right_aligned_small(444, 17, 0x80FFFFFFULL, text, -1);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA2, 3), 458, (int)(g_pal_aspect_scale_l00 * 15.0f + 0.5f),
                  32, (int)(g_pal_aspect_scale_l00 * 32.0f + 0.5f), colors.word);
}

/* Draws the selected purchase prompt, quantity, total price and bolt icon. */
void DrawVendorPurchasePanel(void) {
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
            text_draw_window_medium(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_HOW_MANY), -1);
            sprintf(text, g_str_menu_value_format, g_menu_call_number);
            copy.y = (short)((float)(copy.top + 40) * g_pal_aspect_scale_l00 + 0.5f);
            text_draw_window_medium(&copy, 0x80F0F0F0ULL, text, -1);
            sprintf(text, g_str_number_plain_format, (unsigned int)g_menu_call_number *
                g_weapon_table_l00[g_item_slot_to_record[model->rows.items[model->selected].item]].round_price);
            text_draw_right_aligned_medium(256, (int)(g_pal_aspect_scale_l00 * 180.0f + 0.5f), 0x80F0F0F0ULL, text, -1);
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
    text_draw_window_medium(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(message), -1);
    return;
no_money:
    text_draw_window_medium(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
}

/* The call must reach the compiler's builtin: its argument setup order differs from a plain call. */
extern void *memset(void *, int, unsigned int);

/* Draws the confirmation prompt, with another message and layout when the price is affordable. */
void DrawPurchaseAffordabilityPrompt(void) {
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
        text_draw_window_medium(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_PURCHASE), -1);
    } else {
        text_draw_window_medium(&copy, 0x80F0F0F0ULL, (unsigned char *)GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
    }
}

/* Empty function that does nothing. */
void stub_nop_2_l00(void)
{
}
