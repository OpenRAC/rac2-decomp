#include "common.h"
#include "structs/ui.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "structs/disc_table.h"
#include "structs/movie.h"

extern char *func_L00_0042BCF8_1(void *p);

extern int hud_construct(void *p);

extern char *func_L00_0042BFF8_7(void *p);

extern void *text_panel_shutdown(void *p);

extern char *F476e86a4_FUN_00335E10(char *p);

extern void F476e86a4_FUN_003364C8(char *p, int a, int b);

extern void F476e86a4_FUN_00336508(char *p, int a, int b);

extern void F476e86a4_FUN_00336CE0(char *p, int a);

/* Qwen draft (branch qwen/autonomy, 56f9a59b), checked by tools/check.py */
void text_panel_update_mode(int);

/* Qwen draft (branch qwen/autonomy, 576906e6), checked by tools/check.py */
void text_panel_draw_scaled(int);

extern char F45821cfb_D_001C2740[];

extern void F45821cfb_FUN_00282C88(char *);

extern char F0a76d85b_D_001B5200[];

extern void F0a76d85b_FUN_00283360(char *p);

extern void F0a76d85b_FUN_00279D18(void);

extern void UpdateItemStatusHud(void *);
extern void resident_update_bolt_counter(void);

/* lot15 -- first CALL-BEARING body: the call family is now open. */
extern void RotateThreadReadyQueue(s32);

/* lot15 -- two twins of the first call-bearing body (same form, 32 bytes).
   The matched wrappers use a `nop` delay slot and return 1; the slot alone does not establish the callee parameter list. */
extern void snd_close_movie_sound();

extern void snd_StartMovieSound(s32, s32, s32, s32, s32);

extern s32 snd_ResetMovieSound(void);

extern s32 snd_UpdateMovieADPCM(s32, s32);

extern volatile unsigned int g_mpeg_field_flag __attribute__((sda));

typedef struct { int pos; int used; int size; } Ring;

