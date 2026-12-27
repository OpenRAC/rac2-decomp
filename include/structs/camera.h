#ifndef STRUCTS_CAMERA_H
#define STRUCTS_CAMERA_H

#include "common.h"

struct Moby;

/*
 * The cameras. The level has a table of them (CameraDef); each has a slot (Camera) while the level runs, and the state
 * of its type in Camera.state_buf. CameraSystem is what the renderer reads: g_camera in the executable, and one
 * for each level.
 *
 * The structs are rac1-decomp's (include/structs/camera.h, GPL-3.0). The code of RAC2 that uses them reads the same
 * offsets, and CameraSystem is longer: it has a third shake. A field that no code of this game was seen to
 * read has RAC1's meaning (assumed). See docs/game/camera.md.
 */

/* CamBlend.phase. */
enum CamBlendPhase {
    CAM_BLEND_NONE = 0,
    CAM_BLEND_START = 1,   /* the view comes from a camera at rest */
    CAM_BLEND_RESTART = 2, /* the view comes from a blend that was still running */
    CAM_BLEND_RUNNING = 3
};

/* CamBlend.kind and next_kind. */
enum CamBlendKind {
    CAM_BLEND_LERP = 0,      /* straight line, CamBlend.lerp */
    CAM_BLEND_ORBIT = 1,     /* around the new camera, CamBlend.orbit */
    CAM_BLEND_ORBIT_HERO = 2 /* around the hero, CamBlend.orbit */
};

/* CameraInfo.blend_kind: how the view moves to a camera that becomes current. */
enum CameraSwitchKind {
    CAMERA_SWITCH_LERP = 1,
    CAMERA_SWITCH_HANDOFF = 3, /* the new camera starts where the old one was */
    CAMERA_SWITCH_ORBIT = 5,
    CAMERA_SWITCH_HANDOFF_LERP = 6
};

/* Camera.handoff_state */
enum CameraHandoffState {
    CAMERA_NOT_HANDED_OFF = 0,
    CAMERA_POSED = 1, /* the pose camera got its place from a script */
    CAMERA_HANDED_OFF = 2 /* it began from the view of the camera before (CAMERA_TRANSITION_HANDOFF) */
};

/* Camera.transition_state: how the view leaves this camera. Any value but 0 lets an eligible camera take over. */
enum CameraTransition {
    CAMERA_TRANSITION_NONE = 0,
    CAMERA_TRANSITION_RELEASED = 1,
    CAMERA_TRANSITION_BLEND = 2,
    CAMERA_TRANSITION_HANDOFF = 3,
    CAMERA_TRANSITION_CUT = 4,
    CAMERA_TRANSITION_HANDOFF_LERP = 5
};

/* One camera slot, 0xA0 bytes. */
typedef struct Camera {
    /* 0x00 */ f32 basis[3][4]; /* rotation rows; CameraSystem.matrix is a copy */
    /* 0x30 */ f32 pos[4]; /* position */
    /* 0x40 */ u8 type_data[36]; /* per-type state (read by the type's hooks) */
    /* 0x64 */ f32 prev_pos[3]; /* pos as of the last frame or switch */
    /* 0x70 */ void *state_buf; /* the state of its type */
    /* 0x74 */ s32 activation; /* enum CameraActivationMode, from CameraInfo.activation */
    /* 0x78 */ f32 blend_time; /* blend rate or frames for the switch to it; <= 0: default */
    /* 0x7C */ u8 priority; /* 0 = never activates; higher wins (CameraInfo.priority) */
    /* 0x7D */ u8 handoff_state; /* enum CameraHandoffState; rules 1 and 2 only activate once it is set */
    /* 0x7E */ s16 transition_state; /* enum CameraTransition */
    /* 0x80 */ s16 unk_80; /* only set to -1 */
    /* 0x82 */ s16 unk_82; /* the same */
    /* 0x84 */ s16 def_index; /* row of the table */
    /* 0x86 */ s16 id; /* camera id (CameraDef.id): 0 behind the hero; 6 turns shake off */
    /* 0x88 */ u8 mode; /* enum PoseCameraMode, for the pose camera (id 5) */
    /* 0x89 */ u8 hit_wall; /* the camera hit a wall */
    /* 0x8A */ s16 snap; /* nonzero: the wall test jumps to the target once */
    /* 0x8C */ s16 type; /* index into camera_types */
    /* 0x8E */ s16 hard_cut; /* 1 when it became current without a blend */
    /* 0x90 */ u8 pad_90[0x10];
} Camera;

/* What CameraType.check answers: whether the camera takes over from the current one. */
enum CameraCheck {
    CAMERA_CHECK_NEVER = -1,
    CAMERA_CHECK_RULE_DECIDES = 0, /* Camera.activation; any other number is the same */
    CAMERA_CHECK_ALWAYS = 1
};

