#include "names.h"
/* func_PAL_0026EC50, the PAL copy of func_0026EDE8 (src/game/system/run_boot_title_loop.c), the boot title
 * loop: it reads the boot archive from disc, waits on the memory-card state machine while the
 * loading screens show, unpacks the archive tables, then runs front-end frames by state
 * D_001A8BB0 until D_001A8B84 is set. The same C, where:
 *   - the memory-card screens are per language: func_PAL_0026E928 takes the image from
 *     D_PAL_001A7D08 or D_PAL_001A7D20, indexed by the language byte D_001A7BB0[4] (the index
 *     the template already uses for the resource tables); both tables are read through $gp
 *     (SDATA), the language byte with the absolute macro load;
 *   - the frame counts are scaled for 50 Hz (119 -> 99, 61 -> 51, 29 -> 24, 44 -> 36, 24 -> 20,
 *     1800 -> 1500) and the movie is 448 lines high instead of 416;
 *   - the table unpacking skips table 1;
 *   - the main loop calls func_PAL_0026E780 before func_00284EA8;
 *   - case 3 has no idle timeout, and the idle count of the main loop is a local of its own
 *     (one variable for both counts gives `frames` and `state` each other's saved register).
 *
 * A unit of its own for -fcall-used-hi1 -fcall-used-lo1 -fcall-used-accum1 (config/cflags.txt),
 * the template unit's flags, allowed by the lead maintainer (2026-11-07). Patch 0055
 * (r5900-no-second-hilo) fixes HI1/LO1/ACCUM1, which lowers loop.c's hoisting threshold from 64
 * to 61; retail's memory-card wait loop hoists &D_00138180, D_PAL_001A7D08 and -4 into $fp, $s7
 * and $s6. The three flags restore the unpatched register count for this unit only.
 *
 * What else it takes (as in the template):
 *   - Memcard() keeps its pointer in a local: without it the wait loop's exit test is at most
 *     LOOP_TEST_THRESHOLD (30) insns at jump1, jump.c copies it in front of the loop, the copy
 *     jumps into the body and loop.c ignores the loop (multiple entry points). Retail enters the
 *     loop with `b` to its test at the bottom.
 *   - func_00288AA0 and func_00288BE8 return values (as their definitions do): the call_value
 *     ends $v0's life, so the D_001A7478 store has fewer sched2 dependents than the a0 move and
 *     reorg puts it into the jal slot ($gp form).
 *   - D_001B1840 and D_001A7200 are scalars: a fixed scalar does not conflict with a varying
 *     struct reference, so the table index chains and the T1 tick accumulation schedule as
 *     retail; the archive offsets are read as members for the same reason.
 *   - `sound = &D_001A63A8` after the D_00189E20 store: sched1 then forms that address before
 *     D_00238C80's, so reload rebuilds the two %hi values in $v1 and $a0 as retail does, while
 *     the stores keep their order (D_001A8BBC = 20 before D_001B16A8 = 20 puts the constant's
 *     last use on D_001B16A8).
 */
#include "common.h"

typedef struct { char *data; int words[3]; } LoaderResource;
typedef struct { int code, count, data, size; } LoaderBank;
typedef struct { int offsets[0x64 / 4]; } LoaderArchive;
typedef struct { char pad[0x18]; LoaderArchive *archive; } LoaderMemory;
typedef struct { char pad[0x32C]; int base; char pad330[0x20]; int offset, count; } LoaderDisc;

/* The memory-card state at D_001393E0 (McState_298F00 in src/game/gameplay/mc_update_state.c). */
typedef struct {
    int port, slot, type, free, result, format;
    short status, tries;
    char pad1C[0xA0 - 0x1C];
} BootCard;
typedef struct {
    BootCard card[2];
    char pad140[0x15C - 0x140];
    int state, sub, next_state, next_card;
} BootMemcard;

typedef struct { char pad[0x1A0]; unsigned int pressed; } LoaderPad;
typedef struct { char pad[0x2C]; int count; } LoaderTables;
typedef struct { char pad[0x24CC]; int enabled; } LoaderGame;
typedef struct { char pad[7]; char flag; } LoaderSound;
typedef struct { int active; short *sequence; } LoaderMovie;
typedef struct { char pad[10]; unsigned char index; } LoaderSelection;
typedef struct { char pad[4]; unsigned char mode; char rest[219]; } LoaderOption;
typedef struct { char pad[0x18]; int format; char pad1c[0x14]; int audio; } LoaderSettings;