extern void *ui_return_self(void *);
extern void image_table_relocate(void *);
extern void pool_init_cells(void *, int, void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern DiscTable g_disc_table;
extern char *choice_list_construct(void *);
extern void *weapon_screen_construct(void *);
extern char *gadget_screen_construct(void *);
extern char *item_screen_construct(void *);
extern char *quick_select_screen_construct(void *);
extern char *list_screen_construct(void *);
extern void *mission_screen_construct(void *);
extern char *map_screen_construct(void *);
extern char *planet_screen_construct(void *);
extern u8 *tab_screen_construct(void *);
extern u8 *item_list_screen_construct(void *);
extern char *help_log_screen_construct(void *);
extern u8 *small_grid_construct(void *);
extern void *direction_list_construct(void *);
extern char *popup_construct(void *);
extern char *controls_screen_construct(void *);
extern char *camera_screen_construct(void *);
extern char *helpdesk_screen_construct(void *);
extern char *sound_screen_construct(void *);
extern char *subtitles_screen_construct(void *);
extern char *progressive_scan_screen_construct(void *);
extern char *widescreen_screen_construct(void *);
extern unsigned long long option_list_construct(void *);
extern char *list_menu_construct(void *);
extern char *small_list_menu_construct(void *);
extern char *vibration_screen_construct(void *);
extern char *single_toggle_d_construct(void *);
extern char *single_toggle_e_construct(void *);
extern void *list_page_construct(void *);
extern void *circle_menu_construct(void *);
extern void hud_parts_init(void *, void *, void *);
extern void choice_list_init(void *, void *);
extern void weapon_screen_init(void *, void *);
extern void gadget_screen_init(void *, void *);
extern void item_screen_init(void *, void *);
extern void quick_select_screen_init(void *, void *);
extern void list_screen_init(void *, void *);
extern void small_grid_init(void *, void *);
extern void mission_screen_init(void *, void *);
extern void tab_screen_init(void *, void *);
extern void item_list_screen_init(void *, void *);
extern void map_screen_init(void *, void *);
extern void planet_screen_init(void *, void *);
extern void help_log_screen_init(void *, void *);
extern void direction_list_init(void *);
extern void circle_menu_init(void *, void *);
extern void controls_screen_init(void *, void *);
extern void camera_screen_init(void *, void *);
extern void popup_init(void *, void *);
extern void helpdesk_screen_init(void *, void *);
extern void sound_screen_init(void *, void *);
extern void subtitles_screen_init(void *, void *);
extern void progressive_scan_screen_init(void *, void *);
extern void widescreen_screen_init(void *, void *);
extern void small_list_menu_init(void *, void *);
extern void list_menu_init(void *, void *);
extern void vibration_screen_init(void *, void *);
extern void single_toggle_d_init(void *, void *);
extern void single_toggle_e_init(void *, void *);
extern void list_page_init(void *, void *);

/* Initializes 26 consecutive item records and the trailing menu components, then returns the
   original buffer. */
unsigned char *hud_parts_construct(UiHudParts *parts)
{
    unsigned char *item;
    int i;

    for (i = 25, item = parts; i != -1; i--) {
        func_L00_0042BCF8_1(item);
        item += 72;
    }
    func_L00_0042BCF8_1(&parts->extra_bar);
    hud_construct(&parts->hud);
    func_L00_0042BFF8_7(&parts->icon);
    text_panel_shutdown(&parts->help_box);
    text_panel_shutdown(&parts->message_box);
    return parts;
}

/* Does nothing. */
void menu_noop_hook(void)
{
}

/* Moves one radial menu item to a screen position, sets its alpha and draws it. */
void radial_menu_place_item(UiHudParts *menu, int index, int x, int y, int alpha)
{
    UiBar *item = &menu->bars[index];
    float *position;
    char *vtable;

    position = (float *)F476e86a4_FUN_00335E10(item);
    position[0] = (float)x;
    position = (float *)F476e86a4_FUN_00335E10(item);
    position[1] = (float)y;
    F476e86a4_FUN_003364C8(item, alpha, alpha);
    F476e86a4_FUN_00336508(item, alpha, alpha);
    F476e86a4_FUN_00336CE0(item, alpha << 24);
    vtable = item->base.vtable;
    (*(void (**)(char *))(vtable + 12))((char *)item + *(short *)(vtable + 8));
}

/* Updates a part of the HUD stored inside this object. */
void hud_update_subobject_primary(int hud)
{
  text_panel_update_mode(&((UiHudParts *)hud)->help_box);
}

/* Draws the text panel at +0x1D6C scaled. */
void hud_update_subobject_alt(UiHudParts *hud)
{
  text_panel_draw_scaled(&hud->help_box);
  return;
}

/* Returns the object it was given, unchanged. */
void *menu_return_object_unchanged(UiHudParts *object) {
    return object;
}

/* Clears the menu memory block and sets up every menu screen inside it. */
char *ui_init(UiState *menu_block)
{
    int i;
    int used_size;
    char *block_end;
    int *words = (int *)menu_block->cells;
    UiPool *pool;
    UiHudParts *level_parts;
    UiChoiceList *page_menu;
    UiWeaponScreen *item_grid_menu;
    UiGadgetScreen *selection_menu;
    UiItemScreen *grid_menu;
    UiQuickSelectScreen *radial_menu;
    UiListScreen *list_screen;
    UiMissionScreen *mission_screen;
    UiMapScreen *map_screen;
    UiPlanetScreen *info_panel;
    UiTabScreen *tab_menu;
    UiItemListScreen *item_menu;
    UiHelpLogScreen *simple_page;
    UiSmallGrid *small_grid_menu;
    UiDirectionList *entry_list;
    UiPopup *popup;
    UiToggleScreen *two_toggle_menu;
    UiToggleScreen *four_option_menu;
    UiToggleScreen *prompt_menu;
    UiSoundScreen *audio_menu;
    UiToggleScreen *single_toggle_a;
    UiToggleScreen *screen_adjust_menu;
    UiToggleScreen *onoff_menu;
    UiOptionList *attach_list_menu;
    UiListMenu *list_menu;
    UiSmallListMenu *small_list_menu;
    UiToggleScreen *single_toggle_c;
    UiToggleScreen *single_toggle_d;
    UiToggleScreen *single_toggle_e;
    UiListPage *list_page;
    UiCircleMenu *title_screen;
    for (i = 0x86F; i != -1; i--) {
        words[0] = 0; words[1] = 0; words[2] = 0; words[3] = 0;
        words += 4;
    }
    pool = &menu_block->pool;
    ui_return_self(pool);
    level_parts = &menu_block->hud;
    hud_parts_construct(level_parts);
    page_menu = &menu_block->choice_list;
    choice_list_construct(page_menu);
    item_grid_menu = &menu_block->weapon_screen;
    weapon_screen_construct(item_grid_menu);
    selection_menu = &menu_block->gadget_screen;
    gadget_screen_construct(selection_menu);
    grid_menu = &menu_block->item_screen;
    item_screen_construct(grid_menu);
    radial_menu = &menu_block->quick_select_screen;
    quick_select_screen_construct(radial_menu);
    list_screen = &menu_block->list_screen;
    list_screen_construct(list_screen);
    mission_screen = &menu_block->mission_screen;
    mission_screen_construct(mission_screen);
    map_screen = &menu_block->map_screen;
    map_screen_construct(map_screen);
    info_panel = &menu_block->planet_screen;
    planet_screen_construct(info_panel);
    tab_menu = &menu_block->tab_screen;
    tab_screen_construct(tab_menu);
    item_menu = &menu_block->item_list_screen;
    item_list_screen_construct(item_menu);
    simple_page = &menu_block->help_log_screen;
    help_log_screen_construct(simple_page);
    small_grid_menu = &menu_block->small_grid;
    small_grid_construct(small_grid_menu);
    entry_list = &menu_block->direction_list;
    direction_list_construct(entry_list);
    popup = &menu_block->popup;
    popup_construct(popup);
    two_toggle_menu = &menu_block->controls_screen;
    controls_screen_construct(two_toggle_menu);
    four_option_menu = &menu_block->camera_screen;
    camera_screen_construct(four_option_menu);
    prompt_menu = &menu_block->helpdesk_screen;
    helpdesk_screen_construct(prompt_menu);
    audio_menu = &menu_block->sound_screen;
    sound_screen_construct(audio_menu);
    single_toggle_a = &menu_block->subtitles_screen;
    subtitles_screen_construct(single_toggle_a);
    screen_adjust_menu = &menu_block->progressive_scan_screen;
    progressive_scan_screen_construct(screen_adjust_menu);
    onoff_menu = &menu_block->widescreen_screen;
    widescreen_screen_construct(onoff_menu);
    attach_list_menu = &menu_block->option_list;
    option_list_construct(attach_list_menu);
    list_menu = &menu_block->list_menu;
    list_menu_construct(list_menu);
    small_list_menu = &menu_block->small_list_menu;
    small_list_menu_construct(small_list_menu);
    single_toggle_c = &menu_block->vibration_screen;
    vibration_screen_construct(single_toggle_c);
    single_toggle_d = &menu_block->toggle_screen_d;
    single_toggle_d_construct(single_toggle_d);
    single_toggle_e = &menu_block->toggle_screen_e;
    single_toggle_e_construct(single_toggle_e);
    list_page = &menu_block->list_page;
    list_page_construct(list_page);
    title_screen = &menu_block->circle_menu;
    circle_menu_construct(title_screen);
    used_size = 0x3F490;
    block_end = (char *)menu_block + used_size;
    g_ui[0] = menu_block;
    *(char **)&menu_block->end = (char *)(((int)block_end + 3) & -4);
    menu_block->size = used_size;
    load_read_disc_with_pause(menu_block->images, g_disc_table.menu_images.sector + g_disc_table.menu_base, g_disc_table.menu_images.size);
    image_table_relocate(menu_block->images);
    pool_init_cells(pool, 16, menu_block->cells, 0x8700);
    hud_parts_init(level_parts, menu_block, pool);
    menu_block->draw = 0;
    menu_block->update = 0;
    menu_block->wheel_alpha = 0;
    menu_block->unk_3F358 = 0;
    choice_list_init(page_menu, pool);
    weapon_screen_init(item_grid_menu, pool);
    gadget_screen_init(selection_menu, pool);
    item_screen_init(grid_menu, pool);
    quick_select_screen_init(radial_menu, pool);
    list_screen_init(list_screen, pool);
    small_grid_init(small_grid_menu, pool);
    mission_screen_init(mission_screen, pool);
    tab_screen_init(tab_menu, pool);
    item_list_screen_init(item_menu, pool);
    map_screen_init(map_screen, pool);
    planet_screen_init(info_panel, pool);
    help_log_screen_init(simple_page, pool);
    direction_list_init(entry_list);
    circle_menu_init(title_screen, pool);
    controls_screen_init(two_toggle_menu, pool);
    camera_screen_init(four_option_menu, pool);
    popup_init(popup, pool);
    controls_screen_init(two_toggle_menu, pool);
    camera_screen_init(four_option_menu, pool);
    helpdesk_screen_init(prompt_menu, pool);
    sound_screen_init(audio_menu, pool);
    subtitles_screen_init(single_toggle_a, pool);
    progressive_scan_screen_init(screen_adjust_menu, pool);
    widescreen_screen_init(onoff_menu, pool);
    option_list_init(attach_list_menu, pool);
    small_list_menu_init(small_list_menu, pool);
    list_menu_init(list_menu, pool);
    vibration_screen_init(single_toggle_c, pool);
    single_toggle_d_init(single_toggle_d, pool);
    single_toggle_e_init(single_toggle_e, pool);
    list_page_init(list_page, pool);
    menu_block->preview = 0;
    menu_block->update_hook = 0;
    menu_block->draw_hook = 0;
    memset(menu_block->hooks, 0, 32);
    memset(menu_block->late_hooks, 0, 256);
    return menu_block;
}

/* The retail caller passes an owner to both setup helpers; these bodies use resident state. */
/* Sets the light directions and colors used by the menus. */
void hud_init_lighting_colors(void *owner)
{
    float *lighting = (float *)F45821cfb_D_001C2740;

    lighting[224] = 0.4f;
    lighting[225] = 0.8f;
    lighting[226] = 1.2f;
    lighting[227] = 0;
    lighting[228] = 0.577f;
    lighting[229] = 0.577f;
    lighting[230] = -0.577f;
    lighting[231] = 0;
    F45821cfb_FUN_00282C88((char *)&lighting[232]);
    F45821cfb_FUN_00282C88((char *)&lighting[236]);
}

/* Resets some menu drawing values to zero. */
void hud_reset_render_state(void *owner)
{
    char *state = F0a76d85b_D_001B5200;

    *(int *)(state + 0x140) = 0;
    *(int *)(state + 0x144) = 0;
    *(int *)(state + 0x148) = 0;
    F0a76d85b_FUN_00283360(state + 880);
    F0a76d85b_FUN_00279D18();
}

/* The two "slot" sub-objects of a level object: each holds an index into the
   entry table, and the entry gives the packet the slot writes to. */

typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x3f];
    u32 *f48[8];
} EntryTable;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[2];
    u8 f13;
    u8 pad14[8];
    u32 f1c[8];
} Entry;

