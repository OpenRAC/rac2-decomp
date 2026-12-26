# Private data of mobys (pvars)

Each kind of moby keeps data of its own: a timer, a path, the moby it hunts. `Moby.pvars` points to it, and the update
function of the class gives the pointer the struct of that class. This page says where those structs are and how far they
can be trusted. What a moby is: [mobys.md](mobys.md).

## Where the structs are

- [`include/pvars/`](../../include/pvars) has one header for each kind of object. The top of the header says which class it
  is and which function updates it.
- [moby-classes.md](moby-classes.md) lists the classes with their name, levels, size and header.
- The blocks that many classes share (health, hits, movement) are in
  [moby_blocks.h](../../include/structs/moby_blocks.h). See [Blocks in pvars](mobys.md#blocks-in-pvars).
- A few files still have a small struct of their own, above the functions.

The update function of a class takes its pvars in the first lines:

```c
void lava_l00_gun_update(Moby *moby) {
    LavaGunVars *vars = moby->pvars;
```

## What a field name means

- A field with a name has it from the code that uses it, such as `timer`, `health` or `target`. A number at the end
  (`timer_14`) is its offset, when two fields would have the same name.
- `unk_34` is a field that the code reads or writes at 0x34. Its type is proved by the code, its meaning is not known.
- `pad_24` is room that the code in this repository does not touch through this struct.
- Where the header ends with a size check, the size and the places of the shared blocks (`info`, `reaction`, `move`, `aim`,
  `parts`) are those of the level files, so they are certain. Without one, no level places the object and the struct ends
  with the last field that the code uses.

When you find out what an `unk_` field is, rename it in the header or in the file, in all three versions
(`src/levels`, `src/pal`, `src/us2`). The objects must stay the same.

## Written by hand

These have comments on their fields: [bot.h](../../include/pvars/bot.h), [guard.h](../../include/pvars/guard.h),
[hopping_enemy.h](../../include/pvars/hopping_enemy.h), [hover_enemy.h](../../include/pvars/hover_enemy.h),
[receiver_bot.h](../../include/pvars/receiver_bot.h), [robot.h](../../include/pvars/robot.h),
[robot_guard.h](../../include/pvars/robot_guard.h) and [trooper.h](../../include/pvars/trooper.h). See
[mobys.md](mobys.md#pvars) and [shared-enemies.md](shared-enemies.md).

## Made from the code and the level files

All the others. Which function belongs to which class comes from the table of update functions in each level. From there it
was followed through the calls: a function that gets the moby of one class only works on the data of that class. The types
come from the reads and writes in all three versions, the size and the blocks from the level files on the disc.