/* What a type of camera does (g_camera_types; id -1 ends it). A hook of 0 is skipped. */
typedef struct CameraType {
    /* 0x00 */ s32 id; /* the Camera.id of this type */
    /* 0x04 */ s32 (*check)(Camera *camera, Camera *current); /* enum CameraCheck */
    /* 0x08 */ void (*activate)(Camera *camera); /* when it becomes current */
    /* 0x0C */ void (*update)(Camera *camera); /* each frame while it is current */
    /* 0x10 */ void (*exit)(Camera *camera);
} CameraType;

/* The level's parameters for one camera, pointed at by CameraDef.info. */
typedef struct CameraInfo {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ Camera *slot; /* its slot */
    /* 0x08 */ s32 sphere; /* the volumes where the hero must be, < 0 for none (cam_test_trigger_volumes) */
    /* 0x0C */ s32 clip_volume; /* a cuboid; rule 4: the camera can only take over while the hero is inside it */
    /* 0x10 */ s32 cylinder;
    /* 0x14 */ s32 area_path; /* a path used as the outline of an area */
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ u8 priority; /* copied to Camera.priority */
    /* 0x1D */ u8 blend_kind; /* enum CameraSwitchKind */
    /* 0x1E */ u8 pad_1E[0x1];
    /* 0x1F */ u8 activation; /* copied to Camera.activation */
    /* 0x20 */ u8 pad_20[0x4];
    /* 0x24 */ s32 rule7_index; /* rule 7; < 0 none */
} CameraInfo;

/* CameraInfo of a place where the follow camera gets other values (update_volume_aim_camera). */
typedef struct VolumeCameraInfo {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 sphere; /* the first part is the one of CameraInfo */
    /* 0x0C */ s32 clip_volume;
    /* 0x10 */ s32 cylinder;
    /* 0x14 */ s32 area_path;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 ticks; /* how long the hero is in the volume, up to 200 */
    /* 0x24 */ s16 orbit_clamp; /* 0: turns the clamp of the orbit off */
    /* 0x26 */ s16 left; /* the hero left the volume */
    /* 0x28 */ f32 auto_pitch; /* degrees; 0 in this and the next values: the follow camera keeps its own */
    /* 0x2C */ f32 pitch; /* how the camera looks; both 0: taken from CameraDef.rot */
    /* 0x30 */ f32 yaw;
    /* 0x34 */ s32 needs_still_camera; /* only while the player does not turn the camera */
    /* 0x38 */ f32 distance; /* these four are worked out when the hero comes in */
    /* 0x3C */ f32 height;
    /* 0x40 */ f32 look_height;
    /* 0x44 */ f32 view_offset;
    /* 0x48 */ s16 not_in_vehicle;
    /* 0x4A */ s16 only_in_vehicle;
} VolumeCameraInfo;

/* CameraInfo of the camera of a zone (cam_is_hero_in_volume). */
typedef struct ZoneCameraInfo {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 sphere; /* the first part is the one of CameraInfo */
    /* 0x0C */ s32 clip_volume;
    /* 0x10 */ s32 cylinder;
    /* 0x14 */ s32 area_path;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s16 kind; /* 2: also for a hero on a zipline, 4: also for a hero on a rail */
    /* 0x2E */ s16 anywhere; /* > 0: such a hero does not have to be in a volume */
    /* 0x30 */ u8 pad_30[0x18];
    /* 0x48 */ s16 unk_48; /* 1 here with a value in the next: the camera is not used */
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ s32 second_cuboid;
} ZoneCameraInfo;

/* CameraInfo of the camera that goes along with the hero between two paths (cam_path_start, cam_path_init). */
typedef struct RailCameraInfo {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 sphere; /* the first part is the one of CameraInfo */
    /* 0x0C */ s32 clip_volume;
    /* 0x10 */ s32 cylinder;
    /* 0x14 */ s32 area_path;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 path; /* < 0 for none */
    /* 0x24 */ s32 rail;
    /* 0x28 */ s32 first_edge; /* paths */
    /* 0x2C */ s32 second_edge;
    /* 0x30 */ s32 kind; /* 2: the edges are measured along the path; 3: a closer camera */
    /* 0x34 */ s16 edges_ready;
    /* 0x36 */ s16 ahead; /* kind 3: it starts in front of the hero */
} RailCameraInfo;

/* CameraInfo of the camera of a small round planet (cam_update_zone_control_l26). */
typedef struct PlanetCameraInfo {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 started;
    /* 0x24 */ f32 start_distance; /* of the camera from the middle of the planet */
    /* 0x28 */ s32 cuboids[6]; /* the near values count in them; < 0 ends the list */
    /* 0x40 */ f32 near_distance;
    /* 0x44 */ f32 near_height;
    /* 0x48 */ f32 far_distance;
    /* 0x4C */ f32 far_height;
    /* 0x50 */ s32 steer_delay; /* frames after the player turned the camera */
} PlanetCameraInfo;

/* CameraInfo of the cameras of the ship. */
typedef struct ShipCameraInfo {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 ship_moby; /* index of the moby */
    /* 0x24 */ u8 pad_24[0x34];
    /* 0x58 */ s32 hit_timer; /* frames until a new hit counts */
    /* 0x5C */ s32 fight_group; /* the group of mobys of the fight; it does not start again when the group is done */
} ShipCameraInfo;

