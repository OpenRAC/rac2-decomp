# Cut content

Weapons, cutscenes, missions, menus and objects that are still on the USA disc (v1.01), but that the player never gets.
The [other releases](#the-other-releases) are compared near the end. Messages of the developers and other texts are in
[datamining.md](datamining.md).

Where facts come from: **(code)** read from the C; **(data)** read from the disc; **(played)** seen in the running game,
with its memory changed; **(assumed)** a guess that fits; **(others)** what other people wrote, not checked here. A line
without a tag is (code) or (data). The [last part](#how-it-was-looked-up) says how it was looked up.

The pictures are from the OpenRAC port. The ones from PCSX2 say so.

## Weapons

| Weapon | What is left |
|---|---|
| Item 34, a mine thrower | all of it: code, model and sounds. Only a name and an icon are missing. It works (played) |
| Item 35, the Fireboots | the code and a model. No name and no icon. The boots show, the fire does not (played) |
| Class 1485, "Swarm Gun" (others) | only the model and sounds: a dark grey cannon for two hands, without a texture |
| Class 3655 | only the model and sounds: an orange and blue launcher, an earlier Zodiac (assumed) |
| Item 33, a kind of glove (assumed) | only a row in the weapon table |
| Item 15, Glove of Doom of RAC1 | a row, the model and sounds. Ratchet swings it, but nothing is thrown (played) |
| Item 11, Suck Cannon of RAC1 | only a row. See [hero_items.md](hero_items.md#left-over-from-rac1) |
| Item 40, a second Sheepinator | a row with an icon of its own and no name |
| An older Spiderbot (assumed) | the code and a model, only on Oozla |
| An orb for the Bomb Glove | the code and a model |

The items are in [`enum ItemId`](../../include/enums/item_id.h). The models of the weapons are in `held_items` of
[`disc_table.h`](../../include/structs/disc_table.h): 42 of its 48 places have a class, and 1485 and 3655 are in no row of
`g_weapon_table`, in no level and in no code. To see them, their class was put into the row of item 34.

| Class 1485 | Class 3655 | The real Zodiac, to compare |
|---|---|---|
| ![A dark grey cannon for two hands](../assets/cut-content/class-1485.webp) | ![A large orange and blue launcher](../assets/cut-content/class-3655.webp) | ![The Zodiac](../assets/cut-content/zodiac-for-comparison.webp) |

### The mine thrower (item 34)

`UpdateProjectileThrower` (class 2078) throws the mines, `UpdateHeldBot` (class 2079) is a mine, and `UpdateMobyLinks`
makes the links between them. All 27 levels have the code.

- A mine flies in an arc, sticks to the ground or floats on water, and is armed after a moment. With L1 held it is
  thrown harder.
- An armed mine follows an enemy that comes near, and explodes.
- Mines that lie within 12 units and see each other are linked by a beam. An enemy that crosses the beam wakes the nearer
  mine.
- The row: damage 8, price 1000, 50 ammo, 50 bolts for one ammo. There is no better kind in the table, but the code
  already has other colours and a larger explosion for one.

![Two mines are thrown and a beam links them](../assets/cut-content/mine-thrower.gif)

![The two linked mines](../assets/cut-content/mine-thrower.webp)

### The Fireboots (item 35)

The name is the community's. `fireboot_weapon_update` (class 2080, one on each foot) leaves a trail of fire behind the hero
while the button is held. A piece burns for 8 seconds. When the trail closes a loop, the loop goes out and there is an
explosion in its middle, with radius 3 and damage 8. The price is 1000.

In the finished game there is no fire: `hero_update_items` clears the update of everything the hero wears on his feet.
With the update written back, the fire, the loop and the explosion all work (played).

![The hero runs a loop of fire and it explodes](../assets/cut-content/fireboots.gif)

![The loop of fire before it closes](../assets/cut-content/fireboots.webp)

### The older Spiderbot

`UpdateSteeredMoby` (class 1951) is a machine that the player steers with the stick and blows up with Circle. It takes its
speed from the row of the Spiderbot Glove, but nothing makes one. The real Spiderbot has other code.

### The orb of the Bomb Glove

`glowing_orb_update` (class 2143) lives only while the hero holds the Bomb Glove. It is thrown, slows down, hovers with
rings and sparks, and bursts. It is in all 27 levels and nothing makes one.

## Cutscenes

A level has a table of its cutscenes on the disc. Each level can only start those that have a number of their own
(`g_cutscene_gap_sizes` says where the numbers of a level begin). The numbers below are places in the table, from 0.

**No number, so the game cannot start them.** They are the scenes that the movies were recorded from (assumed). One was
seen for sure: Smolg 6 is a part of movie 17.

| Level | Scenes | Seen (played) |
|---|---|---|
| Maktar | 6, a copy of 4 | |
| Endako | 6, 7, 8 | 6 is a longer first meeting with the Thug leader, see [below](#music-and-speech) |
| Notak | 6 | the masked thief talks in a lab, 43 s. The thief's half of movie 6 |
| Dobbo | 9 | a shorter copy of 8, by its voice |
| Hrugis | 3 | Ratchet and Clank in the ship, 13 s |
| Joba | 7 to 10 | 8 and 9 stay black |
| Todano | 5 | another copy of the scene with Qwark, by its voice |
| Boldan | 3, and 4, a copy of 2 | in 3, Slim Cognito talks (heard) |
| Gorn | 3 | Angela and the Thug leader under a cloudy sky, 40 s. The scene behind movie 15, which has another background |
| Smolg | 6 | the monsters attack in the street, 8 s |
| Grelbin | 5 | says the same as 3 (heard) |
| Yeedil | 7 | |

**A number, but nothing was found that starts them:**

| Level | Scenes | Seen (played) |
|---|---|---|
| Aranos | 3 (18 s), 4 (3 s) | Ratchet flies his ship over the mountains and looks at its screen. 4 comes back from the screen |
| Maktar | 5 (9 s) | Ratchet in front of a large screen |
| Maktar | 4 | its actors are not in the level |
| Endako | 4 | a copy of Boldan 2 |
| Tabora | 9 | a copy of Boldan 2 |
| Tabora | 10 (6 s) | Ratchet and Clank in the ship |
| Dobbo | 6 (4 s) | Giant Clank and the giant robot fly, and Ratchet waves |
| Snivelak | 3 (5 s), 4 (6 s) | Ratchet and Clank in the ship. 3 goes to its screen |
| Damosel | 4, 5 | their actors are not in the level |
| Yeedil | 0, 1 | the start and the end of a [cut space mission](#the-space-mission-of-yeedil), with the pictures of 2 and 3 |

The scenes in the ship come in pairs: the first goes to the black screen, and the second starts from it. A trigger
of Feltzin has such a pair in its list, scenes 3 and 4, with movie 24 between them. So movies were to play on the screen
of the ship (assumed).

| Aranos 3 | Gorn 3 |
|---|---|
| ![Ratchet in his ship](../assets/cut-content/cutscene-aranos-3.gif) | ![Angela and the Thug leader](../assets/cut-content/cutscene-gorn-3.gif) |

| Notak 6 | Dobbo 6 |
|---|---|
| ![The thief talks](../assets/cut-content/cutscene-notak-6.gif) | ![Giant Clank and the giant robot](../assets/cut-content/cutscene-dobbo-6.gif) |

The [other releases](#the-other-releases) leave many of these scenes out.

### The space mission of Yeedil

A flight before the landing on [Yeedil](levels/yeedil.md) was cut. What is left on the USA discs:

- **The mission.** "Fly through Megacorp's Space Defenses" is still in the list, but it is never shown and never done.
  Its text tells of a hyperspace tunnel with sentries before the headquarters (0x11E2, 0x11E3) (data).
- **Two scenes with voices (data, code).** Nothing starts Yeedil 0 and 1. Europe, Japan and Korea leave them out.

| Scene | Voice | What is said |
|---|---|---|
| 0, the start | 6.8 s | "Whoa! It looks like we've been picked up by Megacorp's deep space defenses. We've got to take them out before we can land." |
| 1, the end | 3.2 s | "Okay, let's get to Megacorp." |

Both still play when they are started by hand (seen in PCSX2, USA v1.01). They have no pictures of their own: they
show the actors of scenes 2 and 3, in front of the wrong sky.

![Yeedil 0, started by hand in PCSX2](../assets/cut-content/yeedil-scene-0.webp)

- **No flight to play.** The disc has no level for it, and Yeedil has no ships or space scenery (data). A prototype was
  not looked at.

### Paths that nothing uses

A level has a list of paths, for enemies, ships and cameras. These belong to no placed object, and no code asks for them
by a fixed number (data, code). What they were for is a guess (assumed).

| Level | Paths | What they look like |
|---|---|---|
| Notak | 113 to 125, 127, 130, 131, 133 to 135 | small loops high in the air and deep below, up to 200 above the ground. Maybe flying traffic |
| Notak | 162 to 169, 171 to 173 | long walks through the streets, up to 970 long |
| Smolg | 50, 51, 52 | three big loops of 1200 to 1600 in the sky. The same kind as 46 to 49, which flying hazards use |
| Snivelak | 84, 85, 87 | three routes around the arena, up to 500 long |
| Grelbin | 138, 139 and six more | routes over the ice. Others say that a cut boss, the "Attack Ship", had paths here |
| Dobbo | 92, 112 | two equal rings, 328 long, on both sides of the same area |

- **Trigger boxes and scenery.** No box and no group of models far from the play area looks like a cut place. The far
  ones look like background.

## Music and speech

A sound file has its first name in it, such as `L3_2_for1`. A program turned the voices into text, so a word can be
wrong. Seen in USA v1.01.

**Music (code).** One song never plays: `rc2_l12_interior` of Todano, 118 seconds. Both teleporters there ask for the
music of the outside. All other songs of the levels are asked for.

**A vendor that talks (data, code).** The disc has 45 English lines, most of them also in four other languages. No code
asks for them. `update_streamed_moby_animation`, which would move the mouth of a talking character, is never called.

| Who | Lines | Some of them |
|---|---|---|
| Megacorp vendor | 33 | "Welcome to the Megacorp weapons emporium", "Now offering Electrosteel armor", "If we don't sell it, you don't need it", "Having trouble getting your point across? Let Megacorp weaponry do the talking for you" |
| Slim Cognito | 12 | "Speed it up, pal. Chop chop", "Hurry up, buddy, I'm double parked", "Ah, you again. You know the drill", "I could get in a little trouble for this" |

**Lines of the levels that no code picks (data, code):**

| Level | Who | Lines |
|---|---|---|
| Endako | the Thug leader, boss | "Now for the two for one special", "Come out and die like a man", "Come out and fight like a man" |
| Joba | the announcer | "The tag team wins the battle", "Enter the Arachnoid", "Enter the Megapede", "That's a long way down", and the prizes "Gravity Boots" and "Infiltrator" |
| Snivelak | the boss | "Another item for my resume", "You destroyed my mech! I spent two million bolts on this thing!", "Eject! Eject! Where's the eject button?" |
| Dobbo orbit | the Thug leader | "Why don't you ditch your furry sidekick and come work for us?", "Not bad for scrap metal", "I knew I should have bought the bigger mech", and four more |
| Maktar, Todano | the clearance pads | "Doors will now open" |
| Todano | the tour guide | "Come along", "Follow me", "Please do not stray from the group", "Aww, aren't those squirrels cute" |

- **Boldan** has the tour guide of Todano too (class 4076), with all the lines but no path to walk.
- **Joba, a bug of USA v1.01.** Two lines of the announcer, "Megapede wins the battle" and "Another gladiator falls to
  pieces", are AIFF files and not in the format of the game. So they do not play right (assumed). v2.00 has them right.
- **Aranos, the prison.** Scene 7 is a voice with no picture: "Hey, check this out. Another wrench. But what if it is
  worse than the old one? I don't think it works that way."
- **Endako 6.** Clank talks back to the Thug leader: "wrong side of my tracks", "Your tracks?", "Never mind".

**Help Desk lines with a voice that nothing asks for (code, data).** There are about 30. The best ones:

| Text | What it says |
|---|---|
| 0x9E8 to 0x9EB, 0x9F0 | from the E3 demo: "Destroy all six transponder towers!", "You've won the race!" |
| 0x9F4 to 0x9F6 | the Swingshot at the apartment, and the Insta-Photo |
| 0xA0E | "Destroy the enemy mothership" (Damosel) |
| 0xA1B to 0xA1D | crates in space for ammo, shield and invincibility |
| 0xA1E | what a mod shop is: "illegal vendors" |
| 0xA37 to 0xA39 | platinum upgrades, and ore for upgrades of the ship |
| 0xA3E, 0xA3F | the text says "this helpdesk message should have been removed". The voice still explains an older Infiltrator puzzle |

Text 0xA20 is used. It says "Mega weapon upgrades", but its voice still says "platinum weapon upgrades for Platinum
Bolts".

## Missions and places

Texts of the missions of the three space levels, that no mission uses:

| Mission | What the text says | Number |
|---|---|---|
| Destroy the Space Wasp Hives | destroy all hives in the asteroids and the space station | 0x2FD9, 0x2FDE |
| Shut Down Disposal Core for Repair | shoot the glowing targets on the power generators | 0x2FE4, 0x2FEA (assumed) |
| Escort the Merchant Ship | protect a merchant ship from bandits in the docking bays | 0x2FF8, 0x2FF3 (assumed) |

The counters `Hives` (0x31D5) and `Ace Ships` (0x31D3) are not used either.

- **Space above Yeedil.** See [below](#the-space-mission-of-yeedil).
- **Cerebella.** The list of planet names has this one (0xB5E), but no level has it.
- **The arena.** A fight against two bosses at once, "Tag Team Battle Arachnoid and Megapede" (0x2F6F).
- **Warps.** "Warp to Thugs 4 Less Battle Sphere" (0x3002) and "Warp to Giant Clank battle on Damosel Moon" (0x3004):
  a way to go straight to a boss or a race, for the developers (assumed).

## Things to buy and do

| Text | Number |
|---|---|
| Ride the Speed Boat | 0x279B |
| Ride the Taxi | 0x27B2 |
| Purchase Souvenir Image: your head on a Gladiator's body | 0x1166, 0x1167 |
| Buy Insta-Photo for %d bolts | 0x27BF |
| Buy photos for Clank | 0xB14 |
| Buy infobot for %d bolts | 0x27B5, 0x27C1, 0x27C5 |
| Upgrade to TetraFiber Armor for %d bolts | 0x27C7, 0x27C9 |
| Help Clank Escape | 0x27B8 |
| Enter Refinery | 0x27FB |
| Go to Launch Site | 0x27EC |

The ship lost a `Torpedo Launcher` (0x30DF) and a `Warp Streak` (0x30C9) (assumed: parts to buy). Two texts call the
raritanium `Ore` (0x3189, 0x318B).

## Menus and tools of the developers

- **The level select** (`g_page_level_select`) is a page that flies to a planet at once. Nothing opens it. See
  [ui.md](ui.md#the-pages).
- **RAC1's menus.** The title menu and the goodies of the first game are still there. See
  [ui.md](ui.md#left-over-from-rac1).
- **The position on the screen.** `RenderFrame` can print where the hero and the camera are, while two buttons are held.
  It needs `g_debug_position_overlay_enabled`, and no C code sets it. With it set, holding L1 and L2 shows it (played).

  ![Two lines with the place of the hero and of the camera](../assets/cut-content/position-overlay.webp)

- **RAC1's pages on the screen.** Its goodies, skill points, epilogue, sketchbook, commercials, movies and title open
  when they are put into the menu by hand, but they look broken (played).

  ![RAC1's skill points over the paused game, in PCSX2](../assets/cut-content/rac1-skill-points-pcsx2.webp)

- **RAC1's pictures.** The disc still has 158 pictures of RAC1's menus: goodies, characters, levels, magazine covers and
  newspapers, drawings and commercials. They are `bonus_files` of the [disc table](../../include/structs/disc_table.h).
- **Stand-in pictures.** "If only we had all the art we need...", "TeAMWORK..." and "...this is a place holder! ???" are
  drawn into pictures of the menus. No page was seen that shows them.
- **Code that nothing calls.** `follower_update`, `UpdateTimedTextPages`, `update_streamed_moby_animation`,
  `part_update_effect_slots` and `part_process_batch`. Some levels also have the code of enemies of another level, such as
  those of Damosel in Grelbin and Yeedil.
- **Three cheats** are never shown, and two of them still work. See [cheats.md](cheats.md).

### Is there a debug menu?

RAC1 has the "I-5" debug menu on its discs, and it opens when the game mode is set to -1. **RAC2 has only scraps of
it, in all five releases, so it cannot be opened (code, data).**

- **The words of its values are left:** off/on; normal/camera/cam+chr/volume;
  bars/render/mobys/ties/shrubs/cpu/gpu/occl; sphere; normal/near; hotspt/camera/sound; ntsc/prog/pal; normal/small;
  freeze/active; and blue/black/grey/white. The names of its rows are gone, and nothing points to these words.
- **The names of the bars that show the time of each step are left,** such as "moby update" and "debug text". Nothing
  uses them.
- **Game mode -1 still has its place** in `run_level_loop`, but it runs the normal game. Set by hand in PCSX2, the
  game goes on, and Start no longer opens the menu (played).

What does work, or nearly:

- **Secret button codes.** Hold L1 and R2 in the menu and press 20 buttons to get any item, level or skill point. They
  work on an untouched disc (played). All of them are in [cheats.md](cheats.md#the-button-codes).
- **"DEBUG: Play as Clank".** In the [Aranos prison](levels/aranos_prison.md), a help text with this name lets the
  player start Clank's part with Triangle. It needs `g_lift_scene_flag_l14`, and nothing was found that sets it. With
  the state set by hand it shows and works (played).

  ![The debug text in the prison](../assets/cut-content/debug-play-as-clank.webp)

- **The menu of the Infiltrator lock.** In the museum, L2 and R2 open a menu to build a puzzle (code). It is a part of
  the game.
- **Two lists of buttons** lie next to each other and nothing uses them: up, down, up, down, left, right, left, right,
  Square; and R1, R2, L1, L2. RAC3 opens a hidden level select with such a list. No such code was found here.

## Objects that are never placed

159 classes have code or a model in a level, but the level has none and no code was found that makes one. Each was drawn
and looked at. Most are actors and things of the cutscenes, or pieces of something that breaks. These are left:

| Class | Where | What |
|---|---|---|
| 934 | Dobbo orbit, Damosel orbit | a red and blue rocket |
| 1289 | Dobbo | a pilot's helmet, red and orange. Its update is empty |
| 2088 | all levels | a flying shot that bursts (`shard_projectile_update`) |
| 2380 | Endako | an explosive crate (`explosive_crate_update`). Its two other classes are used |
| 2401 | Endako, Aranos prison | a platform with arrows that rises (`rising_moby_update`) |
| 3345, 3487 | Tabora | a blue screen, and a lantern |
| 3427 | Siberius | a sign without a texture |
| 3492 | Tabora | a small ship without a texture |
| 3622 | Todano | a mallet without a texture |
| 3644 | Dobbo orbit | a turret with an orange and black barrel (`spinning_path_update`) |
| 3664 | Dobbo | a trooper without a texture |
| 4379 | Snivelak | a red and white ball (`snivelak_curved_projectile_update`) |
| 4409 | Maktar | a dish (`debris_burst_update`) |
| 5008 | Maktar | a ship |

Some crates are placed where nobody can go: two on Aranos (level 0), far under the ground at 179, 241, -271. On Oozla three
crates at 362, 607, 111 are out of reach (others); the data has them there.

## Left over from the first game

- The Hologuise and the hoverboard: states of the hero ([hero.md](hero.md)) and the texts of the hoverboard race
  (from 0x2EE1).
- The descriptions of the Gold Bomb Glove and the Gold Decoy Glove (0x2DDA, 0x2DDB), and the Gold Bolts (0x2DBA).
- Help about Bolt-Cranks and Frequency-Jammers (0x2D71).

## What the museum says

The [museum](levels/insomniac_museum.md) shows cut things on purpose. Its texts (0x1BAD to 0x1BC7) say this about RAC2:

- The Gravity Spheres were made for Silver City. They were too difficult, and made people sick.
- A car was to be in the fight with the giant robot on Snivelak. A giant bug-ship was to fly around there as scenery.
- A robotic squid is from a prototype level that did not get into the game.
- Teleporters were made for several levels. There was no time for them.

It also tells of RAC1: the first vendor, a "Water World" level, the three-headed Hydra of Pokitaru, the Revolverator, and
a helmet that was the first Hologuise.

## What others found

**Checked on the disc, and right:**

| What others say | What the disc has |
|---|---|
| The inside music of Todano never plays (TCRF, TV Tropes) | [yes](#music-and-speech) (code) |
| Unused lines of the vendor, Slim Cognito, the bosses, the announcer and the tour guide (fandom) | [yes](#music-and-speech) (data) |
| Clank argued with the Thug leader on Endako (TV Tropes) | yes, scene 6 (data) |
| A boss on Grelbin was cut, with its Monsterpedia page (TCRF, TV Tropes) | the page "Attack Ship" (0x3041) is there, for class 3001: "patrols the arctic wastes and guards the complex". No level has that class, so the page never opens (data). Its picture was not looked for |
| The ship could get other weapons (TV Tropes) | see [Things to buy and do](#things-to-buy-and-do) |

Four more pages of the Monsterpedia have no class, so nothing opens them (code, data): "MSR I - Version 2.0", "Megacorp
Trooper v2.0", "Extermibot (Gas Grenade)" and "Receiver Bot v2.0".

**Half right:** a small part of the Yeedil space mission is said to be playable. Its two scenes can be started, but there
is no flight. The fandom wiki also says that only the texts and two voice lines are left. See
[above](#the-space-mission-of-yeedil).

**Not right for this disc:** Oozla has no unused song (TV Tropes). Its shop music plays through the teleporter.

**Not found, or not checked here (others):**

- The paths of the "Attack Ship" are still in Grelbin. Some [paths there](#paths-that-nothing-uses) are not used, but
  nothing names the ship. A prototype of 4 September 2003 already lacks the boss.
- The Swarm Gun (class 0x5CD, which is 1485) is in a prototype of 15 August 2003.
- Notak has paths for people who go through the energy doors. [Many paths](#paths-that-nothing-uses) are not used there.
- The hero has animations for a power slam and the hoverboard that are not used.
- The Gunsled, an upgrade of the Hydro-Pack with torpedoes, was to be found on Notak. No text names it.
- Maktar Resort was first called "Space Vegas". No text has that name.
- Endako was to have a puzzle with a crane. The text "CRANE CAM:" (0x2F54) is left, and nothing asks for it (data).
- Early videos show a sniper rifle, pink gladiators, Gadgetron crates and a level at night.

Sources: TCRF ([the game's page](https://tcrf.net/Ratchet_%26_Clank:_Going_Commando),
[unused animations](https://tcrf.net/Ratchet_%26_Clank:_Going_Commando/Unused_Animations),
[notes on the prototypes](https://new.tcrf.net/User:ParadoxEpoch/Research_Notes/Ratchet_%26_Clank:_Going_Commando_(2003))),
[TV Tropes](https://tvtropes.org/pmwiki/pmwiki.php/Trivia/RatchetAndClankGoingCommando), the fandom wiki
([unused lines](https://ratchetandclank.fandom.com/wiki/Ratchet_%26_Clank_Wiki:Bulletin_board/Going_Commando_unused_dialogue),
[museum](https://ratchetandclank.fandom.com/wiki/Insomniac_Museum_(Going_Commando)),
[Yeedil](https://ratchetandclank.fandom.com/wiki/Yeedil)) and
[Unseen64](https://www.unseen64.net/2009/11/13/ratchet-clank-going-commando-ps2-beta/).

## The other releases

All of them still have every cut weapon and class of the tables above.

| Release | What is different |
|---|---|
| USA v1.01 | the texts still call the game "Ratchet and Clank: Locked and Loaded" in the messages of the memory card |
| USA v2.00 | that name is gone. The [museum](levels/insomniac_museum.md) lost its second vehicle (class 2131). The planet name "Dantopia" (0xB5A) is now "Burbank" |
| Europe, Australia | the vehicle and "Dantopia" are still there. The trailer among the movies is gone |
| Japan and Asia, Korea | the vehicle and the trailer are gone |

- **Cutscenes.** Europe, Japan and Korea leave out these scenes of the USA discs: Aranos 3 and 4, Maktar 5 and 6, Feltzin
  3 and 4, Tabora 10, Hrugis 3, Boldan 4, Yeedil 0 and 1. Japan and Korea also leave out Dobbo 6, and Snivelak 3 and 4.
- **Grelbin.** All but USA v1.01 have the models of two actors of scene 5 there (classes 4394 and 4734).
- **Texts.** USA v2.00 and Europe have names for shots of the ship that v1.01 has not: "Mines", "Missiles", "Nuke" and
  "Torpedoes". They also have "No Map Available" and "Cancelled US Commercials".

- **Speech.** The lines of the vendor are on every disc, but never in Japanese or Korean. Japan leaves out two of the
  unused lines of the Thug leader on Endako, and the two old Infiltrator lines of the Help Desk.

Not looked at: the USA demo disc, and the Japanese "PlayStation 2 the Best" disc (SCPS-19302).

## How it was looked up

- **Texts:** the English texts of all 27 levels. A text counts as not used when its number was not found in the
  executable, in a level program or in the data of the placed objects. Code can also work out a number from another one,
  so a few can still be in use. Texts marked (assumed) had a few hits that look like other numbers.
- **Objects:** the classes with code or a model in each level, less those that are placed, and those whose number is in
  the code or data of that level or in a cutscene. The models were drawn with a small tool.
- **Cutscenes:** the tables of all levels, compared with the numbers that the code and the lists of the triggers ask for.
  A number that the code works out can be missed.
- **Played:** USA v1.01 in PCSX2 and in the OpenRAC port, with the memory changed while the game ran.
- **Music and speech:** the sound tables of the disc and of each level, compared with the numbers that the code and the
  placed objects ask for. The English lines were turned into text by a speech program, not by ear.
- **The debug menu:** the texts, pointers and button checks of all programs of the five releases, compared with RAC1.
- **Paths, boxes and scenery:** the lists of all 27 levels of USA v1.01. A path counts as not used when no field of a
  placed object holds its number. The fixed numbers in the code were checked in 16 levels, all of the table above too.
- **Weapons:** the rows of `g_weapon_table`, compared with `held_items` and with the classes that have code.