/* Links two menu slots to their picture data so they can be drawn. */
void menu_attach_slot_packets(char *menu)
{
    char *slots_address = menu + 0xC00;
    Moby *slots = (Moby *)slots_address;

    stub_empty_16(slots_address, 0);
    MobyAnimAdvance(slots_address);
    if (slots->seq != 0xFF) {
        EntryTable *table = slots->pclass;
        Entry *entry = table->f48[slots->seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->frame], (long long)menu, table->f08);
        slots->cur_frame_data = menu;
    }
    if (slots->next_seq != 0xFF) {
        EntryTable *table = slots->pclass;
        Entry *entry = table->f48[slots->next_seq];
        u32 *target = (u32 *)((char *)&entry->f1c[entry->f10] + entry->f13 * 4);
        evaluate_moby_anim_pose(target, entry->f1c[slots->next_frame], (long long)(menu + 0x600), table->f08);
        slots->next_frame_data = menu + 0x600;
    }
    refresh_moby_spatial_bounds(slots_address);
}

extern volatile int g_screen_offset_x __attribute__((sda));
extern volatile int g_screen_offset_y __attribute__((sda));
extern char g_shadowed_sprite_packet[];
extern char *g_render_list_tail[] __attribute__((sda));
/* Draws a menu sprite twice, first shifted for a shadow, then in place. */
void gfx_draw_shadowed_sprite(void *unused, char *sprite)
{
    char *packet = g_shadowed_sprite_packet;
    *(int *)(packet + 0x20) = g_screen_offset_x + *(short *)(sprite + 0xB4);
    *(int *)(packet + 0x24) = g_screen_offset_y + *(short *)(sprite + 0xB6);
    FastMemCopy(g_render_list_tail[0], packet, 48);
    g_render_list_tail[0] += 48;
    tex_upload_object_textures(sprite, 1);
    *(int *)(packet + 0x20) = g_screen_offset_x;
    *(int *)(packet + 0x24) = g_screen_offset_y;
    FastMemCopy(g_render_list_tail[0], packet, 48);
    g_render_list_tail[0] += 48;
}