extern LoaderMemory g_loader_memory;
extern LoaderDisc g_copy_setup_data;
extern BootMemcard g_memcard_state[];
extern LoaderPad g_pad_state;
extern LoaderTables g_subtitle_state;
extern LoaderGame g_hero_state;
extern LoaderSound g_music_state;
extern LoaderMovie g_loader_movie;
extern LoaderSelection g_item_slot_to_record;
extern LoaderOption g_weapon_table[];
extern LoaderSettings g_hero_moby_default;
extern char g_loader_buffer[];
extern char *g_loader_name_table_a[] SDATA(D_PAL_001A7D08);
extern char *g_loader_name_table_b[] SDATA(D_PAL_001A7D20);
extern int g_pad_pressed_flags[];
extern char *g_texture_data_base __attribute__((sda));
extern LoaderResource *g_subtitle_entries __attribute__((sda));
extern LoaderArchive *g_loader_archives[] __attribute__((sda));
extern unsigned long long g_timer_base_count __attribute__((sda));
extern int g_menu_panel_active[] __attribute__((sda));
extern int g_loader_constant_flag[] __attribute__((sda)), g_global_sound_bank_table[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda)), g_previous_game_mode[] __attribute__((sda));
extern int g_requested_game_mode[] __attribute__((sda)), g_global_bank_count[] __attribute__((sda));
extern int g_frontend_done_flag[] __attribute__((sda)), g_load_progress_counter[] __attribute__((sda)), g_frame_counter_3[] __attribute__((sda));
extern unsigned char g_language_settings[] __attribute__((sda));
extern short g_player_state_shorts[] __attribute__((sda));
extern int g_iop_block_table[] __attribute__((sda)), g_current_weapon_channel[] __attribute__((sda));
extern int g_equipment_bits[] __attribute__((sda)), g_is_pal_video[] __attribute__((sda)), g_vram_cursor[] __attribute__((sda));
extern unsigned short g_hero_texture_bits[] __attribute__((sda));
extern int g_loader_state_word MACRO_ADDR;
extern float g_frame_time_scale MACRO_ADDR;

extern void FlushCache(int);
extern int sceGsSyncV(int);
extern int snd_Pump(void);
extern void snd_set_current_buffer_flag(void);
extern void ShowSplashImage_pal(int);
extern void gfx_draw_splash_screen_frame_pal(int);
extern void menu_fill_shuffled_tile_table(unsigned short *);
extern void ResetGsRegistersPr(void), gfx_render_frame_extra_layers_pal(void), gfx_call_frame_helper_zero_pal(void);
extern void FadeToBlack(int);
extern void gfx_process_screen_copy_regions(void);
extern void raise_kernel_trap(void);
extern float IntToFloat(int);
extern int gfx_query_display_buffer(void);
extern void gfx_append_splash_packet_pal(void), gfx_append_draw_list_header(void), PutDrawBufferSmall(void), gfx_queue_second_strip_packet(void), UpdateModalState_pal(void);
extern int req_push_queue(unsigned char *, int);
extern int req_launch_queued(void *);
extern void InitializeHudSlotsAndBuffers(void);
extern void level_init_systems(void), InitOnce_pal(void);
extern void gfx_load_texture_upload_params(int *, int);
extern void tex_load_pack_to_vram_pal(int), LoadPackSingleTexture_pal(int), load_disc_table_entry_for_draw_pal(int), LoadDiscTableTexture_pal(int);
extern void hud_load_banks(void);
extern void map_setup_screen_pal(void);
extern void map_update_state_machine(void), mc_update_state_pal(void);
extern void level_init_callbacks_pal(void);
extern int fast_decompress_pal(int, int);
extern int request_begin_slot(int, int, int, int, unsigned char *);
extern void mode_apply_pending_change_pal(void);
extern void snd_start_bank_load(int, int);
extern int load_start_disc_read(int, int, int);
extern short snd_pump_music_and_disc_read_pal(int);
extern void pad_poll_ports_pal(void);
extern void menu_reset_slots(void);
extern void menu_update_pause_pal(void);
extern int update_playback_scene_pal(void);
extern void transition_draw_background_pal(void);
extern void RunLevelTransition_pal(void);
extern void gfx_reset_buffer_slot_table(void);
extern void mpeg_play_movie_pal(void);
extern void gfx_swap_packet_buffer(void), SubmitBufferedDmaChain(void);
extern void gfx_wait_for_dma_status_bits(unsigned long long);
extern long long tex_upload_blocks_return_setup(int, int, int, int);

