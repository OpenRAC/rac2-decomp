# Menus and HUD

The HUD and all the menus of a level are built from the same few widgets. The layouts are in
[`include/structs/ui.h`](../../include/structs/ui.h), the code in `src/game/ui/`, with some of it still in
`src/game/text/`, `src/game/render/` and `src/game/gameplay/`.

Tags: everything here is what the matched C does, unless it says (assumed). Nothing was watched in the running game.

## One block of memory

`g_ui` points to one block, `UiState`. `ui_init` builds it at the start of a level, always in the same order:

| Offset | What |
|---|---|
| 0x00004 | `cells`: the memory of the pool, 0x8700 bytes |
| 0x08710 | `images`: the image table, read from the disc |
| 0x36F10 | `pool` |
| 0x36F28 | `hud`: the HUD, its bars and its two text boxes |
| 0x39140 to 0x3F348 | the screens, one after the other |
| 0x3F34C | `draw`, `update`: draws and moves the game under the menus |
| 0x3F368 | `update_hook`, `draw_hook`, `hooks`, `late_hooks` |

The functions whose names start with `resident_` only look if `g_ui` is there and pass the call on to one screen.

## Widgets

Every widget starts with `UiWidget`: pointers to its place, its size, its colours and whether it is visible. They
point to **cells** of the pool, 16 bytes each (`pool_alloc_cell`). A widget can use the cell of another one
(`widget_share_scale`, `widget_share_visible`): then both change together, and the `..._is_shared` flag says that the
cell must not be freed twice.

| Record | What it is | Functions |
|---|---|---|
| `UiSprite` | a flat shape of the image table | `sprite_*` |
| `UiBar` | a bar that fills from the left | `bar_*` |
| `UiIcon` | an icon with frames, as the items use | `icon_*` |
| `UiLabel` | a line of text; `alignment` is left, centre or right | `label_*` |

A shape can have several poses. `UiSprite.frame` says which one, and it may lie between two. The HUD uses it to fit the
panel to the number: a count with more digits has a higher frame and so a wider panel. The list of choices uses it to
move the highlight: the frame is the number of the row.

## Movement

| Record | What it does |
|---|---|
| `UiKeyframes` | moves one cell through up to 4 keys. `loop`: 0 stops, 1 starts again, 2 goes back |
| `UiMorph` | moves a colour and up to two cells from one state to another |

`time` goes from 0 to 1 by `speed` each frame, or back when `direction` is -1. `keyframes_start` and
`morph_start_forward` / `morph_start_backward` start them, `keyframes_update` and `morph_update` do one step.

## The HUD

`UiHud` has three parts that come and go by themselves, and the health (`UiMeter`).

| Part | Shown with | Hidden when |
|---|---|---|
| ammo and weapon | `hud_show_ammo` | `ammo_timer` is 0 |
| bolts | `hud_show_bolts` | `bolt_timer` is 0 |
| quick select ring | `hud_show_ring` | `ring_timer` is 0 |
| health | `meter_show` | `show_timer` is 0 |

- The number at the right is the bolts (`hud_set_bolt_counter` says where to read them). With
  `hud_set_counts_other_items(1)` it counts something else and has another icon.
- Ammo is low at a tenth of the maximum, and at least at 1. Then the number changes colour and size.
- When the maximum health changes, the health stays on the screen for 300 frames and flashes for 180.
- The experience bar under the health is `UiMeter.experience`.

### Elements: counters and pictures of a level

A level shows its own counters and pictures with the older HUD of RAC1 (`HudElement` in
[hud.h](../../include/structs/hud.h), 13 of them).

1. `hud_set_slot_contents` says what an element shows: an icon, a number to follow, and its three functions (`init`,
   `update`, `draw`). If the element still shows something else, the new contents wait in the `next_` fields until the old
   ones have slid out.
2. While it is shown, `slide` goes from `HUD_SLIDE_HIDDEN` (-6) to `HUD_SLIDE_SHOWN` (24). `timer` counts the frames until it
   hides. `HUD_KEEP_VISIBLE` stops that timer.