/* Starts the movie sound transfer. */
void mpeg_start_decoder_dma(void) {
    RotateThreadReadyQueue(1);
}

extern char *g_movie_player_state[] __attribute__((sda));
extern int mpeg_is_audio_primed(u8 *);

/* Tells whether the movie sound buffer has filled up enough. */
int mpeg_is_audio_buffer_full(void) {
    return mpeg_is_audio_primed((u8 *)(g_movie_player_state[0] + 0xD9100));
}

extern char g_str_mpeg_debug_value[];
extern void STUB_printf(void *, int);

/* Passes a number on to a debug print helper. */
void mpeg_set_debug_value(int value) {
    STUB_printf(g_str_mpeg_debug_value, value);
}

extern char *g_movie_player_state[] __attribute__((sda));
extern void mpeg_update_audio_if_active(int *);

/* Keeps the movie sound playing if it is active. */
void proceedAudio(void) {
    mpeg_update_audio_if_active((int *)(g_movie_player_state[0] + 0xD9100));
}


/* Resets the movie sound transfer and reports success. */
/* rac1-decomp src/game/movie/videodec.c: videoDecSetStream() */
int mpeg_reset_audio_dma(VideoDec *dec, int type, int number, int (*callback)(void *, void *, void *), void *arg) {
    snd_close_movie_sound(dec, type, number, (int)callback, (int)arg);
    return 1;
}


