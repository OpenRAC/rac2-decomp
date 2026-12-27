#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "game/moby.h"
#include "game/math.h"

typedef struct SourceView {
    char pad0[0x20];
    u8 *p20;
    int f24;
    u8 b28;
    float f2C;
} SourceView;

/* Tracks which target the player is aiming at and returns an updated strength value, with a short delay before switching (PAL). */
f32 moby_update_aim_target_strength_pal(s32 id, SourceView *src) {
    TargetInfo *rec = moby_get_target_info(id);
    f32 result = 0.0f;
    if (rec != 0) {
        Moby *target = rec->attacker;
        if (target != 0) {
            u8 targetState = target->state;
            if (targetState != 0xFE) {
                if (targetState == 0xFD) {
                    rec->attack_time = 0;
                    rec->attacker = 0;
                }
            } else {
                rec->attack_time = 0;
                rec->attacker = 0;
            }
        }
        {
            short timer = rec->attack_time;
            if (timer != 0) {
                rec->attack_time = (unsigned short)rec->attack_time + 1;
                if (timer >= 0x65) {
                    rec->attacker = 0;
                    rec->attack_time = 0;
                }
            }
        }
        if (src != 0) {
            u8 *newTarget = src->p20;
            result = src->f2C;
            if (newTarget != 0) {
                if ((u8 *)rec->attacker != newTarget) {
                    rec->attacker = newTarget;
                    rec->hit_kind = moby_get_kind_slot(src->p20);
                    rec->attack_time = 1;
                } else {
                    if (src->b28 == 9) {
                        if (rec->attack_time < 0x32) result = 0.0f;
                        else rec->attack_time = 1;
                    } else {
                        if (rec->attack_time < 8) result = 0.0f;
                        rec->attack_time = 1;
                    }
                }
            }
            if ((f32)rec->max_health <= 1.0f && result > 0.0f && result < 1.0f) result = 1.0f;
            if (src->f24 & 0x100000) {
                HitReaction *slot = moby_get_hit_reaction(id);
                if (slot != 0) slot->burns = 1;
            } else {
                HitReaction *slot = moby_get_hit_reaction(id);
                if (slot != 0) slot->burns = 0;
            }
        }
    }
    return result;
}
