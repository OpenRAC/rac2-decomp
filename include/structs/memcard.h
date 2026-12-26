#ifndef MEMCARD_H
#define MEMCARD_H

#include "common.h"

/* The memory cards and the saves on them.
 *
 * rac1-decomp's include/structs/memcard.h with the changes of RAC2: two cards, four saves on each, and a look at the
 * saves of the first game. */

#define MEMORY_CARDS 2
#define MEMORY_CARD_SLOTS 4

/* MemoryCardState.state: the steps of mc_update_state. Some of them are also a job (MemoryCardState.job) that the
   menus ask for. */
enum CardStep {
    CARD_GET_INFO = 0, /* of each card */
    CARD_GOT_INFO = 1,
    CARD_IDLE = 2, /* starts the job that is asked for */
    CARD_FORMAT = 3,
    CARD_FORMATTING = 4,
    CARD_UNFORMAT = 5,
    CARD_UNFORMATTING = 6,
    CARD_LOOK_FOR_SAVES = 7,
    CARD_CHECK_SAVES = 8,
    CARD_CREATE_SAVE = 9, /* the folder, its icons and four empty saves */
    CARD_CREATING = 10,
    CARD_DELETE_SAVE = 11,
    CARD_DELETING = 12,
    CARD_JOB_LOAD = 13,
    CARD_LOADING = 14,
    CARD_SAVE_GAME = 15, /* the data of the game and of the level that memcard_save made */
    CARD_SAVING_GAME = 16,
    CARD_READ_EMPTY_SAVE = 17, /* from the disc; no job starts it */
    CARD_EMPTY_SAVE_READ = 18,
    CARD_JOB_SAVE = 19, /* MemoryCardState.buf, a whole save */
    CARD_SAVING = 20,
    CARD_READ_SLOTS = 21, /* what each of the four saves has, for the menu */
    CARD_NEXT_SLOT = 22,
    CARD_READING_SLOT = 23,
    CARD_LOOK_FOR_RAC1 = 24, /* a save of the first game: its weapons cost nothing */
    CARD_OPEN_RAC1 = 25, /* sub counts through the five saves of each version of it */
    CARD_READ_RAC1 = 26,
    CARD_RAC1_READ = 27
};
#define CARD_NO_JOB (-1)

/* MemoryCardState.sub: the parts of a step of enum CardStep; each kind of step has its own. Where a part starts
   something on the card, the next one sees the result. */

/* CARD_CHECK_SAVES */
enum CardLookStep {
    LOOK_STEP_COUNT_FILES = 0, /* are all files there, and together as big as they must be? */
    LOOK_STEP_OPEN = 1, /* the first save */
    LOOK_STEP_OPENED = 2,
    LOOK_STEP_READ_SIZES = 3, /* the two sizes at its start (SAVE_SIZES) */
    LOOK_STEP_SIZES_READ = 4,
    LOOK_STEP_CLOSE = 5
};

/* CARD_CREATING. Each file has four parts: open, write, close, and look whether it is closed. The code counts through
   them with sub++. */
enum CardCreateStep {
    CREATE_STEP_CHECK_ROOM = 0,
    CREATE_STEP_MAKE_FOLDER = 1,
    CREATE_STEP_FOLDER_MADE = 2,
    CREATE_STEP_READ_DISC = 3, /* the icons and the empty save */
    CREATE_STEP_WAIT_FOR_DISC = 4,
    CREATE_STEP_OPEN_ICON_SYS = 5,
    CREATE_STEP_WRITE_ICON_SYS = 6,
    CREATE_STEP_CLOSE_ICON_SYS = 7,
    CREATE_STEP_ICON_SYS_CLOSED = 8,
    CREATE_STEP_OPEN_ICON = 9,
    CREATE_STEP_WRITE_ICON = 10,
    CREATE_STEP_CLOSE_ICON = 11,
    CREATE_STEP_ICON_CLOSED = 12,
    CREATE_STEP_OPEN_SAVE = 13,
    CREATE_STEP_WRITE_SAVE = 14,
    CREATE_STEP_CLOSE_SAVE = 15,
    CREATE_STEP_SAVE_CLOSED = 16,
    CREATE_STEP_NEXT_SAVE = 17, /* back to CREATE_STEP_OPEN_SAVE until all four are there */
    CREATE_STEP_OPEN_LAST_FILE = 18, /* the one with the name of the folder; the game does not read it */
    CREATE_STEP_WRITE_LAST_FILE = 19,
    CREATE_STEP_CLOSE_LAST_FILE = 20,
    CREATE_STEP_DONE = 21
};

/* CARD_DELETING */
enum CardDeleteStep {
    DELETE_STEP_FIND_FIRST = 0,
    DELETE_STEP_DELETE_FILE = 1, /* the one that was found; with none left goes on to the folder */
    DELETE_STEP_FIND_NEXT = 2,
    DELETE_STEP_DELETE_FOLDER = 3,
    DELETE_STEP_FOLDER_DELETED = 4
};

