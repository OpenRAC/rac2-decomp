#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct RecordView {
    char pad0[4];
    short s4;
    char pad6[0x11];
    u8 b17;
    u8 *p18;
    short s1C;
} RecordView;
typedef struct SourceView {
    char pad0[0x20];
    u8 *p20;
    int f24;
    u8 b28;
    float f2C;
} SourceView;
extern u8 moby_get_kind_slot(u8 *);

/* Tracks which target the player is aiming at and returns an updated strength value, with a short delay before switching (PAL). */
f32 moby_update_aim_target_strength_pal(s32 id, SourceView *src) {
    TargetInfo *aim = moby_get_target_info(id);
    f32 strength = 0.0f;
    if (aim != 0) {
        u8 *old_target = (u8 *)aim->attacker;
        if (old_target != 0) {
            u8 old_kind = old_target[0x20];
            if (old_kind != 0xFE) {
                if (old_kind == 0xFD) {
                    aim->attack_time = 0;
                    aim->attacker = 0;
                }
            } else {
                aim->attack_time = 0;
                aim->attacker = 0;
            }
        }
        {
            short timer = aim->attack_time;
            if (timer != 0) {
                aim->attack_time = (unsigned short)aim->attack_time + 1;
                if (timer >= 0x65) {
                    aim->attacker = 0;
                    aim->attack_time = 0;
                }
            }
        }
        if (src != 0) {
            u8 *new_target = src->p20;
            strength = src->f2C;
            if (new_target != 0) {
                if ((u8 *)aim->attacker != new_target) {
                    aim->attacker = new_target;
                    aim->hit_kind = moby_get_kind_slot(src->p20);
                    aim->attack_time = 1;
                } else {
                    if (src->b28 == 9) {
                        if (aim->attack_time < 0x32) strength = 0.0f;
                        else aim->attack_time = 1;
                    } else {
                        if (aim->attack_time < 8) strength = 0.0f;
                        aim->attack_time = 1;
                    }
                }
            }
            if ((f32)aim->max_health <= 1.0f && strength > 0.0f && strength < 1.0f) strength = 1.0f;
            if (src->f24 & 0x100000) {
                HitReaction *other_state = moby_get_hit_reaction(id);
                if (other_state != 0) other_state->burns = 1;
            } else {
                HitReaction *other_state = moby_get_hit_reaction(id);
                if (other_state != 0) other_state->burns = 0;
            }
        }
    }
    return strength;
}
