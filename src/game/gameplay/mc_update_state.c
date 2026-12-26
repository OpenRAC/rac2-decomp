#include "names.h"
/* func_00298F00 (7,840 bytes, boot + 27 levels): the memory-card state machine, the same
 * engine routine as rac1-decomp's memcard_update_state grown to two cards and 28 states (rac1
 * used for reference only). Default -G0 profile, no cflags line. Matched by Opus big6, big11,
 * big14 and closer3.
 *
 * What it takes:
 *   - The directory loop reads the slot digit as entry->name[4] from the entry pointer
 *     (lbu 0x24(entry)); that needs a compiler without giv recombination, as retail's
 *     (tools/compiler/transformers/no_recombine_givs.py, docs/build/compiler-notes.md).
 *   - Error chains: sched1 puts the last of a run of independent zero stores first, so the
 *     source order is state, cur, busy (state 3's chain is err, state, cur, busy), which makes
 *     the state-25 reset block the cross-jump target.
 *   - State 10/21 and state 23/8's func_0029B628 arm write state, then cur, so both cross-jump
 *     onto 16/10's cur, state tail as in retail (a goto reset_state lands on the wrong one).
 *   - State 27 is if (result >= 0x2800) {...sub++} else sub = (sub/5+1)*5, then the shared
 *     state = 25; busy = 0; state 26's else is state = 25; sub = ...; busy = 0. Its flags go
 *     through a prev copy (prev | 0x80, prev | 0x81); the record advance is
 *     p + (((p[1] + 3) / 4) * 4 + 8).
 *   - The flags word is the player-stats word D_001A7A00[8] with D_001A7A00 an sda incomplete
 *     array: the (const (plus sym 0x20)) form keeps retail's unsplit lui $at store out of a
 *     delay slot (lead's ruling: one real name in its base-plus-offset form, not an alias).
 *   - func_00288970 returns int (0 / -1), which moves x340 into $v1 in 16/3 and 17.
 *   - 16/6-16/7: game_data_size + 8 + level_index * level_data_size, and finished_card set before the compare in 16/7.
 *   - 10/19: D_001A79F0 is an sda int (as in src/game/save/save_load_data_reset_menu.c); size before buf.
 *   - The save size in 20/1 is game_data_size + level_data_size * 0x1C + 8, as in 10/19.
 */
#include "common.h"
#include "structs/memcard.h"

/* The memory-card state machine: the same engine routine as rac1-decomp's
 * memcard_update_state (src/game/memcard.c), grown to two cards and 28 states. */




typedef struct { u8 pad[0x10]; u32 size; u8 pad14[0xC]; char name[0x20]; } McDirEntry;

typedef struct McChunk {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} McChunk;

extern MemoryCardState g_memcard_state;
extern McDirEntry g_memcard_dir_entries[];
extern char g_memcard_save_name[];
extern char g_save_name_source[];
extern char g_save_name_title[];
extern char g_save_name_header[];
extern char g_str_save_icon_normal[];
extern char g_save_name_icon[];
extern char g_str_save_icon_copy[];
extern char g_save_name_data[];
extern char g_str_save_icon_delete[];
extern char g_save_name_format[];
extern s32 g_current_map_index __attribute__((sda));
extern char g_str_memcard_magic_a[];
extern char g_str_memcard_magic_b[];
extern char g_str_memcard_name_format[];
extern char g_str_memcard_name_message[];
extern char g_str_memcard_dir_message[];
extern char g_str_memcard_slot_format_a[];
extern char g_str_memcard_slot_format_b[];
extern char g_str_memcard_slot_format_c[];
extern char g_memcard_save_buffer[];
extern s32 g_memcard_checked_block[];
extern char g_memcard_slot_buffer[];
extern int g_save_record_layout_main[];
extern int g_save_record_layout_slot[];
extern s16 g_sequence_active_flag;
extern s32 g_player_stats[] __attribute__((sda));
extern s32 g_mc_chunk_size_shift;
extern struct { u8 pad[0x32C]; s32 x32C; u8 pad330[0x10]; s32 x340; s32 x344; } g_copy_setup_data;


extern int sceMcSync(int, int *, int *);
extern int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
extern int sceMcFormat(int, int);
extern int sceMcUnformat(int, int);
extern int sceMcGetDir(int, int, char *, int, int, void *);
extern void *memset(void *, int, int);
extern int func_00115544(const char *, const char *);
extern int strncmp(const char *, const char *, int);
extern int sprintf(char *, char *, ...);
extern char *strcpy(char *, const char *);
extern int sceMcOpen(int, int, char *, int);
extern int sceMcRead(int fd, void *buf, int nbyte);
extern int memcard_GetDataSize(int *);
extern int sceMcClose(int);
extern int sceMcMkdir(int, int, char *);
extern int mem_compute_sized_offset(int, void *);
extern int load_start_disc_read(int, int, int);
extern int sceMcWrite(int fd, void *buffer, int size);
extern int sceMcDelete(int port, int slot, char *fname);
extern void STUB_printf(void *, ...);
extern void raise_kernel_trap(void);
extern void FillSaveSlotInfo(char *, int, int);
extern int MemcardRestoreData(char *, int, int *);
extern void save_reset_slot_ids(void);
extern int sceMcSeek(int, int, int);
extern int save_verify_block_checksum(void *);

