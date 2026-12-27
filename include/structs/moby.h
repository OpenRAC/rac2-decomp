#ifndef STRUCTS_MOBY_H
#define STRUCTS_MOBY_H

#include "common.h"

struct VoiceDefinition;

struct Manipulator;

/*
 * The moby, the game's object record: 0x100 bytes. Names are rac1-decomp's (include/structs/moby.h,
 * GPL-3.0). The offsets are RAC2's own, from moby_init_instance, update_moby_animation_state and
 * CreateMoby; many differ from RAC1 (docs/research/shared-with-rac1.md). A field that no RAC2
 * function has confirmed keeps its offset as its name.
 */
/* A frame of an animation, as far as C code reads it. The rotations of the joints come after it. RAC1's names. */
typedef struct AnimFrame {
    /* 0x00 */ f32 rate; /* Moby.blend_rate from here to the next frame */
    /* 0x04 */ s16 number; /* its place in the sequence, in sixteenths of a frame */
} AnimFrame;

/* An animation of a class. RAC1's names. */
typedef struct AnimSeq {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 nframes;
    /* 0x11 */ u8 loop_sound; /* 255: none */
    /* 0x12 */ u8 trigger_count;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ s32 triggers; /* an offset until the class is registered */
    /* 0x18 */ s32 pad_18;
    /* 0x1C */ AnimFrame *frames[1];
} AnimSeq;

/*
 * What the mobys of one class share: its model, its animations and what a new moby starts with. rac1-decomp's names;
 * the offsets are those that RAC2's code reads.
 */
typedef struct MobyClass {
    /* 0x00 */ void *pieces; /* of the near model, then those of the far one */
    /* 0x04 */ u8 near_count; /* pieces of the model from near by */
    /* 0x05 */ u8 far_count;
    /* 0x06 */ u8 metal_part_count;
    /* 0x07 */ u8 pad_07;
    /* 0x08 */ u8 joint_count;
    /* 0x09 */ u8 far_joint_count;
    /* 0x0A */ u8 pad_0A[2];
    /* 0x0C */ u8 seq_count;
    /* 0x0D */ u8 sound_count;
    /* 0x0E */ u8 lod_dist;
    /* 0x0F */ u8 has_shadow;
    /* 0x10 */ u32 collision; /* goes to Moby.collision */
    /* 0x14 */ u8 pad_14[8];
    /* 0x1C */ void *retarget_table;
    /* 0x20 */ void *gifs;
    /* 0x24 */ f32 scale; /* goes to Moby.scale */
    /* 0x28 */ struct VoiceDefinition *sounds;
    /* 0x2C */ void **callbacks;
    /* 0x30 */ f32 bsphere[4]; /* in 1/1024 units (assumed) */
    /* 0x40 */ s32 glow_color;
    /* 0x44 */ u16 flags; /* goes to Moby.flags */
    /* 0x46 */ s16 type; /* MOBY_TYPE_* */
    /* 0x48 */ AnimSeq *seqs[1]; /* animations, by Moby.seq */
} MobyClass;

#define MOBY_TYPE_CREATURE 5 /* MobyClass.type of what lives and fights */
#define MOBY_TYPE_WATER 18 /* the Thermanator can freeze it (WaterControl) */