/* CameraInfo of the camera of update_region_camera. */
typedef struct RegionCameraInfo {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 cuboids[16]; /* a fixed view in each, -1 for none */
    /* 0x60 */ s32 moby; /* the moby it follows */
} RegionCameraInfo;

/* One row of the level's camera table (g_camera_defs). */
typedef struct CameraDef {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u16 id; /* copied to Camera.id */
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ f32 rot[3];
    /* 0x1C */ CameraInfo *info;
} CameraDef;

/* A shake of the picture (CameraSystem.shake) */
typedef struct CameraShakeChannel {
    /* 0x00 */ f32 amplitude;
    /* 0x04 */ f32 offset; /* of this frame */
    /* 0x08 */ s32 frames; /* countdown */
    /* 0x0C */ s32 frames_max; /* the longest countdown since it started */
} CameraShakeChannel;

/* What the follow camera keeps of the hero from frame to frame (CameraSystem.follow). */
typedef struct CameraFollow {
    /* 0x00 */ f32 pos[4]; /* hero position, z sprung (w: raw z) */
    /* 0x10 */ f32 z_vel; /* spring velocity of pos.z */
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 up[4]; /* sprung up direction (minus the hero's gravity_dir) */
    /* 0x30 */ f32 up_target[4]; /* this frame's up */
    /* 0x40 */ f32 up_target_prev[4]; /* last frame's up */
    /* 0x50 */ f32 up_vel[4]; /* spring velocities of up */
    /* 0x60 */ f32 hero_prev[4]; /* hero position last frame */
    /* 0x70 */ f32 hero_delta[4]; /* hero movement this frame */
    /* 0x80 */ f32 hero_delta_side[4]; /* its part across up, then normalised */
    /* 0x90 */ f32 hero_delta_up[4]; /* its part along up */
    /* 0xA0 */ f32 hero_dist; /* |hero_delta| */
    /* 0xA4 */ f32 side_dist; /* |part across up| */
    /* 0xA8 */ f32 up_dist; /* part along up */
    /* 0xAC */ f32 yaw_hist[5]; /* hero yaw (motion.rot.z), oldest first */
    /* 0xC0 */ s32 coll_bits; /* added to what the camera collides with */
    /* 0xC4 */ struct Moby *hero_coll_moby; /* 0 none */
    /* 0xC8 */ f32 black_fade_rate; /* per frame, 0: no fade (cam_update_black_fade) */
    /* 0xCC */ f32 black_fade_goal;
    /* 0xD0 */ s32 black_fade_hold; /* frames at the goal before it goes back to 0 */
    /* 0xD4 */ f32 white_fade_rate; /* the same for the white fade (cam_update_white_fade) */
    /* 0xD8 */ f32 white_fade_back_rate; /* on the way back to 0 */
    /* 0xDC */ f32 white_fade_goal;
    /* 0xE0 */ s32 white_fade_hold;
    /* 0xE4 */ struct Moby *look_moby; /* the follow camera turns to it, 0 none */
    /* 0xE8 */ s32 look_frames; /* how long it has done that; the turn gets faster until 400 ticks */
    /* 0xEC */ u8 pad_EC[0x4];
} CameraFollow; /* 0xF0 bytes */

/* The eased blend that moves the view (CameraSystem.blend.lerp). */
typedef struct CamBlendLerp {
    /* 0x00 */ f32 rot_t; /* rotation progress 0..1 */
    /* 0x04 */ f32 rot_rate; /* per frame, times frame_scale */
    /* 0x08 */ f32 rot_rate_cfg; /* set by the switch (0.018, 0.01, or Camera.blend_time); first person 0.05 */
    /* 0x0C */ f32 pos_t; /* position progress 0..1 */
    /* 0x10 */ f32 pos_rate;
    /* 0x14 */ f32 pos_rate_cfg;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 from_rot[4]; /* quaternion it starts from */
    /* 0x30 */ f32 from_pos[4]; /* position it starts from */
    /* 0x40 */ f32 pos[4]; /* blended position */
    /* 0x50 */ f32 rot[4]; /* blended rotation quaternion */
} CamBlendLerp;

/* The yaw/pitch/distance blend that moves the view (CameraSystem.blend.orbit). */
typedef struct CamBlendOrbit {
    /* 0x00 */ f32 yaw;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ f32 dist;
    /* 0x0C */ s32 frames_left; /* counted down (fast_dec_timer) */
    /* 0x10 */ f32 inv_frames; /* 1 / frames_left at the start */
    /* 0x14 */ s32 frames; /* length; the switch sets it (40, or Camera.blend_time); target camera 60 or 45 */
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 fwd[4]; /* axes the angles are measured in */
    /* 0x30 */ f32 up[4];
    /* 0x40 */ f32 rot[4]; /* rotation quaternion */
    /* 0x50 */ f32 pos[4]; /* position */
    /* 0x60 */ f32 saved_rot[4]; /* quaternion kept across a restart */
} CamBlendOrbit;