static inline BootMemcard *Memcard(void) { BootMemcard *mc = g_memcard_state; return mc; }
static inline int CardType(BootMemcard *mc) { return mc->card[0].type; }
static inline int CardFormat(BootMemcard *mc) { return mc->card[0].format; }
static inline int CardStatus(BootMemcard *mc) { return mc->card[0].status; }
static inline int CardFree(BootMemcard *mc) { return mc->card[0].free; }

void RunBootTitleLoop_pal(void)
{
    LoaderResource *tables[8];
    int counts[8];
    short sequence[32];
    int frames = 0, loaded = 0, idle, state;
    LoaderArchive *archive;
    char *image, *extra;
    float time;

    g_menu_panel_active[0] = 1;
    InitOnce_pal();
    {
        LoaderMemory *memory = &g_loader_memory;
        LoaderDisc *disc = &g_copy_setup_data;
        load_start_disc_read((int)memory->archive + 0x400000, disc->offset + disc->base, disc->count);
    }
    while (g_memcard_state->state == 2 && g_memcard_state->next_state < 0) {
        mc_update_state_pal();
        map_update_state_machine();
        sceGsSyncV(0);
    }
    while (g_memcard_state->state != 2 || g_memcard_state->next_state >= 0) {
        mc_update_state_pal();
        map_update_state_machine();
        sceGsSyncV(0);
    }
    for (;;) {
        if (!(CardType(Memcard()) != 2
              || (CardFormat(Memcard()) != 0 && CardStatus(Memcard()) < -1 && CardFree(Memcard()) < 475)))
            break;
        loaded = 1;
        if (g_memcard_state->state < 3 && g_memcard_state->next_state < 0) {
            if (g_memcard_state->card[0].type != 2)
                gfx_draw_splash_screen_frame_pal((int)g_loader_name_table_a[g_language_settings[4]]);
            else if (g_memcard_state->card[0].status != -4)
                gfx_draw_splash_screen_frame_pal((int)g_loader_name_table_b[g_language_settings[4]]);
            if (g_memcard_state->next_state < 0) {
                g_memcard_state->next_state = 7;
                g_memcard_state->next_card = 0;
            }
        }
        pad_poll_ports_pal();
        mc_update_state_pal();
        map_update_state_machine();
        if (frames <= 99)
            frames++;
        sceGsSyncV(0);
        if (frames >= 51) {
            if (g_pad_state.pressed & 0xFFFF0FFF)
                break;
        }
    }
    level_init_systems();
    if (loaded) {
        int i;
        FadeToBlack(5);
        for (i = 24; i >= 0; i--)
            sceGsSyncV(0);
    }
    {
        LoaderMemory *memory = &g_loader_memory;
        snd_pump_music_and_disc_read_pal(1);
        FlushCache(0);
        fast_decompress_pal((int)memory->archive + 0x400000, (int)memory->archive);
        FlushCache(0);
        gfx_reset_buffer_slot_table();
        archive = memory->archive;
        ShowSplashImage_pal(archive->offsets[0x50 / 4] + (int)archive);
        g_loader_archives[2] = memory->archive;
        hud_load_banks();
        snd_start_bank_load(archive->offsets[8 / 4] + (int)archive, 0);
        {
            LoaderBank *bank = (LoaderBank *)(archive->offsets[0] + (int)archive);
            g_texture_data_base = (char *)bank + bank->code + bank->size;
            gfx_load_texture_upload_params((int *)((char *)bank + bank->data), bank->count);
        }
    }
    {
        int i, j;
        for (i = 0; i < 6; i++) {
            int *table, *part;
            int count;

            if (i == 1)
                continue;
            table = (int *)(archive->offsets[0x48 / 4] + (int)archive);
            part = (int *)((int)table + table[i]);
            count = part[0];
            part += 2;
            tables[i] = (LoaderResource *)part;
            counts[i] = count;
            for (j = 0; j < counts[i]; j++)
                tables[i][j].data += (int)tables[i] - 8;
        }
    }
    g_subtitle_state.count = counts[g_language_settings[4]];
    g_subtitle_entries = tables[g_language_settings[4]];
    image = (char *)(archive->offsets[0x10 / 4] + (int)archive);
    extra = (char *)(archive->offsets[0x60 / 4] + (int)archive);
    {
        int i;
        for (i = 36; i >= 0; i--)
            sceGsSyncV(0);
    }
    FadeToBlack(30);
    {
        int i;
        for (i = 24; i >= 0; i--)
            sceGsSyncV(0);
    }
    ShowSplashImage_pal(archive->offsets[0x58 / 4] + (int)archive);
    {
        LoaderSound *sound;
        g_hero_state.enabled = 1;
        sound = &g_music_state;
        g_global_bank_count[0] = 20;
        g_loader_constant_flag[0] = 20;
        g_global_sound_bank_table[0] = (int)g_loader_buffer;
        sound->flag = 0;
        g_requested_game_mode[0] = -2;
        g_current_game_mode[0] = 0;
        g_previous_game_mode[0] = 0;
        g_load_progress_counter[0] = 0;
    }
    map_setup_screen_pal();
    InitializeHudSlotsAndBuffers();
    level_init_callbacks_pal();
    menu_reset_slots();
    {
        int i;
        for (i = 20; i >= 0; i--)
            sceGsSyncV(0);
    }
    FadeToBlack(30);
    idle = 1500;
    g_frame_counter_3[0] = 0;
    sceGsSyncV(0);
    gfx_query_display_buffer();
    snd_set_current_buffer_flag();
    g_loader_state_word = 3;
    req_push_queue((unsigned char *)&g_loader_movie, 0xB2);
    req_launch_queued(&g_loader_movie);
    mode_apply_pending_change_pal();
    while (!g_frontend_done_flag[0]) {
        g_subtitle_entries = tables[g_language_settings[4]];
        g_subtitle_state.count = counts[g_language_settings[4]];
        /* T1_COUNT, the timer-1 counter register. */
        g_timer_base_count += T1_COUNT;
        T1_COUNT = 0;
        gfx_process_screen_copy_regions();
        SubmitBufferedDmaChain();
        gfx_swap_packet_buffer();
        PutDrawBufferSmall();
        gfx_queue_second_strip_packet();
        gfx_append_splash_packet_pal();
        gfx_append_draw_list_header();
        snd_Pump();
        state = g_current_game_mode[0];
        switch (state) {
        case -1:
        case 0:
            if (g_previous_game_mode[0] == 3 || idle >= 1500) {
                idle = 0;
                menu_fill_shuffled_tile_table((unsigned short *)sequence);
                g_loader_movie.active = 1;
                g_loader_state_word = 2;
                g_loader_movie.sequence = sequence;
                req_push_queue((unsigned char *)&g_loader_movie, sequence[1]);
                req_launch_queued(&g_loader_movie);
            } else {
                tex_upload_blocks_return_setup((int)(image + 0x10), g_vram_cursor[3], 512, 448);
                request_begin_slot(3, 1, 6, 0, 0);
            }
            break;
        case 1:
            mpeg_play_movie_pal();
            if (extra) {
                int i;
                ShowSplashImage_pal((int)extra);
                for (i = 24; i >= 0; i--)
                    sceGsSyncV(0);
                FadeToBlack(30);
                extra = 0;
            }
            break;
        case 3:
            idle++;
            pad_poll_ports_pal();
            if (g_pad_pressed_flags[0])
                idle = 0;
            menu_update_pause_pal();
            gfx_call_frame_helper_zero_pal();
            break;
        case 4:
            pad_poll_ports_pal();
            UpdateModalState_pal();
            gfx_render_frame_extra_layers_pal();
            break;
        case 6:
            pad_poll_ports_pal();
            update_playback_scene_pal();
            transition_draw_background_pal();
            break;
        default:
            raise_kernel_trap();
            break;
        }
        if (g_current_game_mode[0] != state)
            g_load_progress_counter[0] = 0;
        else
            g_load_progress_counter[0]++;
        mc_update_state_pal();
        map_update_state_machine();
        gfx_wait_for_dma_status_bits(1);
        time = IntToFloat(T1_COUNT);
        g_frame_time_scale = time * (g_is_pal_video[0] ? 0.0000868055578f : 0.000104166669f);
        ResetGsRegistersPr();
        mode_apply_pending_change_pal();
        g_frame_counter_3[0]++;
        sceGsSyncV(0);
    }
    if (g_iop_block_table[0] != g_player_state_shorts[4])
        tex_load_pack_to_vram_pal(g_player_state_shorts[4]);
    if (g_current_weapon_channel[0] != (g_weapon_table + g_item_slot_to_record.index)->mode)
        LoadPackSingleTexture_pal((g_weapon_table + g_item_slot_to_record.index)->mode);
    if (g_hero_moby_default.audio != (g_hero_texture_bits[0] & 31))
        LoadDiscTableTexture_pal(g_hero_texture_bits[0] & 31);
    if (g_hero_moby_default.format != (g_equipment_bits[0] & 3))
        load_disc_table_entry_for_draw_pal(g_equipment_bits[0] & 3);
    RunLevelTransition_pal();
}
