#ifndef PVARS_LIFT_SCENE_H
#define PVARS_LIFT_SCENE_H

#include "common.h"
#include "structs/cam_override.h"

/* Moby.state */
enum LiftSceneState {
    LIFT_SCENE_WAITS_FOR_HERO = 1,
    LIFT_SCENE_GUARD_FIGHT = 2,
    LIFT_SCENE_LIFT_MOVES = 3,
    LIFT_SCENE_WAY_OUT = 4,
    LIFT_SCENE_WAITS_FOR_SWITCH = 5,
    LIFT_SCENE_FADES = 6, /* then goes to next_state */
    LIFT_SCENE_IS_DONE = 7
};

/*
 * Class 4351.
 * Its update: lift_scene_update.
 */
typedef struct LiftSceneVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ CamOverride *camera;
    /* 0x18 */ s32 exit_trigger;
    /* 0x1C */ s32 enter_trigger;
    /* 0x20 */ s32 cuboids[4];
    /* 0x30 */ s32 gate_camera;
    /* 0x34 */ s32 door_camera;
    /* 0x38 */ s32 group_list;
    /* 0x3C */ s32 lift;
    /* 0x40 */ s32 panel;
    /* 0x44 */ s32 beam;
    /* 0x48 */ s32 guard;
    /* 0x4C */ s32 switch_entity;
    /* 0x50 */ s32 door;
    /* 0x54 */ s32 guard_mission;
    /* 0x58 */ s32 exit_mission;
    /* 0x5C */ s32 switch_mission;
    /* 0x60 */ s32 last_mission;
    /* 0x64 */ s32 lift_mission;
    /* 0x68 */ f32 volume;
    /* 0x6C */ s32 fade_timer;
    /* 0x70 */ s32 next_state;
    /* 0x74 */ s32 wait_timer;
    /* 0x78 */ s32 fade_length;
    /* 0x7C */ s32 fight_music;
    /* 0x80 */ s32 calm_music;
    /* 0x84 */ s32 end_music;
    /* 0x88 */ s32 music_fade;
    /* 0x8C */ s32 frames;
} LiftSceneVars;

typedef char LiftSceneVarsSizeCheck[(sizeof(LiftSceneVars) == 0x90) ? 1 : -1];

#endif /* PVARS_LIFT_SCENE_H */