/* The switch blend: CameraSystem.blend. */
typedef struct CamBlend {
    /* 0x00 */ s16 phase; /* enum CamBlendPhase */
    /* 0x02 */ u8 kind; /* enum CamBlendKind of the running blend */
    /* 0x03 */ u8 next_kind; /* the kind the switch asked for */
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ CamBlendLerp lerp;
    /* 0x70 */ CamBlendOrbit orbit;
} CamBlend;

/* The last block of CameraSystem: while a target for the Swingshot is near, the follow camera looks at a higher point,
   so that the player sees it. */
typedef struct TargetLook {
    /* 0x00 */ Camera *camera; /* 0 when no target was found in this frame */
    /* 0x04 */ struct Moby *target; /* the nearest one */
    /* 0x08 */ f32 distance; /* from the camera */
    /* 0x0C */ f32 strength; /* 0 to 1: how much of the 0.35 the point looked at goes up */
    /* 0x10 */ void (*apply)(void); /* the follow camera calls it each frame when it is set */
} TargetLook;

/* The camera block. */
#define CAM_DEFAULT_FOV 1.1243411f /* 64.42 degrees */

/* CameraSystem.fov_mode: how the field of view gets to its goal (cam_set_fov). */
enum CamFovMode {
    CAM_FOV_SET = 0,
    CAM_FOV_LINEAR = 1,
    CAM_FOV_COSINE = 2,
    CAM_FOV_SPRING = 3
};

typedef struct CameraSystem {
    /* 0x000 */ f32 to_view[4][4]; /* from the level to the view, without the place of the eye */
    /* 0x040 */ f32 view_matrix[4][4]; /* to pixels */
    /* 0x080 */ f32 offset_matrix[4][4];
    /* 0x0C0 */ f32 clip_matrix[4][4];
    /* 0x100 */ f32 screen_matrix[4][4];
    /* 0x140 */ f32 pos[4]; /* the eye */
    /* 0x150 */ f32 rot[4]; /* Euler angles of matrix; [2] is the yaw */
    /* 0x160 */ CameraShakeChannel shake[3];
    /* 0x190 */ Camera *current;
    /* 0x194 */ Camera *previous;
    /* 0x198 */ u8 pad_198[0x8];
    /* 0x1A0 */ CameraFollow follow;
    /* 0x290 */ CamBlend blend;
    /* 0x370 */ f32 matrix[3][4]; /* rows of the view's rotation; the first is where it looks */
    /* 0x3A0 */ TargetLook target_look;
    /* 0x3B4 */ u8 pad_3B4[0xC];
    /* 0x3C0 */ f32 unk_3C0[2]; /* only cleared, together with the next two */
    /* 0x3C8 */ f32 water_offset; /* height of the eye above the water surface (assumed) */
    /* 0x3CC */ f32 unk_3CC;
    /* 0x3D0 */ f32 fov_velocity;
    /* 0x3D4 */ f32 fov_goal; /* the field of view, in radians */
    /* 0x3D8 */ f32 fov;
    /* 0x3DC */ f32 fov_stiffness; /* of the spring, for CAM_FOV_SPRING */
    /* 0x3E0 */ f32 fov_damping;
    /* 0x3E4 */ f32 fov_max_step;
    /* 0x3E8 */ u8 fov_mode; /* enum CamFovMode */
    /* 0x3E9 */ u8 fov_changes; /* 0 once fov is at its goal */
    /* 0x3EA */ s16 fov_frames; /* left, for the two blends */
    /* 0x3EC */ f32 fov_rate; /* 1 / the frames of the blend */
    /* 0x3F0 */ f32 fov_start; /* of the blend */
    /* 0x3F4 */ u8 pad_3F4[0xC];
    /* 0x400 */ s32 in_water; /* the eye is under the water surface */
    /* 0x404 */ s32 water_frames; /* counts up; starts at 0 when in_water changes (assumed) */
} CameraSystem;

/* The states that Camera.state_buf points to. Each kind of camera has its own. */

/* The first-person camera. */
typedef struct FirstPersonCameraState {
    /* 0x00 */ f32 yaw_input; /* smoothed stick, -1..1 */
    /* 0x04 */ f32 yaw_vel;
    /* 0x08 */ f32 pitch_input;
    /* 0x0C */ f32 pitch_vel;
    /* 0x10 */ f32 pitch; /* how far the view is turned up or down */
    /* 0x14 */ f32 push; /* how far the eye moves along the view */
    /* 0x18 */ f32 push_vel;
} FirstPersonCameraState;

/* How the pose camera gets to its goal (Camera.mode). Any other value uses the springs. */
enum PoseCameraMode {
    POSE_CAMERA_SNAP = 1,
    POSE_CAMERA_EASE = 2, /* in a straight line, over PoseCameraMove.frames */
    POSE_CAMERA_ORBIT = 3 /* around the hero, over PoseCameraMove.frames */
};