typedef struct Moby {
    /* 0x00 */ f32 bsphere[4];
    /* 0x10 */ f32 position[4];
    /* 0x20 */ u8 state; /* from MOBY_GONE on it is not there; 0xFF ends the list */
    /* 0x21 */ u8 group; /* 0xFF: none */
    /* 0x22 */ u8 class_slot;
    /* 0x23 */ u8 alpha; /* 0x80 by default */
    /* 0x24 */ MobyClass *pclass;
    /* 0x28 */ struct Moby *next; /* the next one of its class or group */
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 update_dist; /* how far away it is updated, 0xFF: always (rac1-decomp's meaning, assumed) */
    /* 0x31 */ u8 in_view; /* (assumed) */
    /* 0x32 */ s16 draw_dist; /* how far away it is drawn (rac1-decomp's meaning, assumed) */
    /* 0x34 */ u16 flags;
    /* 0x36 */ u16 occlusion;
    /* 0x38 */ u64 light;
    /* 0x40 */ u8 frame;
    /* 0x41 */ u8 next_frame;
    /* 0x42 */ u8 seq; /* 0xFF: a kept pose */
    /* 0x43 */ u8 next_seq;
    /* 0x44 */ f32 anim_time; /* 0 to 1: how far it is from frame to next_frame (assumed) */
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ f32 blend_rate;
    /* 0x50 */ void *anim_slots; /* animations of some joints over its own (rac1-decomp's meaning, assumed) */
    /* 0x54 */ struct Manipulator *manips; /* joints that its code turns (rac1-decomp's meaning, assumed) */
    /* 0x58 */ void *cur_frame_data;
    /* 0x5C */ void *next_frame_data;
    /* 0x60 */ u8 anim_flags; /* MOBY_ANIM_ENDED */
    /* 0x61 */ u8 bounds_frame;
    /* 0x62 */ u8 lod_dist;
    /* 0x63 */ u8 metal_dist;
    /* 0x64 */ void (*update)(struct Moby *moby);
    /* 0x68 */ void *pvars; /* the class's own data, 128 bytes for a spawned moby */
    /* 0x6C */ u8 loop_sound; /* 0xFF: none */
    /* 0x6D */ u8 sound_slot; /* 0xFF: none */
    /* 0x6E */ u8 anim_trigger_count;
    /* 0x6F */ u8 shadow_range;
    /* 0x70 */ f32 height_min; /* its shadow falls between these two heights */
    /* 0x74 */ f32 height_max;
    /* 0x78 */ s32 glow_color;
    /* 0x7C */ u16 parts_left; /* a bit for each part that has not broken off (assumed) */
    /* 0x7E */ u8 unk_7E;
    /* 0x7F */ u8 death_count; /* SetDeathBits adds one; 0 for a new child and for an enemy that is put back to its start */
    /* 0x80 */ u8 unk_80[0x14];
    /* 0x94 */ u8 prev_state;
    /* 0x95 */ u8 behavior; /* set with the state by moby_set_state */
    /* 0x96 */ u16 state_time; /* frames in this state */
    /* 0x98 */ u32 collision;
    /* 0x9C */ s32 ray_collision; /* rays meet it while this is not negative (rac3-decomp's meaning, assumed) */
    /* 0xA0 */ u32 free_until; /* of a deleted moby: the frame from which its slot is used again */
    /* 0xA4 */ u8 grid_bounds[4];
    /* 0xA8 */ u8 hit_slot; /* 0xFF: none */
    /* 0xA9 */ u8 blend_from_seq; /* the sequence that it leaves (assumed) */
    /* 0xAA */ s16 oclass; /* MOBY_CLASS_* */
    /* 0xAC */ s32 pose_key;
    /* 0xB0 */ u8 mission; /* its place in g_saved_mission_flags, 0xFF: none */
    /* 0xB1 */ u8 bolt_source; /* (rac1-decomp's meaning, assumed) */
    /* 0xB2 */ s16 uid; /* its id in the level (record_find_by_id); part_draw_glow_quads reads a flicker here */
    /* 0xB4 */ s16 bolts; /* how many bolts it drops; a spawner shares its own with what it spawns */
    /* 0xB6 */ s16 full_bolts; /* how many it was placed with (rac1-decomp's meaning, assumed) */
    /* 0xB8 */ struct Moby *parent; /* (assumed) */
    /* 0xBC */ u8 command; /* others tell the moby something with it (rac1-decomp); most classes use it as their own step or flag */
    /* 0xBD */ u8 shadow_light;
    /* 0xBE */ u8 state_flags; /* MOBY_STATE_STARTED ... */
    /* 0xBF */ u8 unk_BF;
    /* 0xC0 */ f32 rot_rows[3][4]; /* the matrix made from rot */
    /* 0xF0 */ f32 rot[4]; /* roll, pitch, yaw in radians */
} Moby;

/* Compiles only while the record is 0x100 bytes. */
typedef char MobySizeCheck[(sizeof(Moby) == 0x100) ? 1 : -1];

/* The moby with this number in the moby pool. The game adds the index first, so pool[index] is other code. */
#define MOBY_AT(pool, index) ((Moby *)(((index) << 8) + (s32)(pool)))

/* Moby.state from here on: the moby is not there. */
#define MOBY_GONE 0x80
#define MOBY_DELETED 0xFD /* placed by the level: its slot is never used again (DeleteMoby) */
#define MOBY_FREE 0xFE /* CreateMoby may use the slot again */

#define MOBY_NO_HIT 0xFF /* Moby.hit_slot when nothing hit it */
#define MOBY_NO_GROUP 0xFF /* Moby.group when it is in no group */
/* Moby.state_flags. moby_set_state clears the first two, and moby_enters_state and
 * moby_enters_behavior set them again when they return 1. */
#define MOBY_STATE_STARTED 1
#define MOBY_BEHAVIOR_STARTED 2
#define MOBY_SWITCHED_ON 4 /* moby_switch, moby_is_switched_on */

#define MISSION_NONE 0xFF /* Moby.mission when it belongs to none */
#define MOBY_ANIM_NEW_FRAME 1 /* Moby.anim_flags: it came to a new frame (assumed) */
#define MOBY_ANIM_ENDED 2 /* Moby.anim_flags: the animation is over (assumed) */

/* Moby.flags. Those marked (rac1) have rac1-decomp's meaning, which is assumed here. */
#define MOBY_HIDDEN 1 /* not drawn */
#define MOBY_NO_UPDATE 2 /* (rac1) */
#define MOBY_NO_BOUNDS 4 /* its matrix and bounds are not worked out again each frame (rac1) */
#define MOBY_SEE_THROUGH 8 /* what is thin is drawn too (rac1) */
#define MOBY_GLOWS 0x10 /* glow_color */
#define MOBY_HAS_BLOCKS 0x20 /* pvars starts with a MobyBlocks (structs/moby_blocks.h) */
#define MOBY_NO_ANIM 0x40 /* its animation does not go on (rac1) */
#define MOBY_HIDDEN_BY_SCENE 0x80 /* not drawn while a scene plays (rac1) */
#define MOBY_OWN_MATRIX 0x100 /* its code sets rot_rows; rot is not used */
#define MOBY_BLENDS_ADD 0x200 /* its colour is added to what is behind it (rac1) */
#define MOBY_HAS_SHADOW 0x400 /* (rac1) */
#define MOBY_IS_TARGET 0x1000 /* weapons can aim at it (rac1) */
#define MOBY_TAKES_HITS 0x4000 /* a collision query with a HitInfo gives it the hit (rac1) */
#define MOBY_MIRRORED 0x8000 /* the y axis of its model points the other way (rac1) */

/* Makes a moby of a class (MOBY_CLASS_*), or returns 0 when no slot is free. */
extern Moby *CreateMoby(int oclass);
extern void moby_transform_joint_to_world(void *moby, int joint, void *out);

#endif /* STRUCTS_MOBY_H */
