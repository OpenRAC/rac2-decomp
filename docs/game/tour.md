# A tour: from a button to the picture

You press Cross, and Ratchet jumps. This page follows that press through the real code, one stop at a time. It is the
best first page for somebody who wants to read the code: after it you know how a frame works, and which file to open.

Keep the files open next to it. Every function can be found with `git grep -n NAME -- src include`. The numbers are for
60 pictures a second. rac1-decomp has the same page for the first game; the way is nearly the same, so read both to see
what changed.

## Before we start: three words

- **Moby:** any object of the game. Ratchet is one, and so are a crate, an enemy and a bolt.
- **`g_hero`:** the one big record of the hero ([`structs/hero.h`](../../include/structs/hero.h)): place, speed, state,
  items.
- **State:** what the hero does now, `g_hero.state.current`: standing, running, jumping
  ([`enums/hero_state.h`](../../include/enums/hero_state.h)).

A name with `l00` in it is the copy of a function in the first level. Other levels have their own copy, because the hero
can do other things there. Read the `l00` one first.

## Stop 1: the loop

**Open** [`run_level_loop.c`](../../src/levels/shared/gameplay/level/run_level_loop.c), `RunLevelLoop`.

Every level runs in the `while` near its end. One round is one frame. In normal play three calls do the work:

```c
case GAME_MODE_DEBUG_MENU: case GAME_MODE_PLAY:
    pad_poll_ports();      /* stop 2: read the controller */
    update_play_frame();   /* stops 3 to 7: move everything */
    ...
    draw_play_frame();     /* stop 8: write the list of what to draw */
```