typedef struct PoseCameraTurn {
    /* 0x00 */ f32 vel[3];
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ f32 stiffness;
    /* 0x24 */ f32 damping;
    /* 0x28 */ f32 max_speed;
    /* 0x2C */ s16 enabled;
    /* 0x2E */ u8 pad_2E[0x2];
} PoseCameraTurn;

typedef struct PoseCameraGoal {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ f32 rot[4]; /* Euler angles */
} PoseCameraGoal;

typedef struct PoseCameraMove {
    /* 0x00 */ s32 frames_left;
    /* 0x04 */ s32 frames;
    /* 0x08 */ f32 goal_polar[3]; /* yaw, pitch and distance of the goal, seen from the hero */
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ f32 polar[3]; /* the same for the camera now */
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 center[4]; /* what the camera turns around; eased to the hero */
    /* 0x40 */ s32 collide; /* nonzero: the camera stops at walls */
    /* 0x44 */ f32 start_slope; /* how the distance eases: the value of the curve before its start; 1 starts at rest */
    /* 0x48 */ f32 end_slope; /* and the one after its end */
} PoseCameraMove;

/* Camera id 5. */
typedef struct PoseCameraState {
    /* 0x000 */ f32 pos_vel[3];
    /* 0x00C */ u8 pad_00C[0x4];
    /* 0x010 */ f32 pos_stiffness;
    /* 0x014 */ f32 pos_damping;
    /* 0x018 */ f32 pos_max_speed;
    /* 0x01C */ s16 pos_enabled;
    /* 0x01E */ u8 pad_01E[0x12];
    /* 0x030 */ PoseCameraTurn turn;
    /* 0x060 */ u8 pad_060[0x20];
    /* 0x080 */ PoseCameraGoal goal;
    /* 0x0A0 */ u8 pad_0A0[0x20];
    /* 0x0C0 */ s32 unk_C0; /* only set to 4 */
    /* 0x0C4 */ u8 pad_0C4[0x1C];
    /* 0x0E0 */ PoseCameraMove move;
} PoseCameraState;

/* The five values an orbit camera eases: yaw, pitch and distance around its origin, then the extra pitch and yaw of
   the view. */
#define ORBIT_YAW 0
#define ORBIT_PITCH 1
#define ORBIT_DIST 2
#define ORBIT_VIEW_PITCH 3
#define ORBIT_VIEW_YAW 4

typedef struct OrbitCameraOrigin {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ f32 rot[4]; /* Euler angles; the goal yaw is measured from rot[2] */
    /* 0x20 */ u8 pad_20[0x20];
    /* 0x40 */ s32 unk_40; /* only cleared, as the next one */
    /* 0x44 */ s32 unk_44;
} OrbitCameraOrigin;

/* Camera id 6, and the other cameras that use the orbit functions. */
typedef struct OrbitCameraState {
    /* 0x00 */ f32 vel[5];
    /* 0x14 */ f32 goal[5];
    /* 0x28 */ f32 stiffness[5];
    /* 0x3C */ f32 damping[5];
    /* 0x50 */ f32 max_speed[5];
    /* 0x64 */ f32 start[5]; /* the values it starts at around a moby */
    /* 0x78 */ u8 pad_78[0x8];
    /* 0x80 */ f32 origin_goal[4];
    /* 0x90 */ f32 origin_vel[3];
    /* 0x9C */ s32 origin_snap; /* nonzero: origin takes origin_goal at once */
    /* 0xA0 */ f32 origin_stiffness;
    /* 0xA4 */ f32 origin_damping;
    /* 0xA8 */ f32 origin_max_speed;
    /* 0xAC */ f32 roll;
    /* 0xB0 */ OrbitCameraOrigin origin;
} OrbitCameraState;

typedef struct TargetCameraFollow {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 dir[4]; /* level direction from the camera to the hero (to the target when a pull starts) */
    /* 0x40 */ s32 use_hero_moby_yaw; /* 1: turn to hero_moby's yaw, not the hero's motion yaw */
    /* 0x44 */ struct Moby *hero_moby;
    /* 0x48 */ f32 unk_48; /* only set, 12 degrees */
    /* 0x4C */ f32 look_height; /* height above the hero that the view looks at */
    /* 0x50 */ u8 pad_50[0x8];
    /* 0x58 */ f32 unk_58; /* only set, 0.1 degrees */
    /* 0x5C */ f32 unk_5C; /* only set, -0.25 degrees */
} TargetCameraFollow;

/* The camera while the hero swings from, or is pulled to, a target (Swingshot and grapple). The unknown ones are only
   set (setup in camera_modes_and_scripts.c); 0x00 to 0x1C lie like the first spring of PoseCameraState. */
