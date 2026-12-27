#ifndef PVARS_SAUR_BEAST_H
#define PVARS_SAUR_BEAST_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum SaurBeastBehavior {
    SAUR_BEAST_IS_CALM = 0,
    SAUR_BEAST_IS_ALERT = 1, /* until call_delay has run out */
    SAUR_BEAST_FIGHTS = 2,
    SAUR_BEAST_WAS_HIT = 3,
    SAUR_BEAST_SEES_GRIND = 4 /* the player rides a rail */
};

/* Moby.state */
enum SaurBeastState {
    SAUR_BEAST_STANDS = 1,
    SAUR_BEAST_STARTS_FIGHT = 2,
    SAUR_BEAST_ENDS_START = 3,
    SAUR_BEAST_FOLLOWS_START_PATH = 5,
    SAUR_BEAST_FOLLOWS_START_PATH_WITH_BEAM = 6,
    SAUR_BEAST_ENDS_PATH = 7,
    SAUR_BEAST_ROAMS = 11,
    SAUR_BEAST_STARTS_PATH = 12,
    SAUR_BEAST_FOLLOWS_RIDE_PATH = 13,
    SAUR_BEAST_NOTICES = 14,
    SAUR_BEAST_CHASES = 15,
    SAUR_BEAST_RECOVERS = 16,
    SAUR_BEAST_FOLLOWS_ENTER_PATH = 17,
    SAUR_BEAST_CHARGES_SHOT = 18,
    SAUR_BEAST_RUSHES = 19,
    SAUR_BEAST_POUNCES = 20,
    SAUR_BEAST_CLAWS = 21,
    SAUR_BEAST_SHOOTS = 22,
    SAUR_BEAST_PAUSES = 23,
    SAUR_BEAST_TURNS = 24,
    SAUR_BEAST_JUMPS_DOWN = 25, /* is removed when it is low enough */
    SAUR_BEAST_BACKS_OFF = 27
};

/*
 * Class 3335 (MOBY_CLASS_JOBIAN_SAUR_BEAST).
 * Its update: saur_beast_update.
 */
typedef struct SaurBeastVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 home[4];
    /* 0x120 */ f32 beam_width;
    /* 0x124 */ f32 beam_growth;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 glow_size;
    /* 0x130 */ f32 glow_frames;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ f32 end_size[4];
    /* 0x240 */ f32 beam_step[4];
    /* 0x250 */ f32 beam_velocity[4];
    /* 0x260 */ s32 far_zone;
    /* 0x264 */ s32 near_zone;
    /* 0x268 */ f32 pos_override;
    /* 0x26C */ f32 near_distance;
    /* 0x270 */ s16 call_delay;
    /* 0x272 */ s16 timer_272;
    /* 0x274 */ s16 attack_kind;
    /* 0x276 */ s16 was_hit;
    /* 0x278 */ struct Moby *zone_target;
    /* 0x27C */ struct Moby *target;
    /* 0x280 */ s32 frames_near;
    /* 0x284 */ f32 turn_velocity;
    /* 0x288 */ f32 beam_frames;
    /* 0x28C */ s32 timer;
    /* 0x290 */ f32 start_glow_size;
    /* 0x294 */ s32 enter_path;
    /* 0x298 */ f32 beam_length;
    /* 0x29C */ s32 start_path;
    /* 0x2A0 */ s32 roar_count;
    /* 0x2A4 */ s32 home_cuboid;
    /* 0x2A8 */ s32 is_guard;
    /* 0x2AC */ s32 area_path;
    /* 0x2B0 */ s32 light_slot;
    /* 0x2B4 */ f32 hit_damage;
    /* 0x2B8 */ f32 beam_damage;
    /* 0x2BC */ s32 linked_moby;
    /* 0x2C0 */ s32 is_beam_on;
    /* 0x2C4 */ s32 ride_path;
    /* 0x2C8 */ s32 has_attacked;
    /* 0x2CC */ u8 pad_2CC[0x84];
} SaurBeastVars;

typedef char SaurBeastVarsSizeCheck[(sizeof(SaurBeastVars) == 0x350) ? 1 : -1];

#endif /* PVARS_SAUR_BEAST_H */