The other `case` lines are the menu, the cutscenes, the vendor and so on
([all modes](gameplay.md#game-modes)). Each has its own update and its own drawing, in the same shape.

## Stop 2: the controller

`pad_poll_ports` fills [`g_pad_state`](../../include/structs/pad.h). The part we need is `pressed`: the buttons that went
down in this frame. It is also written to a small history of the last 30 frames (`hist_btn`). That history is why the
game feels kind: the code can ask "was Cross pressed a moment ago?" and not only "is it pressed now?". The question is
[`PadPressedWithin`](../../src/levels/shared/system/pad_pressed_within.c), a good first function to read.

The controller changes nothing in the game by itself. It only writes down what the player did.

## Stop 3: who goes first

**Open** [`update_play_frame.c`](../../src/levels/shared/gameplay/level/update_play_frame.c).

Its first half looks for things that stop the game: the quick select, the menu, the map. If there are none, it runs all
parts of the game, always in this order:

1. all mobys: [`moby_update_visible_objects`](../../src/game/system/thread_accumulate_timer_ticks.c). Each class of object
   has its own update function, and it is called here, once for each object;
2. the hero: `hero_l00_update_frame_2`;
3. the particles, the camera, the sound, the light, the HUD and the subtitles.

The order matters. An enemy sees Ratchet as of the last frame, and the camera sees both where they are now.

## Stop 4: the hero's frame

**Open** [`hero_update_frame_2.c`](../../src/levels/shared/hero/hero_update_frame_2.c).

Two of its many calls matter for us, and they come in this order:

- [`UpdateHeroInputAndHistory`](../../src/levels/shared/hero/update_hero_input_and_history.c) reads the stick and calls
  `hero_l00_update_state_machine`, which **moves** the hero by the state they are in;
- `hero_l00_decide_state` **chooses** the next state.

So a new state first moves the hero in the next frame. When the hero is Giant Clank, in a ship or on a bike
(`vehicle_mode`), another function runs instead of all this.

## Stop 5: Cross becomes a jump

**Open** [`hero_decide_state.c`](../../src/levels/shared/hero/movement/hero_decide_state.c) and look for
`case HERO_STATE_IDLE:`.

Ratchet stands still, so this `case` runs. After the idle animations and the look at the ground it comes to this:

```c
if (hero_try_start_move_from_buffer((g_hero.jump_buffer_lockout != 0) ? 1 : 7, 0) != 0) {
    break;
}
```

`hero_try_start_move_from_buffer` looks in the history of stop 2. It takes a press of the last 7 frames, so one that came
a little too early, for example just before landing, still counts. With R1 held and the stick pushed it starts
`HERO_STATE_HIGH_JUMP`. For us it calls:

```c
hero_l00_set_move_state(HERO_STATE_JUMP, 1);
```

## Stop 6: the jump begins

**Open** [`hero_set_move_state.c`](../../src/levels/shared/hero/movement/hero_set_move_state.c) and look for
`case HERO_STATE_JUMP:`. Every change of state goes through this function.

All kinds of jump start in this one place. First they all get the same numbers, then each kind changes some. For the
plain jump:

| Field | Value | Meaning |
|---|---|---|
| `takeoff_frame` | 5 frames | the hero crouches first, then leaves the ground |
| `jump_height_start` | 1.28 | how high a short tap goes |
| `jump_height_max` | 2.3 | the limit when Cross is held |
| `jump_rise_frames` | 15 frames | how long holding Cross still helps |
| `can_double_jump` | 1 | a second press in the air counts |
| `max_fall_speed` | `PER_SEC(50)` | the fastest fall, 50 units a second |

RAC1's plain jump is higher: 1.47 and 2.62. To know how another jump differs, read the other branches here. That is most
of what there is to know about it.

## Stop 7: up in the air

The next frame. **Open**
[`hero_update_state_machine.c`](../../src/levels/shared/hero/movement/hero_update_state_machine.c) and look for
`case HERO_STATE_JUMP:`. All jumps share this `case`.

It turns and steers by the stick. Near its end it calls
[`ApplyHeroGravityAndJumpMotion`](../../src/levels/shared/hero/movement/apply_hero_gravity_and_jump_motion.c), which does
the up and down. As long as `state_timer` is below `takeoff_frame` the hero stays on the ground. Then they get one push,
just strong enough for `jump_height`: `square_root(jump_height * 2.0f * jump_gravity)`, the formula from school. While
Cross is held in the first frames, `jump_height` grows and the missing speed is added. All the time gravity
(`jump_gravity`) takes a little of the speed away in every frame. When the speed upwards is gone, `past_jump_apex` becomes
1 and `fall_gravity`, which is a little stronger, takes over: the way down is faster than the way up.

Then the rest of the hero's frame looks for walls and ground, the pose of the body follows, and
[`update_hero_moby`](../../src/levels/shared/hero/update_hero_moby.c) copies the place from `g_hero` to the hero's moby.
From here on Ratchet is an object like all others, and the code that draws does not need to know about jumps.

## Stop 8: the drawing list

**Open** [`render_frame.c`](../../src/game/render/render_frame.c), `RenderFrame`.

Nothing is drawn on the screen here. The function writes a long list of orders, [the packet](render.md#the-packet): the
sky, the ground, the mobys (`DrawMobys`), the particles, and last the HUD.

What a model looks like when it is drawn is worked out by the vector units of the PS2, in small programs of their own.
Those are not C ([vu-microprograms.md](vu-microprograms.md)).

## Stop 9: the picture

Back in `RunLevelLoop`, at the top of the next round:

```c
VU1_sendChain();   /* sends the list of the last frame */
VU1_swapChain();   /* and starts a new one */
```

The graphics chip draws the last frame while the CPU already works on the next. That is why the picture is always one
frame late, and why the PS2 can do so much in a frame.

If frames take too long, the loop runs `update_play_frame` a second time without drawing
([more](system.md#when-a-frame-takes-too-long)). The game then keeps its speed and only the picture skips.

## All in one table

| Frame | What happens |
|---|---|
| 0 | Cross goes down; `pressed` has it; the state becomes `HERO_STATE_JUMP` |
| the next 5 or so | the hero crouches; the animation has begun |
| then | the hero leaves the ground |
| every one of them | the picture of it is sent one frame later |

## Where to go now

| You want to know | Go to |
|---|---|
| the other states and moves | [hero.md](hero.md), [hero_motion.md](hero_motion.md) |
| how an enemy works | [mobys.md](mobys.md), then the page of a level, for example [oozla.md](levels/oozla.md) |
| how the camera follows | [camera.md](camera.md) |
| more about the packet | [render.md](render.md) |
| why some code looks strange | [style.md](../contributing/style.md#natural-code) |
| how to change something | [building.md](../build/building.md) and [CONTRIBUTING.md](../../CONTRIBUTING.md) |