typedef struct TargetCameraState {
    /* 0x00 */ f32 unk_00[3]; /* cleared */
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10; /* 0.01 */
    /* 0x14 */ f32 unk_14; /* 0.3 */
    /* 0x18 */ s32 unk_18; /* 0 */
    /* 0x1C */ s16 unk_1C; /* 0 */
    /* 0x1E */ s16 unk_1E; /* 120 ticks */
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 view_turn; /* turn speed toward the hero; a 0..1 share of the turn in state 0x25 */
    /* 0x34 */ f32 unk_34; /* 0.02 */
    /* 0x38 */ f32 unk_38; /* 0.2 */
    /* 0x3C */ s32 unk_3C; /* 0 */
    /* 0x40 */ TargetCameraFollow follow;
    /* 0xA0 */ f32 distance;
    /* 0xA4 */ f32 unk_A4; /* 0.5 */
    /* 0xA8 */ u8 pad_A8[0x8];
    /* 0xB0 */ f32 height;
    /* 0xB4 */ f32 unk_B4; /* 0.05 */
    /* 0xB8 */ f32 yaw;
    /* 0xBC */ f32 yaw_vel;
    /* 0xC0 */ struct Moby *target; /* what the state was set up for */
} TargetCameraState;

/* Where the follow camera's view is, under its basis. The second half is RAC2's own. */
typedef struct FollowCameraView {
    /* 0x00 */ s16 blend_frames; /* frames left to blend from the view kept in Camera.type_data */
    /* 0x02 */ s16 pitch_down; /* (RAC1's) */
    /* 0x04 */ f32 look_height; /* eased FollowCameraTarget.look_height */
    /* 0x08 */ f32 height; /* eased FollowCameraOrbit.height */
    /* 0x0C */ f32 look_height_vel;
    /* 0x10 */ f32 height_vel;
    /* 0x14 */ f32 tilt; /* taken off the pitch, on a slope or in a fall */
    /* 0x18 */ f32 tilt_vel;
    /* 0x1C */ f32 tilt_stiffness;
    /* 0x20 */ f32 tilt_damping;
    /* 0x24 */ f32 blend_rate; /* 1 / all frames of the blend */
    /* 0x28 */ f32 yaw_offset; /* turns the view around the up direction */
    /* 0x2C */ f32 side_offset; /* follow_camera_set_view_offset sets these three: a distance */
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 yaw_limit; /* and two angles (assumed: limits) */
    /* 0x38 */ f32 pitch_limit;
    /* 0x3C */ u8 pad_3C[0x4];
} FollowCameraView;

/* FollowCameraTarget.mode: what the follow camera does with the height of the hero. In
   the modes with "moves" the height goes evenly from move_from to move_to, whatever the hero does. */
enum FollowCameraMode {
    FOLLOW_CAMERA_ON_GROUND = 0, /* follows the hero */
    FOLLOW_CAMERA_FALL = 1,
    FOLLOW_CAMERA_JUMP = 2, /* a plain jump: the height stays, until the hero sinks below the middle of the view */
    FOLLOW_CAMERA_HELI_JUMP = 3, /* moves up */
    FOLLOW_CAMERA_MOVE_DONE = 4, /* after the move of 3, 5 or 7: follows the hero again */
    FOLLOW_CAMERA_DOUBLE_JUMP = 5, /* moves up; also the jump with the Thruster-Pack */
    FOLLOW_CAMERA_HIGH_JUMP_UP = 6, /* moves up */
    FOLLOW_CAMERA_HIGH_JUMP_DOWN = 7, /* moves back down */
    FOLLOW_CAMERA_JUMP_12 = 8, /* holds the height; nothing starts that state of the hero */
    FOLLOW_CAMERA_SLAM = 9, /* a wrench slam: between where it was and the hero */
    FOLLOW_CAMERA_SLAM_ENDS = 10,
    FOLLOW_CAMERA_FATAL_FALL = 11 /* stays and looks after the hero */
};

/* What the follow camera keeps in view. "Up" is the up direction in CameraFollow, which is not always the z axis. */
typedef struct FollowCameraTarget {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ f32 pos_up[4]; /* its part along up */
    /* 0x20 */ f32 move_from[4]; /* pos_up at the start of a move (modes 3, 5, 6, 7, 9 and 10) */
    /* 0x30 */ f32 move_to[4]; /* and at its end (not 9 and 10) */
    /* 0x40 */ f32 look[4]; /* the point looked at */
    /* 0x50 */ f32 origin[4]; /* what the camera orbits */
    /* 0x60 */ f32 eased[4]; /* pos, behind by two springs */
    /* 0x70 */ f32 side_vel[4];
    /* 0x80 */ f32 up_vel[4];
    /* 0x90 */ f32 eased_look[4]; /* pos plus look_height, behind by its own spring; the view does not use it */
    /* 0xA0 */ f32 eased_look_vel[4];
    /* 0xB0 */ f32 look_height; /* height of look above pos */
    /* 0xB4 */ f32 look_height_goal;
    /* 0xB8 */ f32 look_height_stiffness;
    /* 0xBC */ f32 look_height_vel;
    /* 0xC0 */ struct Moby *moby; /* the hero's */
    /* 0xC4 */ u8 mode; /* enum FollowCameraMode */
    /* 0xC5 */ s8 prev_mode;
    /* 0xC6 */ s16 blend_frames; /* frames left of the blend between two modes */
    /* 0xC8 */ f32 blend_rate; /* 1 / all of them */
    /* 0xCC */ f32 move_rate; /* the same for a move */
    /* 0xD0 */ f32 move_offset;
    /* 0xD4 */ s16 move_frames;
    /* 0xD6 */ u8 sliding; /* set each frame of a slide: look goes from pos to eased, so it lags behind */
    /* 0xD7 */ u8 move_hit; /* the camera touched something during the move */
    /* 0xD8 */ s16 slide_frames; /* how far that is; it counts back down when nothing asks for it */
    /* 0xDA */ s16 look_height_set; /* look_height_goal was set this frame */
    /* 0xDC */ f32 side_stiffness;
    /* 0xE0 */ f32 side_damping;
    /* 0xE4 */ f32 up_stiffness;
    /* 0xE8 */ f32 up_damping;
    /* 0xEC */ s16 slide_frames_max; /* RAC2's own from here on */
    /* 0xEE */ s16 pivot_phase; /* 1 while the magnet boots hold the pivot, then counts to 16 */
    /* 0xF0 */ f32 up_gap; /* how far the eased height is from pos_up */
    /* 0xF4 */ u8 pad_F4[0xC];
} FollowCameraTarget;