3. The number on the screen (`shown`) walks to the real one (`target`).

An icon is a row of `g_hud_icons`: some frames of `g_hud_frames`, and each frame names a row of `g_hud_palettes` and
`g_hud_images`. The pictures come in 8 banks. `hud_load_banks` loads the ones that a level needs; the pixels of the others
keep `HUD_NOT_LOADED`.

## The screens

| Record | Screen |
|---|---|
| `UiChoiceList` | the start menu, and other lists of up to 7 choices |
| `UiWeaponScreen` | the 24 weapons with ammo and level |
| `UiGadgetScreen` | the gadgets |
| `UiItemScreen` | items, armour and collected things |
| `UiQuickSelectScreen` | puts weapons in the quick select ring |
| `UiMapScreen` | the map |
| `UiPlanetScreen` | the name, counters and text of a place |
| `UiMissionScreen`, `UiListScreen` | lines of text |
| `UiTabScreen` | three lists with tabs |
| `UiItemListScreen` | a list of item icons at the side |
| `UiHelpLogScreen` | the help texts the player has seen |
| `UiPopup` | a question |
| `UiToggleScreen` | an option with a few values: controls, camera, help desk, subtitles, vibration, widescreen, progressive scan |
| `UiSoundScreen` | the two volumes and the kind of sound |
| `UiListMenu`, `UiSmallListMenu`, `UiListPage` | lists of texts in different frames |
| `UiCircleMenu` | entries on a circle |

A screen has the same four functions: `_construct` (once, in `ui_init`), `_init`, `_update` (gets the buttons, gives
back what was chosen) and `_draw`. Most have a `UiPromptBar`: the buttons and texts at the bottom.

What `weapon_screen_update` and the others show comes from the tables of [weapons.md](weapons.md).

## The pause menu