/* Starts playing the movie sound. */
/* rac1-decomp src/game/movie/audiodec.c: audioDecStart() */
void mpeg_start_audio_playback(AudioDec *audio) {
    snd_StartMovieSound(audio->iop_data, audio->iop_size / AUDIO_BLOCK * AUDIO_BLOCK, audio->unk_5C, audio->header.rate,
                        audio->header.channels);
    audio->state = AUDIO_PLAYS;
}

/* Stops the movie sound and clears its counters. */
/* rac1-decomp src/game/movie/audiodec.c: audioDecReset() */
void mpeg_stop_audio_playback(volatile AudioDec *audio) {
    snd_ResetMovieSound();
    audio->unk_5C = 0;
    audio->state = AUDIO_WAITS_FOR_HEADER;
    audio->header_bytes = 0;
    audio->put = 0;
    audio->count = 0;
    audio->total_bytes = 0;
    audio->sent_bytes = 0;
    audio->unk_58 = 0;
}


/* Returns the two regions (address and length) where new movie sound data can be written: the
   rest of the header while it is incomplete, then the free space of the ring buffer. */
/* rac1-decomp src/overlays/shared/audio_buffer_spans.c: SplitAudioBufferSpans() */
void mpeg_get_audio_write_pointers(AudioDec *audio, unsigned char **first, int *first_size, unsigned char **second,
                           int *second_size) {
    if (audio->state == AUDIO_WAITS_FOR_HEADER) {
        if (audio->mode != AUDIO_HAS_NO_HEADER) {
            *first = (unsigned char *)audio + (audio->header_bytes + (int)&((AudioDec *)0)->header);
            *first_size = sizeof(SoundStreamHeader) - audio->header_bytes;
            *second = audio->data;
            *second_size = audio->size;
        } else {
            *first = audio->data;
            *first_size = audio->size;
            *second = 0;
            *second_size = 0;
        }
    } else {
        int free = audio->size - audio->count;
        int put = audio->put;
        if (audio->size - put >= free) {
            *first = audio->data + put;
            *first_size = free;
            *second = 0;
            *second_size = 0;
        } else {
            *first = audio->data + put;
            *first_size = audio->size - audio->put;
            *second = audio->data;
            *second_size = free - (audio->size - audio->put);
        }
    }
}

/* Records that bytes were written to the movie sound decoder: completes the 40-byte header
   first, then advances the ring buffer. Returns the total number of ring buffer bytes written. */