typedef struct FollowCameraOrbit {
    /* 0x00 */ f32 offset[4]; /* from FollowCameraTarget.origin to the camera */
    /* 0x10 */ f32 eased_offset[4];
    /* 0x20 */ f32 yaw_vel; /* the three springs of eased_offset */
    /* 0x24 */ f32 pitch_vel;
    /* 0x28 */ f32 dist_vel;
    /* 0x2C */ f32 distance;
    /* 0x30 */ f32 height; /* height of origin above pos */
    /* 0x34 */ f32 yaw_step; /* this frame's turn from the stick */
    /* 0x38 */ f32 pitch_step;
    /* 0x3C */ s16 distance_set; /* distance_goal was set this frame; else it goes back to the default */
    /* 0x3E */ s16 height_set;
    /* 0x40 */ f32 distance_goal;
    /* 0x44 */ f32 distance_vel;
    /* 0x48 */ f32 distance_stiffness;
    /* 0x4C */ f32 height_goal;
    /* 0x50 */ f32 height_vel;
    /* 0x54 */ f32 height_stiffness;
    /* 0x58 */ f32 rest_distance; /* the distance when the camera is not pulled back */
    /* 0x5C */ u8 pad_5C[0x4];
} FollowCameraOrbit;

/* FollowCameraTurn.flags */
#define FOLLOW_CAMERA_LOCK_YAW 1 /* the stick does not turn the camera */
#define FOLLOW_CAMERA_LOCK_PITCH 2

typedef struct FollowCameraTurn {
    /* 0x00 */ f32 yaw; /* eased stick, -1..1 */
    /* 0x04 */ f32 yaw_vel;
    /* 0x08 */ f32 pitch;
    /* 0x0C */ f32 pitch_vel;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 yaw_speed; /* radians a frame at full stick */
    /* 0x18 */ f32 unk_18; /* only set, 30 degrees */
    /* 0x1C */ f32 auto_yaw; /* used as the stick while the player does not touch it */
    /* 0x20 */ f32 carry_yaw; /* turn of the platform the hero stands on */
    /* 0x24 */ f32 auto_pitch; /* angle the view goes to while the player does not touch the stick */
} FollowCameraTurn;

typedef struct FollowCameraCollision {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4]; /* only cleared */
    /* 0x20 */ f32 eye[4]; /* where the camera ended up */
    /* 0x30 */ f32 pull_in; /* how much closer than the orbit's distance it is */
    /* 0x34 */ s16 pull_in_frames; /* ticks left of the way back out */
    /* 0x36 */ s16 unk_36; /* only set to 0 */
    /* 0x38 */ s16 surface; /* 1 at a ceiling, -1 at a floor, 0 at a wall or nothing */
    /* 0x3A */ s16 let_out; /* goes back out whatever is hit and whatever the stick does, twice as fast */
    /* 0x3C */ f32 step_growth; /* the sweep from the origin to the camera: how the probes get bigger */
    /* 0x40 */ f32 steps; /* number of probes + 1 */
    /* 0x44 */ f32 probe_scale;
    /* 0x48 */ s32 mask; /* COLL_* */
    /* 0x4C */ s32 blocked_frames; /* frames the hero has been out of sight */
} FollowCameraCollision;

/* FollowCameraControl.mode */
enum FollowCameraControlMode {
    FOLLOW_CONTROL_NONE = 0,
    FOLLOW_CONTROL_NEAR_MOBY = 1, /* a moby within 15 of the hero has MobyTargetInfo.steers_camera set */
    FOLLOW_CONTROL_GIANT_CLANK = 2, /* a swing camera for Giant Clank steers it */
    FOLLOW_CONTROL_LOCKED = 333 /* a swing camera that takes the stick away steers it */
};

