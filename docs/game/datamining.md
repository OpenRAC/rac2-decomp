# Left in the game

Things on the USA disc (v1.01) that the player never sees: messages of the developers, texts that nothing asks for, and
numbers with nothing behind them. The cut weapons, missions and objects are in [cut_content.md](cut_content.md).

How it was looked up: the strings come from the executable and from the data of each level program. The texts come from
the English text file of the disc. A text counts as **not used** here when its number is not in the executable and not in
a level program, as a value or in an instruction. The level files, which hold the settings of the objects, were not
searched, so a few of these texts can still be in use there.

## The debug messages

The programs still have hundreds of messages for the developers. All of them go to `STUB_printf`, which does nothing
in the release. About 450 calls are left in the USA files, and they often tell what a function is for.

Some that say something about how the game was made:

| Where | Message | What it tells |
|---|---|---|
| executable | `host0:r:/rc2/shock/wavetable.bin` | the network drive of the game, `rc2` |
| executable | `host0:z:/i5/shock/wavetable1.bin` | the same file of the first game. `i5` was its name inside the studio (Insomniac's fifth game) (assumed) |
| executable | `host0:built/scenes/level%d/scene%d/scene.dat` | the cutscenes were first read from a PC |
| executable | `Movie: Movie or Cutscene sequence goes here` | a stand-in for a movie that was not done yet |
| executable | `moby %d is in an old format` | the models were converted by a tool that changed over time |
| executable | `more than %d doors in level %d` | a table with a fixed size |
| executable | `... too many directional lights ... Lighting will look bogus as a penalty` | a limit for the artists |
| executable | `Unable to find sheep to delete! (moby3709)` with the name of a programmer | the Sheepinator |
| Oozla | `Moby %d (UID:%d) is in the art file! Put it in the gameplay file!` | each level had two files, one of the artists and one of the designers |
| Notak | `I will now do horrible things to the game ...` | a joke about working until 4 in the morning |
| Barlow | `GLOBAL_RC2FLAG_L4_...  --  FLAG SET` | the real names of two progress flags |
| Yeedil | `cutscene moby class %d maya instance %d` | the cutscenes were made in Maya |

`tfrag`, `shrub`, `moby`, `part` and `hero` are the studio's own words for the ground, the plants, the objects, the
particles and the player. They are in the names of the timers for each part of a frame (`tfrag draw`, `moby update`,
`part update`). `oClass`, `UID` and `pVars` are in the messages too: rac2-decomp uses these words for the same things.

The file names `map.cpp`, `hud.cpp`, `loaders.cpp`, `gui/memoryManagement.cpp`, `gui/mathUtil.cpp` and
`gui/behaviors.cpp` are there as well, so at least these parts were C++ files.

## Texts that nothing asks for

**Demos.** `Demo Objectives:` (0x112A) and eleven texts that only say `E3 Only` (0x312D to 0x313D). They kept their
place when the demo for the E3 show was taken out.

**Marks for the programmers.** Six texts say that the message no longer exists and that its tag must go out of the code
(0x27A2, 0x27A3, 0x27A5, 0x27A6, 0x27AB, 0x27AD). Two help messages say that they should have been removed (0xA3E, 0xA3F).

**Things to do that are not in the game**, or have another text now:

| Text | Number |
|---|---|
| Ride Giant Clank to Moon | 0xB26 |
| Trade 9 Moonstones for Rock Removal | 0xB27 |
| Buy photos for Clank | 0xB14 |
| Ride the Taxi | 0x27B2 |
| Send Clank into air duct | 0x27EE |
| Return to the suburbs | 0x27E8 |
| Enter Refinery | 0x27FB |
| Buy infobot for %d bolts | 0x27B5 |

**Places.** A list of the arenas and races is not used (0x3204 to 0x320B). It calls the race on Barlow
`Vukovar Hoverbike Race`, after Vukovar Canyon.

**A game for two players.** `Player 1`, `Player 2`, `Score`, `Balls Remaining` and `Game Over` (0x3270 to 0x3278).

**The museum.** `Fake Commercials`, `Rejected Commercials`, `Cancelled Commercials` and `Comics` (0x326D, 0x326E, 0x3281,
0x3280), and texts about drawings such as `The Exterminator`.

**Platinum weapons.** The weapons with a platinum bolt upgrade have names of their own, such as `Platinum Lancer`
(0xAB3 to 0xACE). Seven of these names are not used.

**The enemy book.** `Nidbot` and `Elite Megacorp Gladiators` (0x3279, 0x327A), with their descriptions.

## Numbers with nothing behind them

- **Items.** The items 11, 15, 33, 34 and 35 have a row in the weapon table but no name, and item 40 is a second
  Sheepinator. What is left of each is in [cut_content.md](cut_content.md#weapons). Item 52 has the name of the Grindboots,
  but it is used: it is what the hero wears on the feet when nothing else is chosen (`ApplyHeroEquipmentRequest`).
- **Level 21.** The disc has no level with this number. The file `G/LEVEL21.WAD` holds the museum, and its own number is
  30. The warp ring and the menu still ask for 21, and the museum's code tests for both numbers.
- **Level 51.** v2.00 has a new test for a level 51 at the TV screens (class 0xFA0) in most levels. No level of the disc
  has this number.
- **The train of the first game.** When a shot hits something, every level still asks if it is class 0x336. In RAC1 that
  is the train of Metropolis. RAC2 has no such object.

## Libraries

The numbers are the ones that Sony put into its libraries, as text in the executable:

| Library | Version |
|---|---|
| libkernl, libcdvd, libmc | 2.5.5.0, 2.5.3.0, 2.5.4.0 |
| libgraph, libdma, libipu, libpad2, libscf | 2.5.0.0 |

The sound driver is 989snd from Sony's studio 989. Its messages name the file `989snd.c`.
