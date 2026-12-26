# Source layout

Each file still builds one object. Use the function or closely related group
that identifies the object for its snake_case filename. Keep release roots
and level ownership. A shared name has no first-level prefix. Retain an
address when a marker or empty file has no reliable name.

* src/core groups boot libraries by libc, kernel, sif, cdvd, gs, mc, pad,
  mpeg, sound, startup and compiler runtime (libgcc).
* src/game and src/levels/shared group code by system. A planet keeps
  its files together in src/levels/NN_planet.
* src/pal, src/us2, src/jp and src/kr use the same rules for their own units.
* src/data holds data declarations. Shared C layouts go in include/structs.
  Private types stay beside the functions that use them.
* include/game has one header for each system with the functions that many
  files call, and include/vector_math.h has the most common helpers. Include
  these instead of a new extern line. A file whose code only matches with
  another prototype keeps its own. A function has one order of its parameters
  everywhere: floats go in registers of their own, so another order can match
  too, but it only confuses the reader.

# Game and level systems

* render draws geometry and builds graphics packets.
* hero controls the player and movement.
* moby manages world objects and their callbacks.
* camera tracks viewpoints and projections.
* audio plays sounds and music.
* movie handles movies and cutscenes.
* ui draws menus, maps and the HUD.
* system starts the game and handles memory, input and IO.
* gameplay handles level rules, triggers and events.
* math provides scalar, vector and matrix operations.
* weapons handles weapons, shots and targeting.
* enemies controls hostile actors and bosses.
* vehicles controls vehicles and racing.
* effects draws transient visual effects.
* particles emits and updates particles.
* collision tests surfaces, bounds and hits.
* save handles persistent state and memory cards.
* text formats and displays strings and fonts.
* animation poses characters and plays animations.
* network handles connections and multiplayer messages.

## Replaying the layout

Run `python3 tools/names.py layout` from a tree containing the tools and
tables, before or after the moves. Use `python3 tools/move_src.py --dry-run`
to preview the paths, `--check` to detect pending moves or stale references
and `--reverse` to undo just the moves. Stage the new paths before running
the repository checks. The mover leaves the index alone.

* config/file_names.tsv maps each original path to its current path. The
  release, address and suffix together identify one object. Keep that key.
  The build sorts by it. Configured flags follow the file, including G8.
* config/unit_aliases.tsv carries the current boot unit and the original
  report unit. Level reports keep their groups.
* config/layout_names.tsv adds a linker symbol, name and evidence to the
  normal names table. Keep address tokens in assembly, markers and SDATA.
* config/type_names.tsv gives the original unit, operation and old and new
  spellings. Use `type` for tags and typedefs and `member` only when the name
  has one meaning throughout the unit. `scalar` removes a generated typedef,
  `alias` uses the replacement in a data file and `share` replaces an exact
  duplicate with a header from include/structs.

Check names with `python3 tools/names.py check`. Verify every changed object
and run strict builds before publishing a layout change.