/* CARD_LOADING and CARD_READING_SLOT */
enum CardLoadStep {
    LOAD_STEP_OPEN = 0,
    LOAD_STEP_OPENED = 1,
    LOAD_STEP_READ_SIZES = 2,
    LOAD_STEP_SIZES_READ = 3,
    LOAD_STEP_READ_GAME = 4,
    LOAD_STEP_GAME_READ = 5,
    LOAD_STEP_READ_LEVEL = 6,
    LOAD_STEP_LEVEL_READ = 7, /* back to LOAD_STEP_READ_LEVEL for each of the SAVED_LEVELS */
    LOAD_STEP_CLOSE = 8
};

/* CARD_SAVING_GAME */
enum CardSaveStep {
    SAVE_STEP_OPEN = 0,
    SAVE_STEP_OPENED = 1,
    SAVE_STEP_SEEK_GAME = 2, /* past the sizes */
    SAVE_STEP_AT_GAME = 3,
    SAVE_STEP_WRITE_GAME = 4,
    SAVE_STEP_GAME_WRITTEN = 5,
    SAVE_STEP_SEEK_LEVEL = 6, /* to the data of the level that the hero was in */
    SAVE_STEP_AT_LEVEL = 7,
    SAVE_STEP_WRITE_LEVEL = 8,
    SAVE_STEP_LEVEL_WRITTEN = 9,
    SAVE_STEP_CLOSE = 10
};

/* CARD_SAVING */
enum CardWholeSaveStep { WHOLE_STEP_OPEN = 0, WHOLE_STEP_WRITE = 1, WHOLE_STEP_CLOSE = 2, WHOLE_STEP_CLOSED = 3 };

/* The modes of sce_mc_open */
#define MC_READ 1
#define MC_WRITE 2
#define MC_CREATE 0x200

/* What the memory card answers (sceMcRes... in libmc). A card that is not there gives -10 or less. */
#define MC_NEW_CARD -1 /* formatted, but not the one of the last call */
#define MC_NO_FORMAT -2
#define MC_FULL -3
#define MC_NOT_FOUND -4
#define MC_DENIED -5
#define MC_NOT_EMPTY -6
#define MC_TOO_MANY_OPEN -7

#define CARD_TYPE_PS2 2 /* McCard.type */

/* What check_memory_card_at_start returns. */
enum CardCheck { CARD_CHECK_OK = 0, CARD_CHECK_NO_CARD = 1, CARD_CHECK_FULL = 2 };

#define CARD_SAVE_KB 475 /* what the save folder takes */
#define SAVE_FILES 9 /* four saves, three other files, and the entries "." and ".." */

/* MemoryCardState.error: where it went wrong. The words behind the place are the answer of the card. */
enum CardError {
    CARD_ERROR_OF_FORMAT = 1,
    CARD_ERROR_OF_UNFORMAT = 2,
    CARD_ERROR_LOOK_NO_FORMAT = 3,
    CARD_ERROR_LOOK = 4,
    CARD_ERROR_CREATE_NO_FORMAT = 6,
    CARD_ERROR_CREATE_FULL = 7,
    CARD_ERROR_CREATE_NOT_FOUND = 8,
    CARD_ERROR_CREATE_OPEN = 10,
    CARD_ERROR_CREATE_PART = 11, /* only a part was written; also for CARD_JOB_SAVE */
    CARD_ERROR_CREATE_CLOSE = 12,
    CARD_ERROR_CREATE = 13,
    CARD_ERROR_DELETE_NO_FORMAT = 14,
    CARD_ERROR_DELETE_NOT_FOUND = 15,
    CARD_ERROR_DELETE_DENIED = 16,
    CARD_ERROR_DELETE_NOT_EMPTY = 17,
    CARD_ERROR_DELETE = 18,
    CARD_ERROR_LOAD_NO_SLOT = 19, /* no save chosen */
    CARD_ERROR_LOAD_TOO_MANY_OPEN = 20,
    CARD_ERROR_LOAD_DENIED = 21,
    CARD_ERROR_LOAD_OPEN_NOT_FOUND = 22,
    CARD_ERROR_LOAD_OPEN_FULL = 23,
    CARD_ERROR_LOAD_NO_FORMAT = 24,
    CARD_ERROR_LOAD_NOT_FOUND = 25,
    CARD_ERROR_LOAD_FULL = 26,
    CARD_ERROR_LOAD_PART = 27, /* only a part was read */
    CARD_ERROR_LOAD = 28,
    CARD_ERROR_SAVE_NO_SLOT = 29,
    CARD_ERROR_SAVE_TOO_MANY_OPEN = 30,
    CARD_ERROR_SAVE_DENIED = 31,
    CARD_ERROR_SAVE_OPEN_NOT_FOUND = 32,
    CARD_ERROR_SAVE_OPEN_FULL = 33,
    CARD_ERROR_SAVE_NO_FORMAT = 34,
    CARD_ERROR_SAVE_NOT_FOUND = 35,
    CARD_ERROR_SAVE_FULL = 36,
    CARD_ERROR_SAVE_PART = 37,
    CARD_ERROR_SAVE = 38,
    CARD_ERROR_WHOLE_NO_SLOT = 39, /* these are for CARD_JOB_SAVE */
    CARD_ERROR_WHOLE_NOT_FOUND = 40,
    CARD_ERROR_WHOLE_FULL = 41,
    CARD_ERROR_WHOLE_NO_FORMAT = 42,
    CARD_ERROR_WHOLE_OPEN = 43,
    CARD_ERROR_WHOLE_CLOSE = 44,
    CARD_ERROR_WHOLE = 45,
    CARD_ERROR_SIZES_TOO_MANY_OPEN = 10000, /* these are for the sizes at the start of the first save */
    CARD_ERROR_SIZES_DENIED = 10001,
    CARD_ERROR_SIZES_OPEN_NOT_FOUND = 10002,
    CARD_ERROR_SIZES_OPEN_FULL = 10003,
    CARD_ERROR_SIZES_NOT_FOUND = 10004,
    CARD_ERROR_SIZES_FULL = 10005,
    CARD_ERROR_SIZES_PART = 10006,
    CARD_ERROR_SAVE_OUTDATED = 10007,
    CARD_ERROR_WHOLE_OUTDATED = 10008,
    CARD_ERROR_NO_JOB_CARD = 10010
};

