# Cameras

Where the camera code is, the state it owns, and what happens in a frame. The layouts are in
[`include/structs/camera.h`](../../include/structs/camera.h). They are RAC1's: the code of this game reads the same
offsets. What differs is in [Compared with RAC1](#compared-with-rac1).

Tags: everything here is what the matched C does, unless it says (assumed). Nothing was watched in the running game.

## How it works

A level has up to 48 cameras (`Camera`, 0xA0 bytes each). Each has an id, a type, a priority and a rule for when it may
take over (`Camera.activation`). `cam_update_active` does this once a frame:

1. It calls the `exit` hook of the current camera.
2. It asks slot after slot (`Camera_ActivationCheckPriority`). One that beats the best so far becomes the best.
3. When the best is a new one, `cam_switch_active` makes it current, at once or with a blend.
4. It calls the `update` hook of the current camera, which moves it, and keeps its place in `prev_pos`.
5. It runs the queue of functions that wait for the camera (`script_run_delayed_call_list`).

The view of the game is in `CameraSystem`: `g_camera` in the executable, `g_camera_l00` in level 00 and one
more in each other level. `CameraSystem.current` is the slot in use, `CameraSystem.follow` is what is tracked of the
hero, and `CameraSystem.blend` is the blend that runs.

### Who may take over

| `activation` | When |
|---|---|
| 0 | when its priority is higher, or the current camera lets go (`transition_state` is not 0) |
| 1, 2 | the same, but only when `handoff_state` is set |
| 4 | the same, and the hero is in the cuboid `CameraInfo.clip_volume` |
| 7 | the hero asks for its id (`Hero.camera_id`). Camera 3 also needs the hero on its rail |

A camera with priority 0 never takes over. The `check` hook of the type is asked first: 1 is yes, -1 is no, anything
else leaves it to the rule.

### Blends

`cam_begin_mode_change` starts a blend and `cam_advance_blend` or `cam_advance_orbit_transition` steps it.
`CamBlend.kind` says which: in a line (`CAM_BLEND_LERP`), around the new camera, or around the hero
(`CAM_BLEND_ORBIT_HERO`). A camera that ends sets `Camera.transition_state`, which says how the next one takes over
(`enum CameraTransition`).

## The camera behind the hero

Id 0 is the camera of nearly all play. It turns around a point above the hero, the orbit's centre, and looks at another
one, the point looked at. The offset goes from the centre to the camera. All of it is in `FollowCameraState`:

| Part | At | What |
|---|---|---|
| `view` | 0x020 | the direction it looks in, with its tilt |
| `target` | 0x060 | the hero's place, eased, and the points made from it |
| `orbit` | 0x160 | the offset, its springs, distance and height |
| `turn` | 0x1C0 | the stick, and what turns the camera while the stick is at rest |
| `collision` | 0x1F0 | how far a wall pulled it in |
| `control` | 0x240 | which volume camera steers it |

`cam_follow_update` asks for what the state of the hero needs. `cam_follow_run_frame` then runs these steps:

| Step | What it does |
|---|---|
| `ship_read_steer_and_throttle` | reads the stick (the name is from its other use) |
| `cam_vehicle_update_turn` | turns by the stick (the name is doubtful: it is used on foot too) |
| `FollowCameraHideObstructions` | keeps out of walls, and hides what is between the camera and the hero |
| `cam_follow_move_eye` | eases the offset and places the camera |
| `follow_camera_build_view` | turns the camera to the point looked at |

**Jumps.** The camera should not go up and down with each jump, so `cam_update_pivot_state` picks a `FollowCameraMode`:
follow the height, hold it, or move evenly to a new one. In a fatal fall (`FOLLOW_CAMERA_FATAL_FALL`) the camera stays
where it is and looks after the hero. With the magnet boots on (`Hero.magnet_mode`) it follows the height at once.

**Requests.** Other code changes the camera with setters. A request counts for one frame; who wants to keep it asks
again in each frame. Without one the camera eases back to its defaults. All do nothing while another camera is current.

| Setter | What |
|---|---|
| `follow_camera_set_distance`, `follow_camera_set_height` | distance from the orbit's centre, and height of that centre |
| `follow_camera_set_look_height` | height of the point looked at |
| `follow_camera_set_view_offset` | a distance and two angles for the view (assumed) |
| `follow_camera_set_auto_pitch` | the angle that it goes to while the stick is at rest |
| `follow_camera_set_lateral_spring`, `follow_camera_set_up_spring` | how fast it goes after the hero; 0 leaves a value as it is |
| `follow_camera_start_slide` | the view lags behind the hero |
| `follow_camera_no_pull_back` | it does not pull back when the hero runs toward it |
| `follow_camera_lock_stick` | the stick does not turn it |
| `follow_camera_turn_to_direction`, `follow_camera_turn_to_point` | turns to a direction or a place; the ones that end in `_at` also set how fast |

**Walls.** `follow_camera_keep_reach` and `cam_follow_constrain_distance` ease `collision.pull_in`, how much closer than
normal the camera is. `cam_follow_sweep_probe` tests growing spheres from the centre to the camera, and
`cam_push_point_out_of_walls` pushes the end point out, in up to three tries. Camera volumes (`CameraVolume` in RAC1)
are in a grid of 64 by 64 cells, `g_camera_collision_grid`.

## The other cameras

| State | Code | What |
|---|---|---|
| `PoseCameraState` | `UpdateCameraTransition`, `cam_init_blend_settings` | held in place by a script; `PoseCameraMode` says how it gets there |
| `TargetCameraState` | `cam_swingshot_init`, `cam_swingshot_update`, `cam_aim_at_hero` | keeps a Swingshot target in view |
| `PathCameraState` | `cam_path_update_cinematic`, `cam_decide_takeover` | flies along a path; the level's values are in `PathCameraInfo` |
| `OrbitCameraState` | `cam_step_toward_goal`, `cam_set_target_and_weight` | around a moby, with a spring for each value |
| `FirstPersonCameraState` | `cam_aligned_update_from_input`, `cam_reset_mode_state` | first person, moved by the stick |

`UpdateVolumeAimCamera`, `cam_volume_update` and `cam_test_trigger_volumes` belong to cameras that never become the
current one. While the hero is in their volume they send requests to the camera behind the hero. Only one can have it at
a time: `cam_claim_request_slot` gives it to the higher priority, `cam_release_request_slot` lets go.

## Compared with RAC1

- `CameraSystem` has a third shake, so all from `current` on is 0x10 further on, and `blend` and `matrix` 0x20.
- `FollowCameraView` is twice as long: its tilt has a spring of its own, and there are offsets for the view.
- `FollowCameraTarget` has 0x10 more, for the magnet boots and the slide.
- RAC1's `FollowCameraUnused` is gone. The parts after it keep their layout.
- `Camera`, `CameraDef`, `CameraFollow`, `CamBlend` and the pose, orbit, target and path states are the same.

## What is still raw

`Camera.type_data` holds something else for each type of camera, so some code still reads it by offset: see
`UpdatePathCamera`. The table of the cameras of a level (`g_camera_defs_l00`) has the type `CameraDef`.
