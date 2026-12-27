#ifndef PVARS_HOVERBIKE_RACER_H
#define PVARS_HOVERBIKE_RACER_H

#include "structs/moby_trail.h"
#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 3004.
 * Its update: UpdateHoverbikeRace.
 */
typedef struct HoverbikeRacerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ MoveController move;
    /* 0x110 */ u8 pad_110[0xC];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ s32 route_path;
    /* 0x124 */ s32 route_segment;
    /* 0x128 */ u8 pad_128[0x38];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x34];
    /* 0x198 */ s32 start_moby;
    /* 0x19C */ s32 second_moby;
    /* 0x1A0 */ s32 last_route_cuboid; /* a racer in it may take its last route (Barlow) */
    /* 0x1A4 */ s32 shortcut_moby; /* the hero may open it (Joba) */
    /* 0x1A8 */ s32 primary;
    /* 0x1AC */ s32 branches[4];
    /* 0x1BC */ s32 links[4];
    /* 0x1CC */ s32 parents[4];
    /* 0x1DC */ s32 linked_moby;
    /* 0x1E0 */ s32 third_moby;
    /* 0x1E4 */ s32 slots_1E4[21];
    /* 0x238 */ s32 finish_moby;
    /* 0x23C */ s32 effects[8];
    /* 0x25C */ s32 group_25C;
    /* 0x260 */ s32 group_260;
    /* 0x264 */ u8 pad_264[0x8];
    /* 0x26C */ f32 bounce_z;
    /* 0x270 */ s32 node;
    /* 0x274 */ s16 is_airborne;
    /* 0x276 */ s16 air_frames;
    /* 0x278 */ s32 pad_boost_time;
    /* 0x27C */ f32 boost_speed; /* added to speed */
    /* 0x280 */ f32 moved; /* over the ground in the last frame */
    /* 0x284 */ f32 tilt;
    /* 0x288 */ f32 speed_change; /* of the spring that moves speed */
    /* 0x28C */ f32 view_angle;
    /* 0x290 */ f32 velocity[4];
    /* 0x2A0 */ f32 last_velocity[4];
    /* 0x2B0 */ f32 up[4]; /* the bike turns to it */
    /* 0x2C0 */ f32 stick_input[4];
    /* 0x2D0 */ f32 start_position[4];
    /* 0x2E0 */ f32 start_rotation[4];
    /* 0x2F0 */ f32 push_velocity[4]; /* from a hit, while push_frames runs */
    /* 0x300 */ s32 pitch_change;
    /* 0x304 */ f32 tilt_change;
    /* 0x308 */ f32 yaw_change;
    /* 0x30C */ f32 speed;
    /* 0x310 */ f32 race_distance;
    /* 0x314 */ s32 anim_id;
    /* 0x318 */ s32 anim_frame;
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 place;
    /* 0x324 */ s32 scrape_frames; /* until scrape_voice stops */
    /* 0x328 */ s32 scrape_voice;
    /* 0x32C */ s32 scrape_sound;
    /* 0x330 */ s32 sound;
    /* 0x334 */ s32 engine_voice;
    /* 0x338 */ s32 boost_time;
    /* 0x33C */ s32 boost_count;
    /* 0x340 */ s32 finish_count;
    /* 0x344 */ s32 win_count;
    /* 0x348 */ u8 is_drift_ready;
    /* 0x349 */ u8 is_landing;
    /* 0x34A */ s16 rider_lean_anim; /* of the rider after a wall hit */
    /* 0x34C */ s32 landing_frames;
    /* 0x350 */ u8 pad_350[0x4];
    /* 0x354 */ f32 landing_pitch; /* added to the pitch each frame */
    /* 0x358 */ f32 fall_speed;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s32 weapon;
    /* 0x364 */ s32 weapon_time;
    /* 0x368 */ s32 unk_368;
    /* 0x36C */ s32 rider_lean_frames;
    /* 0x370 */ u8 pad_370[0x18];
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ f32 angle;
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 race_frames;
    /* 0x398 */ s32 bomb_delay;
    /* 0x39C */ struct Moby *first_racer; /* the winner */
    /* 0x3A0 */ struct Moby *next_racer; /* the one behind it at the finish */
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 look_target;
    /* 0x3B4 */ s32 look_time;
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s32 slide_voice; /* on the ground */
    /* 0x3C0 */ JointTurn head_turn;
    /* 0x440 */ Manipulator handlebar;
    /* 0x480 */ s32 scene_chunk_480;
    /* 0x484 */ s32 scene_chunk_484;
    /* 0x488 */ s32 request_key;
    /* 0x48C */ u8 pad_48C[0x8];
    /* 0x494 */ s32 marker_path;
    /* 0x498 */ s32 marker_segment;
    /* 0x49C */ s32 marker_x;
    /* 0x4A0 */ s32 marker_y;
    /* 0x4A4 */ f32 steer;
    /* 0x4A8 */ s32 marker_x_speed;
    /* 0x4AC */ s32 marker_y_speed;
    /* 0x4B0 */ s32 marker_turn_speed;
    /* 0x4B4 */ u8 pad_4B4[0x10];
    /* 0x4C4 */ struct Moby *bomb;
    /* 0x4C8 */ f32 bump_roll; /* it rolls to this side after a collision */
    /* 0x4CC */ u8 pad_4CC[0xC];
    /* 0x4D8 */ s32 has_shield;
    /* 0x4DC */ s32 unk_4DC;
    /* 0x4E0 */ MobyTrail trail;
    /* 0x630 */ u8 pad_630[0xC];
    /* 0x63C */ f32 turn_scale; /* while it has a bomb */
    /* 0x640 */ s32 has_boost_trail;
    /* 0x644 */ s32 unk_644;
    /* 0x648 */ s32 unk_648;
    /* 0x64C */ s32 push_frames;
    /* 0x650 */ s32 pad_boost_length;
    /* 0x654 */ s32 path_point;
    /* 0x658 */ f32 path_offset;
    /* 0x65C */ s32 path_timer;
    /* 0x660 */ f32 unk_660;
    /* 0x664 */ f32 unk_664;
    /* 0x668 */ f32 unk_668;
    /* 0x66C */ f32 unk_66C;
    /* 0x670 */ u8 pad_670[0x30];
    /* 0x6A0 */ f32 route_point[4]; /* on the route ahead; after a trick an offset */
    /* 0x6B0 */ u8 pad_6B0[0x10];
    /* 0x6C0 */ f32 vec_6C0[4];
    /* 0x6D0 */ void *path;
    /* 0x6D4 */ s32 unk_6D4;
    /* 0x6D8 */ f32 ahead;
    /* 0x6DC */ u8 pad_6DC[0x4];
    /* 0x6E0 */ s32 links_6E0[6];
    /* 0x6F8 */ s32 branches_6F8[4];
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ s32 wall_frames; /* against a wall */
    /* 0x710 */ s32 switch_timer;
    /* 0x714 */ s32 boost_voice;
    /* 0x718 */ s32 unk_718;
    /* 0x71C */ s32 push_is_added;
    /* 0x720 */ s32 is_drifting;
    /* 0x724 */ s32 has_crashed;
    /* 0x728 */ s32 combo;
    /* 0x72C */ u8 pad_72C[0x4];
    /* 0x730 */ Moby *owner;
    /* 0x734 */ struct Moby *leader;
    /* 0x738 */ s32 drift_frames;
    /* 0x73C */ s32 boost_slot;
    /* 0x740 */ f32 stick;
    /* 0x744 */ s32 is_grinding;
    /* 0x748 */ s32 water_voice;
    /* 0x74C */ s32 water_voice_2;
    /* 0x750 */ s32 stuck_frames;
    /* 0x754 */ s32 unk_754;
    /* 0x758 */ s32 turn_direction;
    /* 0x75C */ u8 pad_75C[0x4];
    /* 0x760 */ s32 music_track;
    /* 0x764 */ s32 glow_time;
    /* 0x768 */ s32 has_glow;
    /* 0x76C */ s32 is_wrong_way;
} HoverbikeRacerVars;

typedef char HoverbikeRacerVarsSizeCheck[(sizeof(HoverbikeRacerVars) == 0x770) ? 1 : -1];

#endif /* PVARS_HOVERBIKE_RACER_H */