/* Runs one step of the memory card state machine: checks cards, reads the directory, loads, saves and formats files. */
void mc_update_state(void)
{
    union {
        char name[0x40];
        struct {
            s32 seen[4];
            char name[0x40];
        } directory;
    } workspace;
    MemoryCardState *finished_card;

    if (g_memcard_state.busy) {
        g_memcard_state.busy = sceMcSync(1, &g_memcard_state.cmd, &g_memcard_state.result) == 0;
        return;
    }
    g_memcard_state.busy = 1;

    switch (g_memcard_state.state) {
    case CARD_GET_INFO:
        if ((u32)g_memcard_state.info_card >= 2)
            g_memcard_state.info_card = 0;
        if (sceMcGetInfo(g_memcard_state.card[g_memcard_state.info_card].port, g_memcard_state.card[g_memcard_state.info_card].slot,
                          &g_memcard_state.card[g_memcard_state.info_card].type, &g_memcard_state.card[g_memcard_state.info_card].free,
                          &g_memcard_state.card[g_memcard_state.info_card].format) == 0)
            g_memcard_state.state = CARD_GOT_INFO;
        break;

    case CARD_GOT_INFO:
        if (g_memcard_state.result != 0) {
            g_memcard_state.card[g_memcard_state.info_card].save_index = CARD_ERROR;
            g_memcard_state.card[g_memcard_state.info_card].result = g_memcard_state.result;
            g_memcard_state.card[g_memcard_state.info_card].outdated_parts = -1;
            g_memcard_state.card[g_memcard_state.info_card].used_blocks = 0;
            g_memcard_state.card[g_memcard_state.info_card].slots[0].level = -1;
            g_memcard_state.card[g_memcard_state.info_card].slots[1].level = -1;
            g_memcard_state.card[g_memcard_state.info_card].slots[2].level = -1;
            g_memcard_state.card[g_memcard_state.info_card].slots[3].level = -1;
            g_memcard_state.card[g_memcard_state.info_card].rac1_save = 0;
        }
        if (g_memcard_state.job_card < ++g_memcard_state.info_card && g_memcard_state.job >= 0) {
            g_memcard_state.state = CARD_IDLE;
            if (g_memcard_state.job_card >= 0) {
                if (g_memcard_state.card[g_memcard_state.job_card].result == 0 || g_memcard_state.job == CARD_LOOK_FOR_RAC1) {
                    g_memcard_state.cur = g_memcard_state.job_card;
                    g_memcard_state.state = g_memcard_state.job;
                    g_memcard_state.error = 0;
                } else {
                    g_memcard_state.error = CARD_ERROR_NO_JOB_CARD;
                }
            } else {
                g_memcard_state.error = CARD_ERROR_NO_JOB_CARD;
            }
            g_memcard_state.job = CARD_NO_JOB;
            g_memcard_state.job_card = -1;
            break;
        }
        if (g_memcard_state.info_card < 2)
            g_memcard_state.state = CARD_GET_INFO;
        else
            g_memcard_state.state = CARD_IDLE;
        g_memcard_state.busy = 0;
        break;

    case CARD_IDLE:
        g_memcard_state.idle_frames++;
        if (g_memcard_state.job >= 0 || g_memcard_state.idle_frames >= 11) {
            g_memcard_state.idle_frames = 0;
            g_memcard_state.info_card = 0;
            g_memcard_state.state = CARD_GET_INFO;

        }

        g_memcard_state.busy = 0;
        break;

    case CARD_FORMAT:
        if (g_memcard_state.card[g_memcard_state.cur].format == 0) {
            if (sceMcFormat(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot) == 0) {
                g_memcard_state.state = CARD_FORMATTING;
            }
            break;
        }
        g_memcard_state.busy = 0;
        g_memcard_state.state = CARD_IDLE;
        break;

    case CARD_FORMATTING:
        if (g_memcard_state.result != 0) {
            g_memcard_state.error = CARD_ERROR_OF_FORMAT;
            g_memcard_state.error_card = g_memcard_state.cur;
        }
        g_memcard_state.state = CARD_GET_INFO;
        g_memcard_state.cur = 0;
        g_memcard_state.busy = 0;
        break;

    case CARD_UNFORMAT:
        if (g_memcard_state.card[g_memcard_state.cur].format == 0) {
            if (sceMcUnformat(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot) == 0) {
                g_memcard_state.state = CARD_UNFORMATTING;
            }
            break;
        }
        g_memcard_state.busy = 0;
        g_memcard_state.state = CARD_IDLE;
        break;

    case CARD_UNFORMATTING:
        if (g_memcard_state.result != 0) {
            g_memcard_state.error = CARD_ERROR_OF_UNFORMAT;
            g_memcard_state.error_card = g_memcard_state.cur;
        }
        g_memcard_state.state = CARD_GET_INFO;
        g_memcard_state.cur = 0;
        g_memcard_state.busy = 0;
        break;

    case CARD_LOOK_FOR_SAVES:
        if (sceMcGetDir(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot,
                          g_save_name_title, 0, 11, g_memcard_dir_entries) == 0) {
            g_memcard_state.sub = LOOK_STEP_COUNT_FILES;
            g_memcard_state.state = CARD_CHECK_SAVES;
        }
        break;

    case CARD_CHECK_SAVES:
        switch (g_memcard_state.sub) {
        case LOOK_STEP_COUNT_FILES:
            if (g_memcard_state.result > 0) {
                s32 icon0;
                s32 icon1;
                s32 icon2;
                s32 i;
                s32 blocks;
                icon0 = 0;
                memset(workspace.directory.seen, 0, 16);
                icon1 = 0;
                icon2 = 0;
                blocks = 0;
                for (i = 0; i < g_memcard_state.result; i++) {
                    McDirEntry *entry = &g_memcard_dir_entries[i];
                    char *filename = (char *)((s32)g_memcard_dir_entries + i * 64 + 32);
                    s32 slot;
                    blocks += (entry->size + 1023U) >> 10;
                    if (func_00115544(filename, g_str_save_icon_normal) == 0) icon0 = 1;
                    if (func_00115544(filename, g_str_save_icon_copy) == 0) icon1 = 1;
                    if (func_00115544(filename, g_str_save_icon_delete) == 0) icon2 = 1;
                    if (strncmp(filename, g_str_memcard_magic_a, 4) == 0 &&
                        strncmp(filename + 5, g_str_memcard_magic_b, 4) == 0) {
                        slot = (u8)entry->name[4] - '0';
                        if (slot < 0) continue;
                        if (slot < 4) workspace.directory.seen[slot] = 1;
                    }
                }
                blocks += (g_memcard_state.result + 2) / 2;
                if ((u32)(blocks - 0x1DB) < 2 && g_memcard_state.result == 9 && icon0 && icon1 && icon2 &&
                    workspace.directory.seen[0] && workspace.directory.seen[1] && workspace.directory.seen[2] && workspace.directory.seen[3]) {
                    g_memcard_state.card[g_memcard_state.cur].used_blocks = 0;
                    g_memcard_state.card[g_memcard_state.cur].save_index = CARD_SLOT_NONE;
                    g_memcard_state.sub = LOOK_STEP_OPEN;
                    g_memcard_state.busy = 0;
                } else {
                    g_memcard_state.card[g_memcard_state.cur].used_blocks = blocks;
                    g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
                    goto reset_request;
                }
            } else {
                g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
                if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_LOOK_NO_FORMAT;
                    g_memcard_state.error_card = g_memcard_state.cur;
                } else if (g_memcard_state.result >= 0) {
                    g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
                } else if (g_memcard_state.result != MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_LOOK;
                    g_memcard_state.error_card = g_memcard_state.cur;
                }
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
                g_memcard_state.busy = 0;
            }
            break;
        case LOOK_STEP_OPEN:
            sprintf(workspace.directory.name, g_save_name_format, 0);
            if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.directory.name, 1) == 0) {
                g_memcard_state.sub++;
            }
            break;
        case LOOK_STEP_OPENED:
            if (g_memcard_state.result >= 0) {
                g_memcard_state.fd = g_memcard_state.result;
                g_memcard_state.sub = LOOK_STEP_READ_SIZES;
            } else {
                g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
                g_memcard_state.error_card = g_memcard_state.cur;
                if (g_memcard_state.result == MC_TOO_MANY_OPEN) {
                    g_memcard_state.error = CARD_ERROR_SIZES_TOO_MANY_OPEN;
                } else if (g_memcard_state.result == MC_DENIED) {
                    g_memcard_state.error = CARD_ERROR_SIZES_DENIED;
                } else if (g_memcard_state.result == MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_SIZES_OPEN_NOT_FOUND;
                } else if (g_memcard_state.result == MC_FULL) {
                    g_memcard_state.error = CARD_ERROR_SIZES_OPEN_FULL;
                } else if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_LOOK_NO_FORMAT;
                } else {
                    g_memcard_state.error = CARD_ERROR_LOOK;
                }
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
            }
            g_memcard_state.busy = 0;
            break;
        case LOOK_STEP_READ_SIZES:
            g_memcard_state.size = 8;
            if (sceMcRead(g_memcard_state.fd, &g_memcard_state.card[g_memcard_state.cur].game_data_size, 8) == 0) {
                g_memcard_state.sub = LOOK_STEP_SIZES_READ;
            }
            break;
        case LOOK_STEP_SIZES_READ:
            if (g_memcard_state.result == g_memcard_state.size) {
                g_memcard_state.card[g_memcard_state.cur].outdated_parts = 0;
                if (g_memcard_state.card[g_memcard_state.cur].game_data_size != memcard_GetDataSize(g_save_record_layout_main)) {
                    g_memcard_state.card[g_memcard_state.cur].outdated_parts++;
                }
                if (g_memcard_state.card[g_memcard_state.cur].level_data_size != memcard_GetDataSize(g_save_record_layout_slot)) {
                    g_memcard_state.card[g_memcard_state.cur].outdated_parts++;
                }
                g_memcard_state.busy = 0;
                g_memcard_state.sub = LOOK_STEP_CLOSE;
            } else {
                g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
                g_memcard_state.error_card = g_memcard_state.cur;
                if (g_memcard_state.result >= 0) {
                    g_memcard_state.error = CARD_ERROR_SIZES_PART;
                    if (sceMcClose(g_memcard_state.fd) == 0) {
                        g_memcard_state.state = CARD_GET_INFO;
                        g_memcard_state.cur = 0;
                        g_memcard_state.busy = 0;
                    }
                    break;
                }
                if (g_memcard_state.result == MC_DENIED) {
                    g_memcard_state.error = CARD_ERROR_SIZES_DENIED;
                } else if (g_memcard_state.result == MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_SIZES_NOT_FOUND;
                } else if (g_memcard_state.result == MC_FULL) {
                    g_memcard_state.error = CARD_ERROR_SIZES_FULL;
                } else if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_LOOK_NO_FORMAT;
                } else {
                    g_memcard_state.error = CARD_ERROR_LOOK;
                }
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
                g_memcard_state.busy = 0;
            }
            break;
        case LOOK_STEP_CLOSE:
            if (sceMcClose(g_memcard_state.fd) == 0) {
                g_memcard_state.busy = 0;
                g_memcard_state.state = CARD_READ_SLOTS;
            }
            break;
        }
        break;

    case CARD_CREATE_SAVE:
        g_memcard_state.state = CARD_CREATING;
        g_memcard_state.sub = CREATE_STEP_CHECK_ROOM;
        g_memcard_state.card[g_memcard_state.cur].save_index = 0;
    case CARD_CREATING:
        switch (g_memcard_state.sub) {
        case CREATE_STEP_CHECK_ROOM:
            if (g_memcard_state.card[g_memcard_state.cur].free + g_memcard_state.card[g_memcard_state.cur].used_blocks >= 0x1DB) {
                g_memcard_state.sub = CREATE_STEP_MAKE_FOLDER;
            } else {
                g_memcard_state.error = CARD_ERROR_CREATE_FULL;
                g_memcard_state.error_card = g_memcard_state.cur;
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
            }
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_MAKE_FOLDER:
            if (sceMcMkdir(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, g_save_name_source) == 0) {
                g_memcard_state.sub = CREATE_STEP_FOLDER_MADE;
            }
            break;
        case CREATE_STEP_FOLDER_MADE:
            if (g_memcard_state.result == 0 || g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.sub = CREATE_STEP_READ_DISC;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_CREATE_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_CREATE_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_CREATE;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_READ_DISC: {
            McChunk *chunk;

            mem_compute_sized_offset(g_copy_setup_data.x344 << 11, &chunk);
            load_start_disc_read((s32)chunk, g_copy_setup_data.x340 + g_copy_setup_data.x32C, g_copy_setup_data.x344);
            g_memcard_state.sub = CREATE_STEP_WAIT_FOR_DISC;
            g_memcard_state.busy = 0;
            break;
        }
        case CREATE_STEP_WAIT_FOR_DISC:
            if (g_sequence_active_flag == 0) {
                g_memcard_state.sub = CREATE_STEP_OPEN_ICON_SYS;
            }
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_OPEN_ICON_SYS:
        case CREATE_STEP_OPEN_ICON:
        case CREATE_STEP_OPEN_SAVE:
        case CREATE_STEP_OPEN_LAST_FILE:
            switch (g_memcard_state.sub) {
            case CREATE_STEP_OPEN_ICON_SYS:
                strcpy(workspace.name, g_save_name_header);
                break;
            case CREATE_STEP_OPEN_ICON:
                strcpy(workspace.name, g_save_name_icon);
                break;
            case CREATE_STEP_OPEN_LAST_FILE:
                strcpy(workspace.name, g_save_name_data);
                break;
            case CREATE_STEP_OPEN_SAVE:
                sprintf(workspace.name, g_save_name_format, g_memcard_state.card[g_memcard_state.cur].save_index);
                break;
            }
            if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.name, 0x203) == 0) {
                g_memcard_state.fd = -1;
                g_memcard_state.sub++;
            }
            break;
        case CREATE_STEP_WRITE_ICON_SYS:
        case CREATE_STEP_WRITE_ICON:
        case CREATE_STEP_WRITE_SAVE:
        case CREATE_STEP_WRITE_LAST_FILE: {
            McChunk *chunk;

            if (g_memcard_state.result >= 0) {
                if (g_memcard_state.fd < 0) {
                    g_memcard_state.fd = g_memcard_state.result;
                }
                mem_compute_sized_offset(g_mc_chunk_size_shift << 11, &chunk);
                switch (g_memcard_state.sub) {
                case CREATE_STEP_WRITE_ICON_SYS:
                    g_memcard_state.size = 0x3C4;
                    g_memcard_state.buf = (u8 *)chunk + chunk->x0;
                    break;
                case CREATE_STEP_WRITE_ICON:
                    g_memcard_state.size = chunk->xC;
                    g_memcard_state.buf = (u8 *)chunk + chunk->x8;
                    break;
                case CREATE_STEP_WRITE_LAST_FILE:
                    g_memcard_state.size = 0xD804;
                    g_memcard_state.buf = &g_current_map_index;
                    break;
                case CREATE_STEP_WRITE_SAVE: {
                    s32 n = memcard_GetDataSize(g_save_record_layout_main);
                    g_memcard_state.size = n + memcard_GetDataSize(g_save_record_layout_slot) * 0x1C + 8;
                    g_memcard_state.buf = (u8 *)chunk + chunk->x10;
                    break;
                }
                }
                if (sceMcWrite(g_memcard_state.fd, g_memcard_state.buf, g_memcard_state.size) == 0) {
                    g_memcard_state.sub++;
                }
            } else {
                g_memcard_state.error = CARD_ERROR_CREATE_OPEN;
                g_memcard_state.error_card = g_memcard_state.cur;
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
                g_memcard_state.busy = 0;
            }
            break;
        }
        case CREATE_STEP_CLOSE_ICON_SYS:
        case CREATE_STEP_CLOSE_ICON:
        case CREATE_STEP_CLOSE_SAVE:
        case CREATE_STEP_CLOSE_LAST_FILE:
            if (g_memcard_state.result == g_memcard_state.size) {
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.sub++;
                }
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                finished_card = &g_memcard_state;
                finished_card->error = CARD_ERROR_CREATE_PART;
                if (sceMcClose(finished_card->fd) == 0) {
                    finished_card->busy = 0;
                    goto reset_state;
                }
                break;
            }
            if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_CREATE_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_CREATE_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_CREATE_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_CREATE;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_ICON_SYS_CLOSED:
        case CREATE_STEP_ICON_CLOSED:
        case CREATE_STEP_SAVE_CLOSED:
            if (g_memcard_state.result == 0) {
                g_memcard_state.sub++;
            } else {
                g_memcard_state.error = CARD_ERROR_CREATE_CLOSE;
                g_memcard_state.error_card = g_memcard_state.cur;
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
            }
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_NEXT_SAVE:
            if (++g_memcard_state.card[g_memcard_state.cur].save_index < 4) {
                g_memcard_state.sub = CREATE_STEP_OPEN_SAVE;
            } else {
                g_memcard_state.sub++;
            }
            g_memcard_state.busy = 0;
            break;
        case CREATE_STEP_DONE:
            g_memcard_state.card[g_memcard_state.cur].game_data_size = memcard_GetDataSize(g_save_record_layout_main);
            g_memcard_state.card[g_memcard_state.cur].level_data_size = memcard_GetDataSize(g_save_record_layout_slot);
            g_memcard_state.card[g_memcard_state.cur].save_index = CARD_SLOT_NONE;
            g_memcard_state.card[g_memcard_state.cur].outdated_parts = 0;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            break;
        }
        break;

    case CARD_DELETE_SAVE:
        g_memcard_state.state = CARD_DELETING;
        g_memcard_state.sub = DELETE_STEP_FIND_FIRST;
        g_memcard_state.card[g_memcard_state.cur].save_index = CARD_NO_SAVES;
    case CARD_DELETING:
        switch (g_memcard_state.sub) {
        case DELETE_STEP_FIND_FIRST:
            if (sceMcGetDir(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, g_save_name_title, 0, 1, g_memcard_dir_entries) == 0) {
                g_memcard_state.sub = DELETE_STEP_DELETE_FILE;
            }
            break;
        case DELETE_STEP_DELETE_FILE:
            if (g_memcard_state.result == 1) {
                sprintf(workspace.name, g_str_memcard_name_format, g_save_name_source, g_memcard_save_name);
                STUB_printf(g_str_memcard_name_message, workspace.name);
                if (sceMcDelete(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.name) == 0) {
                    g_memcard_state.sub = DELETE_STEP_FIND_NEXT;
                }
            } else {
                if (g_memcard_state.result == 0) {
                    g_memcard_state.sub = DELETE_STEP_DELETE_FOLDER;
                } else {
                    g_memcard_state.error_card = g_memcard_state.cur;
                    if (g_memcard_state.result == MC_DENIED) {
                        g_memcard_state.error = CARD_ERROR_DELETE_DENIED;
                    } else if (g_memcard_state.result == MC_NOT_FOUND) {
                        g_memcard_state.error = CARD_ERROR_DELETE_NOT_FOUND;
                    } else if (g_memcard_state.result == MC_NO_FORMAT) {
                        g_memcard_state.error = CARD_ERROR_DELETE_NO_FORMAT;
                    } else {
                        g_memcard_state.error = CARD_ERROR_DELETE;
                    }
                    g_memcard_state.state = CARD_GET_INFO;
                    g_memcard_state.cur = 0;
                }
                g_memcard_state.busy = 0;
            }
            break;
        case DELETE_STEP_FIND_NEXT:
            if (sceMcGetDir(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, g_save_name_title, 1, 1, g_memcard_dir_entries) == 0) {
                g_memcard_state.sub = DELETE_STEP_DELETE_FILE;
            }
            break;
        case DELETE_STEP_DELETE_FOLDER:
            if (sceMcDelete(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, g_save_name_source) == 0) {
                STUB_printf(g_str_memcard_dir_message, g_save_name_source);
                g_memcard_state.sub = DELETE_STEP_FOLDER_DELETED;
            }
            break;
        case DELETE_STEP_FOLDER_DELETED:
            if (g_memcard_state.result != 0) {
                g_memcard_state.error_card = g_memcard_state.cur;
                if (g_memcard_state.result == MC_NOT_EMPTY) {
                    g_memcard_state.error = CARD_ERROR_DELETE_NOT_EMPTY;
                } else if (g_memcard_state.result == MC_DENIED) {
                    g_memcard_state.error = CARD_ERROR_DELETE_DENIED;
                } else if (g_memcard_state.result == MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_DELETE_NOT_FOUND;
                } else if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_DELETE_NO_FORMAT;
                } else {
                    g_memcard_state.error = CARD_ERROR_DELETE;
                }
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        }
        break;

    case CARD_READ_SLOTS:
        g_memcard_state.state = CARD_NEXT_SLOT;
        g_memcard_state.card[g_memcard_state.cur].slot_being_read = -1;
        g_memcard_state.level_index = 0;
        break;

    case CARD_NEXT_SLOT:
        g_memcard_state.card[g_memcard_state.cur].slot_being_read++;
        if (g_memcard_state.card[g_memcard_state.cur].slot_being_read < 4) {
            g_memcard_state.sub = LOAD_STEP_OPEN;
            g_memcard_state.state = CARD_READING_SLOT;
        } else {
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
        }
        break;
    case CARD_JOB_LOAD:
        if (g_memcard_state.card[g_memcard_state.cur].save_index < 0) {
            g_memcard_state.error = CARD_ERROR_LOAD_NO_SLOT;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        }
        g_memcard_state.level_index = 0;
        g_memcard_state.sub = LOAD_STEP_OPEN;
        g_memcard_state.state = CARD_LOADING;
    case CARD_LOADING:
    case CARD_READING_SLOT:
        switch (g_memcard_state.sub) {
        case LOAD_STEP_OPEN:
            if (g_memcard_state.state == CARD_READING_SLOT) {
                sprintf(workspace.name, g_save_name_format, g_memcard_state.card[g_memcard_state.cur].slot_being_read);
            } else {
                sprintf(workspace.name, g_save_name_format, g_memcard_state.card[g_memcard_state.cur].save_index);
            }
            if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.name, 1) == 0) {
                g_memcard_state.sub++;
            }
            break;
        case LOAD_STEP_OPENED:
            if (g_memcard_state.result >= 0) {
                g_memcard_state.fd = g_memcard_state.result;
                g_memcard_state.sub = LOAD_STEP_READ_SIZES;
            } else {
                g_memcard_state.error_card = g_memcard_state.cur;
                if (g_memcard_state.result == MC_TOO_MANY_OPEN) {
                    g_memcard_state.error = CARD_ERROR_LOAD_TOO_MANY_OPEN;
                } else if (g_memcard_state.result == MC_DENIED) {
                    g_memcard_state.error = CARD_ERROR_LOAD_DENIED;
                } else if (g_memcard_state.result == MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_LOAD_OPEN_NOT_FOUND;
                } else if (g_memcard_state.result == MC_FULL) {
                    g_memcard_state.error = CARD_ERROR_LOAD_OPEN_FULL;
                } else if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_LOAD_NO_FORMAT;
                } else {
                    g_memcard_state.error = CARD_ERROR_LOAD;
                }
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
            }
            g_memcard_state.busy = 0;
            break;
        case LOAD_STEP_READ_SIZES:
            g_memcard_state.size = 8;
            if (sceMcRead(g_memcard_state.fd, &g_memcard_state.card[g_memcard_state.cur].game_data_size, 8) == 0) {
                g_memcard_state.sub = LOAD_STEP_SIZES_READ;
            }
            break;
        case LOAD_STEP_SIZES_READ:
            if (g_memcard_state.result == g_memcard_state.size) {
                g_memcard_state.busy = 0;
                g_memcard_state.sub = LOAD_STEP_READ_GAME;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                g_memcard_state.error = CARD_ERROR_LOAD_PART;
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.state = CARD_GET_INFO;
                    g_memcard_state.cur = 0;
                    g_memcard_state.busy = 0;
                }
                break;
            }
            if (g_memcard_state.result == MC_DENIED) {
                g_memcard_state.error = CARD_ERROR_LOAD_DENIED;
            } else if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_LOAD_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_LOAD_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_LOAD_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_LOAD;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case LOAD_STEP_READ_GAME:
            g_memcard_state.size = g_memcard_state.card[g_memcard_state.cur].game_data_size;
            if (g_memcard_state.size > 0x2800) {
                raise_kernel_trap();
            }
            if (sceMcRead(g_memcard_state.fd, g_memcard_save_buffer, g_memcard_state.size) == 0) {
                g_memcard_state.sub = LOAD_STEP_GAME_READ;
            }
            break;
        case LOAD_STEP_GAME_READ:
            if (g_memcard_state.result == g_memcard_state.size) {
                if (g_memcard_state.state == CARD_READING_SLOT) {
                    FillSaveSlotInfo(g_memcard_save_buffer, g_memcard_state.cur, g_memcard_state.card[g_memcard_state.cur].slot_being_read);
                    g_memcard_state.sub = LOAD_STEP_CLOSE;
                } else {
                    g_memcard_state.card[g_memcard_state.cur].outdated_parts = MemcardRestoreData(g_memcard_save_buffer, 0, g_save_record_layout_main);
                    g_memcard_state.sub = LOAD_STEP_READ_LEVEL;
                }
                g_memcard_state.busy = 0;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                g_memcard_state.error = CARD_ERROR_LOAD_PART;
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.state = CARD_GET_INFO;
                    g_memcard_state.cur = 0;
                    g_memcard_state.busy = 0;
                }
                break;
            }
            if (g_memcard_state.result == MC_DENIED) {
                g_memcard_state.error = CARD_ERROR_LOAD_DENIED;
            } else if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_LOAD_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_LOAD_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_LOAD_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_LOAD;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case LOAD_STEP_READ_LEVEL:
            g_memcard_state.size = g_memcard_state.card[g_memcard_state.cur].level_data_size;
            if (g_memcard_state.size > 0x1000) {
                raise_kernel_trap();
            }
            if (sceMcRead(g_memcard_state.fd, g_memcard_slot_buffer, g_memcard_state.size) == 0) {
                g_memcard_state.sub = LOAD_STEP_LEVEL_READ;
            }
            break;
        case LOAD_STEP_LEVEL_READ:
            if (g_memcard_state.result == g_memcard_state.size) {
                g_memcard_state.card[g_memcard_state.cur].outdated_parts += MemcardRestoreData(g_memcard_slot_buffer, g_memcard_state.level_index, g_save_record_layout_slot);
                if (++g_memcard_state.level_index < 0x1C) {
                    g_memcard_state.sub = LOAD_STEP_READ_LEVEL;
                } else {
                    g_memcard_state.sub = LOAD_STEP_CLOSE;
                }
                g_memcard_state.busy = 0;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                g_memcard_state.error = CARD_ERROR_LOAD_PART;
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.state = CARD_GET_INFO;
                    g_memcard_state.cur = 0;
                    g_memcard_state.busy = 0;
                }
                break;
            }
            if (g_memcard_state.result == MC_DENIED) {
                g_memcard_state.error = CARD_ERROR_LOAD_DENIED;
            } else if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_LOAD_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_LOAD_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_LOAD_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_LOAD;
            }
        reset_request:
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case LOAD_STEP_CLOSE:
            if (sceMcClose(g_memcard_state.fd) == 0) {
                if (g_memcard_state.state == CARD_READING_SLOT) {
                    g_memcard_state.busy = 0;
                    g_memcard_state.state = CARD_NEXT_SLOT;
                } else {
                    finished_card = &g_memcard_state;
                    save_reset_slot_ids();
                    finished_card->state = CARD_GET_INFO;
                    finished_card->cur = 0;
                }
            }
            break;
        }
        break;

    case CARD_SAVE_GAME:
        if (g_memcard_state.card[g_memcard_state.cur].outdated_parts != 0) {
            g_memcard_state.busy = 0;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.error = CARD_ERROR_SAVE_OUTDATED;
            break;
        }
        if (g_memcard_state.card[g_memcard_state.cur].save_index < 0) {
            g_memcard_state.busy = 0;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.error = CARD_ERROR_SAVE_NO_SLOT;
            break;
        }
        g_memcard_state.sub = SAVE_STEP_OPEN;
        g_memcard_state.state = CARD_SAVING_GAME;
    case CARD_SAVING_GAME:
        switch (g_memcard_state.sub) {
        case SAVE_STEP_OPEN:
            sprintf(workspace.name, g_save_name_format, g_memcard_state.card[g_memcard_state.cur].save_index);
            if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.name, 2) == 0) {
                g_memcard_state.sub = SAVE_STEP_OPENED;
            }
            break;
        case SAVE_STEP_OPENED:
            if (g_memcard_state.result >= 0) {
                g_memcard_state.fd = g_memcard_state.result;
                g_memcard_state.sub = SAVE_STEP_SEEK_GAME;
            } else {
                g_memcard_state.error_card = g_memcard_state.cur;
                if (g_memcard_state.result == MC_TOO_MANY_OPEN) {
                    g_memcard_state.error = CARD_ERROR_SAVE_TOO_MANY_OPEN;
                } else if (g_memcard_state.result == MC_DENIED) {
                    g_memcard_state.error = CARD_ERROR_SAVE_DENIED;
                } else if (g_memcard_state.result == MC_NOT_FOUND) {
                    g_memcard_state.error = CARD_ERROR_SAVE_OPEN_NOT_FOUND;
                } else if (g_memcard_state.result == MC_FULL) {
                    g_memcard_state.error = CARD_ERROR_SAVE_OPEN_FULL;
                } else if (g_memcard_state.result == MC_NO_FORMAT) {
                    g_memcard_state.error = CARD_ERROR_SAVE_NO_FORMAT;
                } else {
                    g_memcard_state.error = CARD_ERROR_SAVE;
                }
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
            }
            g_memcard_state.busy = 0;
            break;
        case SAVE_STEP_SEEK_GAME:
            if (sceMcSeek(g_memcard_state.fd, 8, 0) == 0) {
                g_memcard_state.sub = SAVE_STEP_AT_GAME;
            }
            break;
        case SAVE_STEP_AT_GAME:
            if (g_memcard_state.result >= 0) {
                g_memcard_state.sub = SAVE_STEP_WRITE_GAME;
            } else if (sceMcClose(g_memcard_state.fd) == 0) {
                g_memcard_state.error = CARD_ERROR_SAVE;
                g_memcard_state.state = CARD_GET_INFO;
                g_memcard_state.cur = 0;
                g_memcard_state.busy = 0;
            }
            break;
        case SAVE_STEP_WRITE_GAME:
            if (sceMcWrite(g_memcard_state.fd, g_memcard_save_buffer, memcard_GetDataSize(g_save_record_layout_main)) == 0) {
                g_memcard_state.sub = SAVE_STEP_GAME_WRITTEN;
            }
            break;
        case SAVE_STEP_GAME_WRITTEN:
            if (g_memcard_state.result == memcard_GetDataSize(g_save_record_layout_main)) {
                g_memcard_state.sub = SAVE_STEP_SEEK_LEVEL;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                finished_card = &g_memcard_state;
                finished_card->error = CARD_ERROR_SAVE_PART;
                if (sceMcClose(finished_card->fd) == 0) {
                    finished_card->busy = 0;
                    goto reset_state;
                }
                break;
            }
            if (g_memcard_state.result == MC_DENIED) {
                g_memcard_state.error = CARD_ERROR_SAVE_DENIED;
            } else if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_SAVE_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_SAVE_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_SAVE_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_SAVE;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case SAVE_STEP_SEEK_LEVEL:
            if (sceMcSeek(g_memcard_state.fd, g_memcard_state.card[0].game_data_size + 8 + g_memcard_state.level_index * g_memcard_state.card[0].level_data_size, 0) == 0) {
                g_memcard_state.sub = SAVE_STEP_AT_LEVEL;
            }
            break;
        case SAVE_STEP_AT_LEVEL:
            finished_card = &g_memcard_state;
            if (g_memcard_state.result == g_memcard_state.card[0].game_data_size + 8 + g_memcard_state.level_index * g_memcard_state.card[0].level_data_size) {
                g_memcard_state.sub = SAVE_STEP_WRITE_LEVEL;
            } else {
                if (sceMcClose(finished_card->fd) == 0) {
                    finished_card->busy = 0;
                    goto reset_state;
                }
            }
            break;
        case SAVE_STEP_WRITE_LEVEL:
            if (sceMcWrite(g_memcard_state.fd, g_memcard_slot_buffer, memcard_GetDataSize(g_save_record_layout_slot)) == 0) {
                g_memcard_state.sub = SAVE_STEP_LEVEL_WRITTEN;
            }
            break;
        case SAVE_STEP_LEVEL_WRITTEN:
            if (g_memcard_state.result == memcard_GetDataSize(g_save_record_layout_slot)) {
                g_memcard_state.sub = SAVE_STEP_CLOSE;
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                finished_card = &g_memcard_state;
                finished_card->error = CARD_ERROR_SAVE_PART;
                if (sceMcClose(finished_card->fd) == 0) {
                    finished_card->busy = 0;
                reset_state:
                    finished_card->cur = 0;
                    finished_card->state = CARD_GET_INFO;
                }
                break;
            }
            if (g_memcard_state.result == MC_DENIED) {
                g_memcard_state.error = CARD_ERROR_SAVE_DENIED;
            } else if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_SAVE_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_SAVE_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_LOAD_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_LOAD;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case SAVE_STEP_CLOSE:
            finished_card = &g_memcard_state;
            if (sceMcClose(finished_card->fd) == 0) {
                finished_card->state = CARD_GET_INFO;
                finished_card->cur = 0;
            }
            break;
        }
        break;

    case CARD_READ_EMPTY_SAVE: {
        McChunk *chunk;
        mem_compute_sized_offset(g_copy_setup_data.x344 << 11, &chunk);
        load_start_disc_read((s32)chunk, g_copy_setup_data.x340 + g_copy_setup_data.x32C,
                      g_copy_setup_data.x344);
        g_memcard_state.sub = 18;
        g_memcard_state.busy = 0;
        break;
    }

    case CARD_EMPTY_SAVE_READ:
        if (g_sequence_active_flag == 0) {
            McChunk *chunk;
            mem_compute_sized_offset(g_mc_chunk_size_shift << 11, &chunk);
            g_memcard_state.sub = 19;
            g_memcard_state.buf = (u8 *)chunk + chunk->x10;
        }
        g_memcard_state.busy = 0;
        break;

    case CARD_JOB_SAVE:
        if (g_memcard_state.card[g_memcard_state.cur].outdated_parts != 0) {
            g_memcard_state.busy = 0;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.error = CARD_ERROR_WHOLE_OUTDATED;
            break;
        }
        if (g_memcard_state.card[g_memcard_state.cur].save_index < 0) {
            g_memcard_state.busy = 0;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.error = CARD_ERROR_WHOLE_NO_SLOT;
            break;
        }
        g_memcard_state.level_index = 0;
        g_memcard_state.sub = WHOLE_STEP_OPEN;
        g_memcard_state.state = CARD_SAVING;
    case CARD_SAVING:
        switch (g_memcard_state.sub) {
        case WHOLE_STEP_OPEN:
            sprintf(workspace.name, g_save_name_format, g_memcard_state.card[g_memcard_state.cur].save_index);
            if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot, workspace.name, 2) == 0) {
                g_memcard_state.sub = WHOLE_STEP_WRITE;
            }
            break;
        case WHOLE_STEP_WRITE:
            if (g_memcard_state.result >= 0) {
                s32 n;

                g_memcard_state.fd = g_memcard_state.result;
                n = memcard_GetDataSize(g_save_record_layout_main);
                g_memcard_state.size = n + memcard_GetDataSize(g_save_record_layout_slot) * 0x1C + 8;
                if (sceMcWrite(g_memcard_state.fd, g_memcard_state.buf, g_memcard_state.size) == 0) {
                    g_memcard_state.sub = WHOLE_STEP_CLOSE;
                }
                break;
            }
            g_memcard_state.error = CARD_ERROR_WHOLE_OPEN;
            g_memcard_state.error_card = g_memcard_state.cur;
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case WHOLE_STEP_CLOSE:
            if (g_memcard_state.result == g_memcard_state.size) {
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.sub = WHOLE_STEP_CLOSED;
                }
                break;
            }
            g_memcard_state.error_card = g_memcard_state.cur;
            if (g_memcard_state.result >= 0) {
                g_memcard_state.error = CARD_ERROR_CREATE_PART;
                if (sceMcClose(g_memcard_state.fd) == 0) {
                    g_memcard_state.state = CARD_GET_INFO;
                    g_memcard_state.cur = 0;
                    g_memcard_state.busy = 0;
                }
                break;
            }
            if (g_memcard_state.result == MC_NOT_FOUND) {
                g_memcard_state.error = CARD_ERROR_WHOLE_NOT_FOUND;
            } else if (g_memcard_state.result == MC_FULL) {
                g_memcard_state.error = CARD_ERROR_WHOLE_FULL;
            } else if (g_memcard_state.result == MC_NO_FORMAT) {
                g_memcard_state.error = CARD_ERROR_WHOLE_NO_FORMAT;
            } else {
                g_memcard_state.error = CARD_ERROR_WHOLE;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        case WHOLE_STEP_CLOSED:
            if (g_memcard_state.result != 0) {
                g_memcard_state.error = CARD_ERROR_WHOLE_CLOSE;
                g_memcard_state.error_card = g_memcard_state.cur;
            }
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        }
        break;
    case CARD_LOOK_FOR_RAC1:
        g_memcard_state.state = CARD_OPEN_RAC1;
        g_memcard_state.sub = 0;
        g_memcard_state.card[g_memcard_state.cur].rac1_save = 1;
    case CARD_OPEN_RAC1:
        switch (g_memcard_state.sub / 5) {
        case 0:
            sprintf(workspace.name, g_str_memcard_slot_format_a, g_memcard_state.sub % 5);
            break;
        case 1:
            sprintf(workspace.name, g_str_memcard_slot_format_b, g_memcard_state.sub % 5);
            break;
        case 2:
            sprintf(workspace.name, g_str_memcard_slot_format_c, g_memcard_state.sub % 5);
            break;
        case 3:
            workspace.name[0] = 0;
            break;
        }
        if ((u8)workspace.name[0] == 0) {
            g_memcard_state.state = CARD_GET_INFO;
            g_memcard_state.cur = 0;
            g_memcard_state.busy = 0;
            break;
        }

        if (sceMcOpen(g_memcard_state.card[g_memcard_state.cur].port, g_memcard_state.card[g_memcard_state.cur].slot,
                          workspace.name, 1) == 0)
            g_memcard_state.state = CARD_READ_RAC1;
        break;

    case CARD_READ_RAC1:
        if (g_memcard_state.result >= 0) {
            g_memcard_state.fd = g_memcard_state.result;
            if (sceMcRead(g_memcard_state.result, g_memcard_save_buffer, 0x2800) == 0)
                g_memcard_state.state = CARD_RAC1_READ;
        } else {
            g_memcard_state.state = CARD_OPEN_RAC1;
            g_memcard_state.sub = (g_memcard_state.sub / 5 + 1) * 5;
            g_memcard_state.busy = 0;
        }
        break;

    case CARD_RAC1_READ:
        if (g_memcard_state.result >= 0x2800) {
            if (sceMcClose(g_memcard_state.fd) != 0)
                break;
            if (save_verify_block_checksum(g_memcard_checked_block) != 0) {
                s32 *p = g_memcard_checked_block + 2;
                if (*p != -1) {
                    s32 flags = g_player_stats[8];
                    do {
                        if (p[0] == 0xA) {
                            u8 *b = (u8 *)(p + 2);
                            s32 prev = flags;
                            flags = prev | 0x80;
                            if (b[0xA] != 0) {
                                flags = prev | 0x81;
                                g_memcard_state.card[g_memcard_state.cur].rac1_save++;
                            }
                            if (b[0x12] != 0) {
                                flags |= 2;
                                g_memcard_state.card[g_memcard_state.cur].rac1_save++;
                            }
                            if (b[0x19] != 0) {
                                flags |= 4;
                                g_memcard_state.card[g_memcard_state.cur].rac1_save++;
                            }
                            if (b[0xD] != 0) {
                                flags |= 8;
                                g_memcard_state.card[g_memcard_state.cur].rac1_save++;
                            }
                            if (b[0x13] != 0) {
                                flags |= 0x10;
                                g_memcard_state.card[g_memcard_state.cur].rac1_save++;
                            }
                            break;
                        }
                        p = (s32 *)((u8 *)p + (((p[1] + 3) / 4) * 4 + 8));
                    } while (*p != -1);
                    g_player_stats[8] = flags;
                }
            }
            g_memcard_state.sub++;
        } else {
            g_memcard_state.sub = (g_memcard_state.sub / 5 + 1) * 5;
        }
        g_memcard_state.state = CARD_OPEN_RAC1;
        g_memcard_state.busy = 0;
        break;
    }
}
