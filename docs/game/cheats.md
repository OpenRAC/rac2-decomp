# Cheats

The cheats of the page Special, Cheats: what each one needs, what it does, and three that the page never shows.

Tags: everything here is what the matched C does, unless it says otherwise. The rows, bytes and points of the table are read
from the disc. How menus and their pages work is in [ui.md](ui.md).

## The page

`Special` is in the start menu only when `has_goodies` is set. `menu_init_pause_state` sets it when `challenge_mode_count` or
`has_double_bolts` of `g_player_stats` is not 0, or when `goodies_always` is.

The page (`cheats_page_update`, `cheats_page_draw`) reads the 12 rows of `g_unlockable_shop_table`. A row has a text, the
byte of `g_cheats` that it turns on, and the skill points that it needs. Nothing is paid: the points stay, and Cross turns a
cheat on or off as soon as `count_skill_points()` is high enough. Before that the row says "???" and the number of points.

## The cheats

| Skill points | Text (USA) | `g_cheats` | What it does |
|---|---|---|---|
| 5 | Ratchet has a big head | 1 | scale of the head 1.57, not 0.875 |
| 7 | Ratchet in a tux | 10 | another skin, texture pack 5 |
| 10 | Clank has a large noggin | 3 | scale of the head 1.8 |
| 12 | Levels are mirrored | 4 | exchanges left and right in the picture and on the pad |
| 15 | Actors have oversized craniums | 0 | bigger heads for the vendor, other people and the actors of the scenes |
| 20 | Ratchet shows his funny side | 9 | another skin, texture pack 6 |
| 25 | Enemies have massive domes | 7 | bigger heads for enemies, mostly 2.5 (`joint_turn_set_cheat_scale`) |
| 30 | Beach Boy | 11 | another skin, texture pack 7 |
| the skill point "That's impossible!" | Snow Dude | 2 | another skin, texture pack 8 |
| never | Flying cars become Sheep | 8 | nothing was found: only the page itself uses this byte |
| never | Left-handed Ratchet | 5 | exchanges left and right in the hero's animations |
| never | Health gives invincibility at max | 6 | the hero can take nanotech with full health too, and each one makes him invincible for 600 frames |

- There are 30 skill points, so Beach Boy needs all of them.
- In the table 90 stands for the skill point "That's impossible!", and 100 for a row that is never drawn and never chosen.
  The code of cheats 5 and 6 still works on the bytes, but no row of the page reaches them.
- The four skins take the place of the armor's textures (`tex_load_pack_to_vram`). With more than one on, the first of this
  order wins: 9, 2, 11, 10. The helmet and the boots are not made while one of them is on
  (`hero_update_items_frame`).
- The save file keeps the bytes (`SAVE_BLOCK_CHEATS_ACTIVATED`), and the challenge mode keeps them too.
- The rows, bytes and points are the same on the discs of the USA (v1.01 and v2.00) and Europe. The discs of Japan and Korea
  were not compared.