The widgets above only draw. Which screen is open, where Triangle goes and what comes after the menu is an older system
on top of them, and it is RAC1's: see `docs/game/ui.md` of
[rac1-decomp](https://git.openrac.dev/OpenRAC/rac1-decomp). The records are in
[`include/structs/menu.h`](../../include/structs/menu.h).

| Record | What it is |
|---|---|
| `MenuSystem` (`g_menu_system`) | the open menu: its state, page now and next, what comes after closing, memory |
| `MenuPage` | 14 places, a screen for each place, the page to go back to, and which screen has the focus |
| `MenuScreen` | `update`, `draw`, `enter`, `leave`, its area, and data of its own kind |

`MenuScreen` did not change from RAC1. In `MenuSystem` everything after the first fields lies 0x10 further. A page has
places on the flat screen; RAC1 had an animated 3D panel for each. Many RAC2 pages have only one screen, and its four
functions call the widgets: `sound_page_update` runs `UiSoundScreen`.

### Opening and closing

`menu_init_pause_state` gets the kind of menu (`enum MenuKind`): it stops the sounds and sets the start values.
`menu_enter_pause_state` picks the first page, keeps the camera and shares out the memory. After that
`menu_update_pause` runs once a frame:

| State | What happens |
|---|---|
| `MENU_SETS_UP`, `MENU_SETS_UP_2` | the two steps of opening |
| `MENU_CHANGES_PAGE` | `next` becomes the current page |
| `MENU_IS_OPEN` | `menu_update_pause_widgets`: `enter` on the first frame, then `update` of every screen |
| `MENU_IS_CLOSING` | a short wait, then `close_request` says what comes next |

- A screen closes the menu by returning something other than 0 from `update`. The menu stays open for the first 10
  updates in any case (`menu_close_and_save_choices`).
- A screen sets `g_menu_system.next` to change the page. All old screens then get `leave`.
- Triangle is `menu_go_back()` nearly everywhere: to `MenuPage.back`, or out of the menu when there is none and
  `close_locked` is 0. It is an inline function. The original has the same 12 instructions about 100 times.
- After a movie or a scene the menu opens again where it was: `return_page`, `return_kind`.
- `Special` is in the start menu only when `has_goodies` is set. Its page Cheats has [a page of its own](cheats.md).

### The pages

Pages without a name in the table are only reached through the data of another page.

| Page | Under | What |
|---|---|---|
| `g_page_start` | | the start menu |
| Weapons, `g_page_gadgets`, `g_page_quick_select`, Items | start | the widget screens of the same name |
| Help | start | Monsterpedia, Help Log, Controls, Moves, Weapons, Gadgets, Ship |
| `g_page_options` | start | Help Desk, Save, Load, Controls, Sound, Camera, Subtitles, Quit Game |
| Special | start | Cheats, Skill Points, Movies, Short Cuts, Random Stuff, First Person Mode |
| `g_page_random_stuff` | special | Clank's Day at Insomniac, Sheep Blasters, Space-ish Wars, Paintings, Endorsement Deals |
| `g_page_map`, `g_page_map_missions` | | the map and its list of missions |
| `g_page_planets`, `g_page_planet_missions` | | the planet to fly to, and its missions |
| `g_page_save_question` | | "save now?" |
| `g_page_save_at_end`, `g_page_save_at_end_question` | | saving after the last movie |
| `g_page_title` | | New Game, Load, Options; the options add widescreen and progressive scan |
| `g_page_level_select` | | the planets that were visited, to fly to one at once. Nothing opens it: left over from the development (assumed). Opened by hand in the running game before any planet was visited, it searches for one forever |

What the entries of the start menu are depends on where the player is: a race has Continue Race, Restart Race, Choose
Challenge, Options and Exit To Level.

Sheep Blasters and Space-ish Wars are not pages. The entry creates a moby (class 4917 and 2189) that runs the game.

### Kinds of screens

| Data | Functions | Used for |
|---|---|---|
| `MenuList` | `menu_list_update`, `RenderLocalizedUiEntryList`, `menu_list_draw` | texts; Cross does the `MenuListAction` of the entry |
| `MenuLabel` | `menu_label_update`, `menu_label_draw`, `menu_label_enter` | a text: fixed, or of the chosen entry, item or level |
| `MenuPicture` | `UpdateMenuResourceStream`, `menu_picture_draw` | pictures from the disc, with two buffers in turn |
| `MenuGrid` | `weapon_grid_menu_update`, `DrawMenuItemGrid` | items in rows and columns |
| `MenuOptionList` | `menu_toggle_list_update`, `DrawCheatsMenu` | things that are on or off |
| `MenuChoiceList` | `menu_choice_list_update`, `DrawMenuChoiceList` | settings with up to four values |

### Left over from RAC1

These pages are still on the disc, but nothing opens them (read from the page table of the USA program):

- RAC1's goodies: skill points, epilogue, sketchbook, commercials, cheats, cinematics and movies of the levels.
- RAC1's title menu with its options, sound and video pages.

They use the older screens (`MenuGrid`, `MenuOptionList`, `MenuChoiceList` and lists with pictures), which is why that
code is still there.

## Hooks: how a level adds its own

`level_run_callbacks` moves everything once a frame, `level_run_callbacks_and_draw` draws it:

1. `update_hook` (`draw_hook`). When it returns something other than 0, the update stops here.
2. The four `hooks`, then two `late_hooks`. When one of them returns something other than 0, the game under it is not
   moved or drawn.
3. `update` (`draw`): the game itself.

A level adds a late hook with `ui_set_late_hook` and takes it out with `ui_clear_late_hook`. There is room
for 32, but the code uses only slots 0 and 1.

## The other versions

PAL and NTSC v2.00 have longer labels: 0x58 bytes and not 0x48. The new fields (`fits`, `max_width`, `full_scale`) make
a text smaller until it fits. So everything after the first label is at another offset. Their files include
`structs/ui_pal.h` or `structs/ui_us2.h`, which choose the layout. The weapon screen also has other parts in each of
the three versions.