/* rac1-decomp src/game/movie/audiodec.c: audioDecEndPut() */
void audioDecEndPut(AudioDec *audio, int bytes) {
    if (audio->state == AUDIO_WAITS_FOR_HEADER) {
        if (audio->mode != AUDIO_HAS_NO_HEADER) {
            int used;
            {
                int missing = sizeof(SoundStreamHeader) - audio->header_bytes;
                missing = missing < bytes ? missing : bytes;
                used = missing;
            }
            audio->header_bytes += used;
            if (audio->header_bytes >= (int)sizeof(SoundStreamHeader))
                audio->state = AUDIO_FILLS;
            bytes -= used;
        } else {
            audio->state = AUDIO_FILLS;
        }
    }
    audio->size = audio->size / AUDIO_BLOCK * AUDIO_BLOCK;
    audio->put = (audio->put + bytes) % audio->size;
    audio->count += bytes;
    audio->total_bytes += bytes;
}

/* Tells whether at least 0x1000 bytes of sound have been sent to the sound chip. */
s32 mpeg_is_audio_primed(u8 *decoder) { return *(s32 *)(decoder + 0x50) >= 0x1000; }

extern void mpeg_send_audio_blocks(void *);

/* Sends movie sound data if the player is running. */
void mpeg_update_audio_if_active(int *object) {
    if (object[0] != 0)
        mpeg_send_audio_blocks(object);
}

/* What sce_sif_set_dma takes. */
typedef struct SifTransfer {
    int src;
    int dst;
    int size;
    int mode;
} SifTransfer;

/* Sends one block of sound data to the sound chip and waits until it is done. */
/* rac1-decomp src/game/movie/audiodec.c: sendToSPU() */
void mpeg_send_audio_block_to_spu(AudioDec *audio, unsigned char *data, int size, int place) {
    SifTransfer transfer;
    unsigned int id;
    FlushCache(0);
    transfer.src = (int)data;
    transfer.dst = audio->iop_data;
    transfer.size = size;
    transfer.mode = 0;
    while ((id = sceSifSetDma(&transfer, 1)) == 0) {
    }
    while (sceSifDmaStat(id) >= 0) {
    }
    snd_UpdateMovieADPCM(size, place);
}

/* sendADPCM(_AudioDec *) */
extern s32 g_movie_audio_buffer __attribute__((section(".sdata")));
extern s32 snd_GetMovieNAX(void);

/* Feeds the movie sound data to the sound chip in blocks, one per channel. */
void mpeg_send_audio_blocks(void *decoder_ptr) {
    s32 *decoder = decoder_ptr;
    s32 free_bytes = 0;
    s32 remaining, i, copied;
    u8 *src;
    u8 *dst;

    switch (decoder[0]) {
    case 1:
        if (decoder[15] < 0x1000)
            return;
        free_bytes = 0x1000 - decoder[20];
        break;
    case 2:
        free_bytes = (snd_GetMovieNAX() - decoder[24]) & 0xFFF;
        break;
    case 3:
        return;
    default:
        break;
    }
    while (free_bytes >= 0x400 && decoder[15] >= decoder[6] * 1024) {
        remaining = free_bytes - 0x400;
        for (i = 0; i < decoder[6]; i++) {
            copied = 0;
            src = (u8 *)decoder[13] + (decoder[14] - decoder[15] + decoder[16]) % decoder[16];
            src += i * decoder[7];
            dst = (u8 *)g_movie_audio_buffer;
            do {
                s32 k;
                for (k = 0; k < decoder[7]; k++) {
                    *dst++ = *src++;
                    copied++;
                }
                src += decoder[7] * (decoder[6] - 1);
            } while (copied < 0x400);
            if (decoder[24] + 0x400 == 0x1000)
                ((u8 *)g_movie_audio_buffer)[0x3F1] = 3;
            if (decoder[24] == 0) {
                u8 *p = (u8 *)g_movie_audio_buffer;
                p[1] = 6;
                p[0x11] = 2;
            }
            mpeg_send_audio_block_to_spu((u8 *)decoder, g_movie_audio_buffer, 0x400, (i << 12) + decoder[24]);
        }
        free_bytes = remaining;
        decoder[15] -= decoder[6] * 1024;
        decoder[24] = (decoder[24] + 0x400) % 0x1000;
        decoder[20] += 0x400;
    }
}

