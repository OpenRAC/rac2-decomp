# The memory card

How the game saves. The shapes and the names of all steps and errors are in
[`structs/memcard.h`](../../include/structs/memcard.h). The page follows the second half of rac1-decomp's
`docs/game/disc_and_memory_card.md`. Statements without a tag are what the matched C does; (data) comes from the
executable of the USA version v1.01.

## How it works

`libmc` starts one job at a time on the IOP and `sceMcSync` gives its result later.
[mc_update_state](../../src/game/gameplay/mc_update_state.c) is built on that: a state machine that takes one step per
call, once a frame. While a job of `libmc` is running (`busy` is 1) it only asks whether it is done. `state` is the step
(`enum CardStep`), `sub` the part of the step: each kind of step has its own enum, such as `CREATE_STEP_WRITE_ICON` or
`LOAD_STEP_READ_LEVEL`.

The cards in both ports are looked at. With no job the game asks for the type, free space and format of both every 11
frames, so it notices when a card is taken out. The menus ask for work by putting a job in `g_memcard_state.job`:

| Job | What happens |
|---|---|
| `CARD_FORMAT` | formats the card, when it is not formatted |
| `CARD_LOOK_FOR_SAVES` | lists the folder; it is good when all nine entries are there with the right names and have together 475 or 476 KB; then reads the head of each of the four saves for the menu |
| `CARD_CREATE_SAVE` | makes the folder with `icon.sys`, the icons and four empty saves; needs 475 KB. The empty save comes from the disc |
| `CARD_JOB_LOAD` | reads the save in slot `save_index` into memory |
| `CARD_SAVE_GAME` | writes the data of the game and of the level that the hero was in, over the old ones; [MemcardSave](../../src/game/save/memcard_save.c) prepares them |
| `CARD_JOB_SAVE` | writes a whole save from memory (`buf`) |
| `CARD_DELETE_SAVE` | deletes the files and then the folder |
| `CARD_LOOK_FOR_RAC1` | looks for a save of the first game, see below |

After each job the state goes back to `CARD_GET_INFO`. When something fails, `error` gets a number that says where;
`enum CardError` has a name for each.

## What the player sees

A second state machine, on top of the jobs, decides which question or warning is on the screen. `g_save_menu_screen` is
its step ([`enum SaveScreen`](../../include/enums/save_screen.h)) and `g_map_state_handlers` has one function for each
step; [map_update_state_machine](../../src/game/system/load_start_disc_entry_by_id.c) calls it once a frame. The steps
are named after the texts that they show (data):

1. `SAVE_SCREEN_NO_CARD` and `SAVE_SCREEN_LOOKS_FOR_CARD` wait for a card.
2. A card without a format goes to `SAVE_SCREEN_INSERT_GAME_CARD`. On a page that can make a save the game asks whether
   to format it (`SAVE_SCREEN_ASK_FORMAT`), and then creates the save file at once.
3. `SAVE_SCREEN_START_CHECK` and `SAVE_SCREEN_CHECKS` look for the saves. The result is `SAVE_SCREEN_READY`,
   `SAVE_SCREEN_NO_SPACE` or `SAVE_SCREEN_NO_SAVE_FILE`, which asks whether to create one (`SAVE_SCREEN_ASK_CREATE`).
4. While the game runs the step is `SAVE_SCREEN_AUTO_SAVES`. A save goes to `SAVE_SCREEN_SAVES` and back. When the card
   is taken out it is `SAVE_SCREEN_CARD_REMOVED`, and the game saves no more until the player saves in the menu.

`g_save_menu_flags` (`SAVE_FLAG_...`) carries the answers of the player and what went wrong from one step to the next.
The texts are drawn by [menu_draw_message_panel](../../src/game/ui/display/menu_draw_message_panel.c) and the buttons
are read by [UpdateModalState](../../src/game/gameplay/update_modal_state.c), both in `GAME_MODE_MESSAGE` with
`MESSAGE_MEMORY_CARD` ([`enum MessageMode`](../../include/enums/message_mode.h) has the other messages).

## A save

A save file starts with two sizes: of the data of the game (up to 0x2800 bytes) and of the data of one level (up to
0x1000). Then comes the game's part and one part for each of the 28 levels. So saving in a level writes only two parts
of the file. When the sizes on the card are not the ones that this version of the game has, `outdated_parts` is not 0
and the game does not save over it.

[save_pack_records](../../src/game/save/memcard_get_data_size.c) and
[MemcardRestoreData](../../src/game/save/memcard_restore_data.c) copy the parts from and to the memory, by two lists of
records, `g_save_record_layout_main` and `g_save_record_layout_slot`.

What the menu shows of a save is `McSaveSlot`: the level, the bolts, how often the game was started again, the time and
the date.

## Weapons from the first game

The vendor's menu can look for a save of the first game. It tries the five saves of the three versions, one after the
other (data):

| Version | Name |
|---|---|
| USA | `BASCUS-97199RATCHET/save%d.bin` |
| Europe | `BESCES-50916RATCHET/save%d.bin` |
| Japan | `BISCPS-15037RATCHET/save%d.bin` |

In a save whose checksum is right it looks for record 10, the items that the hero had. Five of them are for free in this
game when the hero had them in the first one: Bomb Glove, Walloper, Decoy Glove, Visibomb Gun and Tesla Claw. Each has a
bit in `g_special_items_bought_flags`. `rac1_save` of the card is 1 when nothing was found and 1 more for each
weapon.

## What changed since the first game

| | First game | This game |
|---|---|---|
| Cards | port 1 | both ports |
| Saves | five | four |
| Room on the card | 350 KB | 475 KB |
| Steps | 24 | 28, the last four for the saves of the first game |
| Errors | the same numbers and names | |