typedef struct FollowCameraControl {
    /* 0x00 */ struct Camera *volume; /* the volume camera (Camera *) that steers it now, or 0 */
    /* 0x04 */ s16 pull_back_frames; /* nonzero while it is pulled back because the hero runs toward it */
    /* 0x06 */ s16 no_pull_back; /* set each frame */
    /* 0x08 */ f32 pull_back; /* the distance then */
    /* 0x0C */ f32 pull_back_goal;
    /* 0x10 */ s32 mode; /* enum FollowCameraControlMode */
    /* 0x14 */ u8 pad_14[0xC];
} FollowCameraControl;

/* Camera id 0, the one behind the hero. */
typedef struct FollowCameraState {
    /* 0x000 */ f32 eye[4]; /* last frame's orbit.origin + offset: where the camera goes to, before the springs */
    /* 0x010 */ s16 keep_orbit; /* above 0: the offset follows last frame's position. Set again each frame */
    /* 0x012 */ s16 turn_frames; /* the three timers of its overrides */
    /* 0x014 */ s16 turn_fade_frames;
    /* 0x016 */ s16 turn_rise_frames;
    /* 0x018 */ u8 pad_018[0x8];
    /* 0x020 */ FollowCameraView view;
    /* 0x060 */ FollowCameraTarget target;
    /* 0x160 */ FollowCameraOrbit orbit;
    /* 0x1C0 */ FollowCameraTurn turn;
    /* 0x1E8 */ u8 pad_1E8[0x8];
    /* 0x1F0 */ FollowCameraCollision collision;
    /* 0x240 */ FollowCameraControl control;
} FollowCameraState;

/* CameraInfo of the cameras that fly along a path (ids 19 and 20). */
typedef struct PathCameraInfo {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 sphere; /* where the hero must be, < 0 for none; only one of the four counts */
    /* 0x0C */ s32 clip_volume; /* a cuboid */
    /* 0x10 */ s32 cylinder;
    /* 0x14 */ s32 area_path; /* a path used as the outline of an area */
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 path; /* the path of the camera */
    /* 0x24 */ s32 look_path; /* the path of the point looked at, used without look_moby */
    /* 0x28 */ s32 look_moby; /* index of the moby looked at; < 0 for none */
    /* 0x2C */ f32 look_offset[3]; /* from that moby, along the axes of the view */
    /* 0x38 */ u8 started;
    /* 0x39 */ u8 finished; /* ends the flight */
    /* 0x3A */ s16 frames; /* how long the flight takes, in ticks; 0 uses speed as it is */
    /* 0x3C */ f32 speed; /* per second */
    /* 0x40 */ s32 move_in_fade; /* id 19: keeps flying while the picture fades at the end */
    /* 0x44 */ s32 required_hero_state; /* < 0 for any */
    /* 0x48 */ s32 required_control_mode; /* < 0 for any */
    /* 0x4C */ s32 keep_hero_state; /* id 19, 0: the hero waits during the flight and is idle after it */
    /* 0x50 */ s32 racer_moby; /* id 20: the moby whose group goes to the hero's rail at the end */
    /* 0x54 */ s32 hero_cuboid; /* id 20: where the hero is put */
    /* 0x58 */ s32 is_cutscene; /* the spline path camera: the flight counts as a cutscene */
} PathCameraInfo;

/* A spring the path cameras set up. Nothing seen here reads it. */
typedef struct PathCameraSpring {
    /* 0x00 */ f32 stiffness;
    /* 0x04 */ f32 damping;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ u8 vel[16];
} PathCameraSpring;

/* How far the flight is. */
typedef struct PathCameraRun {
    /* 0x00 */ s32 segment; /* piece of the path */
    /* 0x04 */ f32 segment_dist; /* distance on it */
    /* 0x08 */ f32 path_length;
    /* 0x0C */ f32 look_path_length;
    /* 0x10 */ f32 dist; /* flown so far */
    /* 0x14 */ s16 stage; /* enum PathCameraStage */
    /* 0x16 */ s16 timer; /* frames left */
} PathCameraRun;

/* The path's points that set a field of view. */
typedef struct PathCameraZoom {
    /* 0x00 */ s16 point[8]; /* -1 ends the list */
    /* 0x10 */ f32 fov[8]; /* degrees */
    /* 0x30 */ f32 old_fov; /* radians, from before the flight; put back at the end */
} PathCameraZoom;

enum PathCameraStage {
    PATH_CAMERA_START = 0, /* id 19 first fades out */
    PATH_CAMERA_FLY = 1,
    PATH_CAMERA_FADE = 2, /* id 19 only, as the next one */
    PATH_CAMERA_DONE = 3
};

/* State of the cameras that fly along a path (ids 19 and 20). */
typedef struct PathCameraState {
    /* 0x00 */ PathCameraSpring spring[2];
    /* 0x40 */ PathCameraRun run;
    /* 0x58 */ PathCameraZoom zoom;
} PathCameraState;

#endif /* STRUCTS_CAMERA_H */
