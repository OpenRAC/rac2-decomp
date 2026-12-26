# Movies and cutscenes

There are two kinds: films from the disc, and scenes that the game draws itself.

## Films

The game mode `GAME_MODE_MOVIE` runs [`mpeg_play_movie`](../../src/game/gameplay/game_reset_frame_counters.c). It waits for the
memory card and the sound, plays the film of `g_movie_play_sector`, then the next one of the queue
(`g_movie_request_queue`), and at the end goes back to the old mode or on to a cutscene. While a film runs, nothing else
does.

One film, as in RAC1:

1. `mpeg_start_player` shares out the memory and starts a thread that unpacks pictures.
2. [`read_mpeg`](../../src/game/movie/read_mpeg.c) goes round: buttons, disc, sound, let the thread work.
3. The file is split into picture and sound. The picture waits in a ring of 2,048-byte parts (`mpeg_vibuf_*`) for the IPU,
   the chip that unpacks it.
4. The unpacked pictures wait in a ring of their own until they are shown (`mpeg_vobuf_*`).

**Skipping.** All buttons must be up once first. `g_loader_state_word` says how: 3 never, 2 any button. Otherwise Start
skips it in challenge mode, in level 0, and when the word is not 0, and L1, L2, R1 and R2 held together always do.

The list of films in the extras menu is `movie_list_draw` and `movie_list_handle_input`. It has 33.

The code that unpacks the pictures is Sony's library in `src/core/mpeg/`.

## Cutscenes

The game mode `GAME_MODE_CUTSCENE` plays a scene with the models of the game. It comes from the disc as a stream while it
plays.

- [`cutscene_start_scripted`](../../src/game/movie/cutscene_start_scripted.c) marks the scene as seen
  (`g_scene_played_bits`), loads the first part and waits until the stream is ready.
- [`cutscene_update_scripted_actors`](../../src/game/movie/cutscene_update_scripted_actors.c) does a frame. After the
  fade in the player can skip it.
- [`cutscene_end_scripted`](../../src/game/movie/cutscene_end_scripted.c) waits for the disc and frees the objects.

The flight between planets is a third thing: `UpdatePlaybackScene` and `transition_update_scene` move the ship and the
camera while the level loads, see [system.md](system.md#from-level-to-level).