extern int sceGsSyncV(int);
extern int g_widescreen_flag __attribute__((sda));
extern volatile int g_mpeg_field_wait_flag[] __attribute__((sda));
extern volatile int g_mpeg_vblank_count[] __attribute__((sda));

/* Waits for the right screen field, then lets the movie start showing frames. */
void mpeg_wait_for_field_start(int value)
{
    while (sceGsSyncV(0) == value && g_widescreen_flag == 0) {}
    g_mpeg_field_wait_flag[0] = 1;
    g_mpeg_vblank_count[0] = 0;
}

/* A19-sda-scalar-store-16 freshly exact-verified under family reservation */
/* Clears a movie flag. */
void mpeg_clear_flag(void) { g_mpeg_field_flag = 0; }

/* Copies a chunk of movie sound data into the sound buffer. */
int mpeg_copy_packet_to_audio_buffer(void *unused, int *packet, char *read_buffer)
{
    char *first_address;
    int first_count;
    char *second_address;
    int second_count;
    Ring *ring = (Ring *)(read_buffer + 0x50000);
    char *source = (char *)packet[2] + 4;
    char *buffer_end = read_buffer + ring->size;
    int length = packet[3] - 4;
    int first_size, second_size, copied;

    if (source >= buffer_end)
        source -= ring->size;
    first_size = buffer_end - source;
    if (length < first_size)
        first_size = length;
    second_size = length - first_size;
    mpeg_get_audio_write_pointers((s32 *)(g_movie_player_state[0] + 0xD9100), (s32 *)&first_address, &first_count, (s32 *)&second_address, &second_count);
    copied = mpeg_copy_split_buffer(first_address, first_count, second_address, second_count, source, first_size, read_buffer, second_size);
    audioDecEndPut((s32 *)(g_movie_player_state[0] + 0xD9100), copied);
    return copied > 0;
}


/* Sets up an empty read buffer. */
/* rac1-decomp src/game/movie/readbuf.c: readBufCreate() */
void readBufCreate(char *buffer) {
    ReadBufState *state = &((ReadBuf *)buffer)->state;
    state->size = READ_BUF_SIZE;
    state->put = 0;
    state->count = 0;
}

/* Does nothing. */
void mpeg_noop_read_buffer_hook(void)
{
}

/* Returns the number of free bytes in the read buffer and, if there are any, stores the address
   to write at. */
/* rac1-decomp src/game/movie/readbuf.c: readBufBeginPut() */
int readBufBeginPut(char *buffer, char **out) {
    ReadBufState *state = &((ReadBuf *)buffer)->state;
    int free = state->size - state->count;
    if (free)
        *out = buffer + state->put;
    return free;
}

/* Records that the given number of bytes was written to the read buffer, limited to the free
   space. */
/* rac1-decomp src/game/movie/readbuf.c: readBufEndPut() */
int readBufEndPut(char *buffer, int bytes) {
    ReadBufState *state = &((ReadBuf *)buffer)->state;
    int size = state->size;
    int count = state->count;
    int put = state->put;
    int added = size - count;
    if (bytes < added)
        added = bytes;
    state->put = (put + added) % size;
    state->count = count + added;
    return added;
}

/* Returns the number of bytes waiting in the read buffer and, if there are any, stores the
   address of the oldest one. */
/* rac1-decomp src/game/movie/readbuf.c: readBufBeginGet() */
int readBufBeginGet(char *buffer, char **out) {
    ReadBufState *state = &((ReadBuf *)buffer)->state;
    if (state->count)
        *out = buffer + ((state->put - state->count + state->size) % state->size);
    return state->count;
}

/* Removes up to the given number of bytes from the read buffer and returns how many were
   removed. */
/* rac1-decomp src/game/movie/readbuf.c: readBufEndGet() */
int readBufEndGet(char *buffer, int bytes) {
    ReadBufState *state = &((ReadBuf *)buffer)->state;
    int used = state->count;
    int count = used;
    if (used > bytes)
        used = bytes;
    state->count = count - used;
    return used;
}

/* Sets the movie stream's start (probably a disc sector) at +4 and its length in bytes at +0.
   Always returns 1. */
s32 mpeg_set_read_buffer_range(u8 *stream, s32 start, s32 length) { *(s32 *)(stream + 0x4) = start; *(s32 *)stream = length; return 1; }