/* What save_pack_records can make at most, for the game and for a level. */
#define GAME_DATA_MAX 0x2800
#define LEVEL_DATA_MAX 0x1000
#define SAVED_LEVELS 28

/* McCard.save_index */
#define CARD_SLOT_NONE -1 /* the saves are there, none chosen yet */
#define CARD_NO_SAVES -2
#define CARD_ERROR -4

/* The time from the clock of the console, as sceCdReadClock gives it: each number is two decimal digits (BCD). */
typedef struct SaveClock {
    u8 status;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} SaveClock;

/* What the menu shows of a save. */
typedef struct McSaveSlot {
    s32 level; /* 0x00: where the hero was; -1: the save is empty */
    s32 bolts; /* 0x04 */
    s32 challenge_mode_count; /* 0x08: how often the game was started again in challenge mode */
    s32 time; /* 0x0C: play time in ticks */
    SaveClock clock; /* 0x10: when it was made */
    s32 is_broken; /* 0x18: its checksum is wrong */
} McSaveSlot; /* 0x1C */

typedef struct McCard {
    s32 port; /* 0x00 */
    s32 slot; /* 0x04 */
    s32 type; /* 0x08: CARD_TYPE_PS2 */
    s32 free; /* 0x0C: KB */
    s32 result; /* 0x10: what the card answered last: 0 the same card as before, else MC_... */
    s32 format; /* 0x14: 1: it has a format */
    s16 save_index; /* 0x18: the save that is used, or CARD_... */
    s16 slot_being_read; /* 0x1A */
    s32 rac1_save; /* 0x1C: 0: not looked for; 1: none; more: how many of its weapons the hero gets, + 1 */
    s32 used_blocks; /* 0x20: KB of a save folder that is not complete; 0 for a good one */
    s32 outdated_parts; /* 0x24: how many of the two sizes on the card differ from this game's; after a load, how many
                           parts did not fit */
    s32 game_data_size; /* 0x28: as the save on the card has them */
    s32 level_data_size; /* 0x2C */
    McSaveSlot slots[MEMORY_CARD_SLOTS]; /* 0x30 */
} McCard; /* 0xA0 */

/* g_memcard_state */
typedef struct MemoryCardState {
    McCard card[MEMORY_CARDS]; /* 0x000 */
    s32 cmd; /* 0x140 */
    s32 result; /* 0x144 */
    s32 chosen_card; /* 0x148: -1: none */
    s32 cur; /* 0x14C: the card in work */
    s32 level_index; /* 0x150: the level whose data is read or written */
    s32 busy; /* 0x154: 1 while the card works */
    s32 fd; /* 0x158: the open file */
    s32 state; /* 0x15C: enum CardStep */
    s32 sub; /* 0x160: the part of the step: LOOK_STEP_, CREATE_STEP_, ... */
    s32 job; /* 0x164: what to do next: a state, CARD_JOB_..., -1: nothing */
    s32 job_card; /* 0x168 */
    s32 error; /* 0x16C: enum CardError, 0: none */
    s32 error_card; /* 0x170 */
    void *buf; /* 0x174: what is read or written now; the save to write */
    s32 size; /* 0x178: its bytes */
    s32 save_requests; /* 0x17C: memcard_save adds its request */
    s32 info_card; /* 0x180: the card that CARD_GET_INFO asks now */
    s32 idle_frames; /* 0x184: after 11 frames without a job the cards are asked again */
} MemoryCardState; /* 0x188 */

extern MemoryCardState g_memcard_state;

#endif /* MEMCARD_H */
