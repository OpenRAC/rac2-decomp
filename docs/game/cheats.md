# Cheats

The cheats of the page Special, Cheats: what each one needs, what it does, and three that the page never shows. Then the
secret [button codes](#the-button-codes).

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

## The button codes

The retail game still has a list of button codes. They work on the disc as it is. A short web search did not find
them. Each code is 20 presses long.

1. Open the menu with Start.
2. Hold L1 and R2, and no other shoulder button. Keep them held.
3. Press the 20 buttons of the code. No sound tells that it worked, except for a skill point.
4. Let go of L1 or R2 before the next code: that starts again from zero.

`process_unlock_code_input` does this in every frame of the menu. It is in every level and in the title program, on
all five releases. The codes are not stored as a list: button `j` of code `n` is
`g_unlock_code_table[(j * n + n) & 0xFF]`, and the table is the same on every disc. The function comes from RAC1,
which has it too.

| Codes | What they do |
|---|---|
| 0 to 55 | the hero owns the item |
| 56 to 73 | the level counts as visited (levels 1 to 18) |
| 74 to 79 | set one of the first six bytes of `g_game_flag_table`, see [`enum ProgressFlag`](../../include/enums/progress_flag.h) |
| 80 to 109 | give a skill point, with its message |
| 110 to 144 | are accepted, but do nothing |

**Tested** on USA v1.01 in PCSX2: the Fireboots, item 34, the R.Y.N.O. II, the levels Oozla and Feltzin System, one
story byte and two skill points. The R.Y.N.O. II and a skill point were also tested in the OpenRAC port. The R.Y.N.O.
II is in the Quick Select at once. Items 34 and 35 are owned then, but no page of the menu shows them.

![A code gives a skill point](../assets/cut-content/button-code.gif)

![The R.Y.N.O. II after its code](../assets/cut-content/button-code-ryno.webp)

U, D, L and R are up, down, left and right on the D-pad. S is Square and C is Circle.

| Gives | | Code |
|---|---|---|
| Item | the plain pack of Clank (RAC1) | `DLDRL DDUUR SUSUC DUSLL` |
| Item | Heli-Pack | `CLRSS ULRUU UDDRL DCURL` |
| Item | Thruster-Pack | `SRLSS RSUCC LLUUC LRURS` |
| Item | Hydro-Pack | `LRDUR UUDSL RURUU DUDCD` |
| Item | Mapper | `DRDLS URRDU RUDUR RLSSD` |
| Item | Commando Suit | `LSURU DRDUL LDLRD RSSRC` |
| Item | Armor magnetizer | `DDUUC SDUDU LDCSD SRCUD` |
| Item | Levitator | `RSRUC LULUS SDDDU CUDSR` |
| Item | Clank zapper | `LUSUL RRLLS UDLCS CULLC` |
| Item | OmniWrench | `RUUDL UUDDD DSULD LLUDL` |
| Item | Suck Cannon (RAC1) | `DDSDU RDLCD LUCCL DLRDC` |
| Item | Bomb glove | `RLURU UURSD CLCDS RDLRU` |
| Item | Swingshot | `LRCLC URDDU SDLSU LRRCU` |
| Item | Visibomb | `SRDDL DRRSC CLDRL RSRDD` |
| Item | Glove of Doom (RAC1) | `RCUCR ULSRU ULLDR SSCSU` |
| Item | Sheepinator | `DUSUU DSSCD LURLR RCCLL` |
| Item | Decoy glove | `RCLRR CSRUS LDDRC DSLRS` |
| Item | Tesla claw | `SULLS DDCDR CLCUU DULSS` |
| Item | Gravity boots | `DUDUR SLLCS CLRCU LCLLS` |
| Item | Grindboots | `UURLS DCCLC RLRDC DLDCS` |
| Item | Glider | `DSSUC RUSLR CSDRD RDRRL` |
| Item | Chopper | `UDUDD SLLUL LRRLL RRCRR` |
| Item | Pulse rifle | `SCCSS USRUS RUSLL SCULC` |
| Item | Seeker gun | `DDRLD UCDRC RRUDU CRUDL` |
| Item | Hoverbomb gun | `USDDD CCULR LCRLS CURDL` |
| Item | Blitz gun | `LRURD LDRLU DLDSS LCRSD` |
| Item | Minirocket tube | `CRRCD DURSC DUUUS DRRSC` |
| Item | Plasma coil | `RLUDU DSLRU CLUSU RCLRL` |
| Item | Lava gun | `CDRSU RRRDS RCLSL LLSRD` |
| Item | Lancer | `RDDRC LRRRD DRCLR RRDDR` |
| Item | Synthenoid | `SRLDS LCLLC LDRCR SRUCU` |
| Item | Spiderbot glove | `CCUSU LDSCU LRRCC RRSUL` |
| Item | no name | `SURDS SSUUL RSRRD DDLRL` |
| Item | the cut [mine thrower](cut_content.md#the-mine-thrower-item-34) | `UUDSD ULRCL DCURL DSSDD` |
| Item | the cut [Fireboots](cut_content.md#the-fireboots-item-35) | `SCLUR DDURC DLULD LCCRD` |
| Item | Dynamo | `CRCRS DRDLS CRDSR DUDSR` |
| Item | Bouncer | `SRCUL RRRRU RUUCL RDSSR` |
| Item | Electrolyzer | `ULDCR LUDLS SRLDL RLDRR` |
| Item | Thermanator | `LURSD SCUUC LLDDS SRRLD` |
| Item | a second Sheepinator | `UUSLS LCLLS CRCRL CCCRU` |
| Item | Miniturret glove | `DLRDL SCLDD RCRUS CLLRU` |
| Item | Gravity bomb | `ULDCC LDDDS DSLLU LLUCR` |
| Item | Zodiac | `CUDDU RULSU RLLLS DCURD` |
| Item | R.Y.N.O. II | `SURSR SRRRL SULDS RRLUR` |
| Item | Shield charger | `RLSLS DLDCR SDLUU LCRSD` |
| Item | Tractor beam | `DDSLL RLRCR SDRCD RDDSL` |
| Item | Megacorp helmet | `RULDS CRSRR URSDD SUCSU` |
| Item | Biker helmet | `CSURS ULSUC CLRLD RUDCR` |
| Item | Qwark statuette | `UURLR CCRUC RSDCC DLUUL` |
| Item | Box breaker | `DLUDC RDCUL LRSUR DCLCS` |
| Item | Infiltrator | `CUDUD DCLLD DSURU LSRRU` |
| Item | a second pair of Grindboots | `SDCUR CLCRL USSCU DULSR` |
| Item | Walloper | `LSSCR CRSRC RUUSL RCDDR` |
| Item | Charge boots | `RRLRU LSLRD LCUSU RSLUD` |
| Item | Hypnomatic | `LCUDC LLRDR CDSRR SUSUC` |
| Level | Oozla | `RCDRC UUDRC SSRUU CDSRS` |
| Level | Maktar nebula | `ULULS UCURR CDRRC CSCDU` |
| Level | Endako | `LDDLU LSRLL UDRUD LLRCC` |
| Level | Barlow | `RLUCR SURSU DCSLL DDCDD` |
| Level | Feltzin system | `DSRRS CSLSD URCSC RRUCU` |
| Level | Notak | `DSCLU LRRLL RCUCU LRSRL` |
| Level | Siberius | `DRLRD RLRDR LRDRL RDRLR` |
| Level | Tabora | `UDLCS URLLR URRSL SDURS` |
| Level | Dobbo | `RDLLC DCSUU RUUUD RUSRU` |
| Level | Hrugis cloud | `SUURD UCUDR UUSUR DCCSL` |
| Level | Joba | `CSLSU RCRSL LDCSL DDRRL` |
| Level | Todano | `SRLSD RDUCS DLRLL LSDCS` |
| Level | Boldan | `UDSUL SRDLL SUSUD DSLCD` |
| Level | Aranos prison | `DSCLL URRRL DUURL RUCSD` |
| Level | Gorn | `USURL CRDSD UDLLR RRSLC` |
| Level | Snivelak | `LULUC CRUDD SDRCD SRCLD` |
| Level | Smolg | `CUDUC LLLCD SDURL CRDSR` |
| Level | Damosel | `CUUUL UDLSD LDLDC CUUDC` |
| Story | `g_game_flag_table[0]` | `RRDDS RSDDR CSCUC LRLSL` |
| Story | `g_game_flag_table[1]` | `RCCDR CULRS DUSSD DCUUC` |
| Story | `g_game_flag_table[2]` | `RURRU UCRSR ULSCU RSSCU` |
| Story | `g_game_flag_table[3]` | `DRRLU DLDRU CDDUU LDSLU` |
| Story | `g_game_flag_table[4]` | `LCLDS RDRDR RLSDC RLCLD` |
| Story | `g_game_flag_table[5]` | `DCLCS RLSRU RLCSR SDSDU` |
| Skill point | That's impossible | `USSUC LDSRD UUUSC RCDUL` |
| Skill point | Wrench ninja blade to blade | `DSSRD RSRSD DDLRL DDRLS` |
| Skill point | Speed demon | `ULLLS RRCCU ULCRL DURLS` |
| Skill point | How fast was that | `RURUC CDLCU CLDSU LSSDS` |
| Skill point | No shocking developments | `LDSLD CUCLU SLLDR DCRUS` |
| Skill point | Heal your chi | `RDSUS RDSLU CSLUS RRRCL` |
| Skill point | Be a moon child | `LCLDS SLLUR RRDDU RUDSR` |
| Skill point | Midtown insanity | `DSLSC ULRSL RUSDL SSRUC` |
| Skill point | Dukes up | `UDRLU LLDUD DRULU CSUDL` |
| Skill point | Nothing to see here | `DCRDR CSUUS SCDSR CLUUL` |
| Skill point | You're my hero | `USSRL UDRLR CLDLS LLDUD` |
| Skill point | Moving violation | `RRDCL SURSC RURUC DCRCC` |
| Skill point | Old skool | `LLDDR DULRD RLLUD RDUSL` |
| Skill point | Prehistoric rampage | `RSCSL RRRRC DCRCD LDDDD` |
| Skill point | Vandalize | `DLRRR DCRDL RRRDC RDLRR` |
| Skill point | Smash and grab | `DUSDS UCLRC DDRRS SUSUU` |
| Skill point | You can break a snow dan | `UDCSR RDSCU SRSUS RDDUL` |
| Skill point | Planet buster | `LLLDR URURD USDUD DLSDL` |
| Skill point | Wrench ninja ii massacre | `SRUSC LLRDR RCSDC DSLDD` |
| Skill point | 2b or not 2b hit | `CCRUS LLUSR RLSUS LRDRD` |
| Skill point | Bye bye birdies | `ULCRC SCDUL URSUS DLUUR` |
| Skill point | Destroy all breakables | `SCCUD ULRDL CUUCD RLDSR` |
| Skill point | Try to sleep | `LDRCL RUDLS DRUCU RRLSR` |
| Skill point | Nano to the max | `RSUSD LDUUD DLRSS SSUUD` |
| Skill point | Robo rampage | `UUDLD SRLRU SRULS CRCDU` |
| Skill point | Clank needs a new pair of shoes | `LRUDD DRLLS RCLDS CUURU` |
| Skill point | Weapon envy | `DUCCL SCDLR SSSRU LURCR` |
| Skill point | Safety deposit | `CDDDS SULCR SLCSL DRUDD` |
| Skill point | Operate heavy machinery | `SCCSC USRDR RUUCC RRLUR` |
| Skill point | Nice ride | `LDRLD CDDCL LDSDR LRCRD` |
