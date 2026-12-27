#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/keyed_object.h"
#include "game/audio.h"
#include "game/gameplay.h"

/* The resident word the hero's key is read from. */

/* the two resident slots keyed_object_create fills */
extern int g_charged_shot_moby_other __attribute__((sda));

extern int g_charged_shot_moby_player __attribute__((sda));

/* a plain small extern: $gp in a delay slot, absolute where it stays */
extern s32 g_hero_flag_a;

extern u8 *keyed_object_create(u8 *arg0, VecQuad *arg1);


/* the two handles the new object's sound slots get, one per key */
extern s32 g_charge_voice_player __attribute__((sda));

extern s32 g_charge_voice_other __attribute__((sda));

/* the object the alternate key aims at */
extern u8 *g_charged_shot_target_moby;

/* the facing and range limits of the alternate key's aim */
extern float g_keyed_object_dot_limit __attribute__((sda));

extern float g_keyed_object_dist_limit __attribute__((sda));


/* makes sure the word chosen by the key holds an object (creating and aiming it when it does
   not), then moves it to the given position */
void keyed_object_place(Moby *owner, VecQuad *position, s32 is_alternate) {
    s32 *slot = &g_charged_shot_moby_other;
    VecQuad local;
    VecQuad *pos = &local;
    VecQuad dir;
    VecQuad facing;
    Moby *obj;
    KeyedObjectVars *payload;
    u8 *found;
    u8 *target;
    Moby *hero;
    float dot;
    float dist;

    if (is_alternate != 0) {
        slot = &g_charged_shot_moby_player;
    }
    local = *position;
    if (*slot == 0) {
        keyed_object_create(owner, &local);
        if (is_alternate != 0) {
            g_charge_voice_player = snd_start_in_slot(0x14, 0, 0);
        } else {
            g_charge_voice_other = snd_start_in_slot(0x14, 0, 0);
        }
        found = (u8 *)*slot;
        if (found == 0) {
            return;
        }
        obj = found;
        payload = obj->pvars;
        if (obj->oclass != MOBY_CLASS_CHARGED_SHOT) {
            return;
        }
        if (g_hero_flag_a != 0) {
            target = g_charged_shot_target_moby;
            if (target == 0) {
                payload->unk_48 = 0;
            } else if ((hero = (u8 *)(u32)g_hero.moby) == 0) {
                payload->unk_48 = 0;
            } else {
                if (is_alternate != 0) {
                    *(u8 **)(&payload->target) = target;
                } else {
                    *(u8 **)(&payload->target) = (unsigned char *)hero;
                }
                if (is_alternate != 0) {
                    FastVecScale(&dir, *(u8 **)(&payload->target) + 0xE0, 4.0f);
                    FastVecAdd(&dir, &dir, *(u8 **)(&payload->target) + 0x10);
                } else {
                    qcopy(&dir, *(u8 **)(&payload->target) + 0x10);
                    arena_push_point_out(&dir, 2.2f);
                }
                FastVecSub(payload->direction, &dir, owner->position);
                vec_scale_to_length(payload->direction, payload->direction, 1.0f);
                qcopy(&facing, owner->rot_rows);
                vec_scale_to_length(&facing, &facing, 1.0f);
                dot = FastVecDot(payload->direction, &facing);
                if (is_alternate != 0) {
                    dist = fast_vec_dist(target + 0x10, g_hero.motion.pos);
                    if (dot < g_keyed_object_dot_limit) {
                        payload->target = 0;
                    } else if (g_keyed_object_dist_limit < dist) {
                        payload->target = 0;
                    } else {
                        payload->active = 1;
                    }
                } else {
                    payload->target = 0;
                }
                payload->unk_48 = 0;
            }
        }
        payload->is_alternate = is_alternate;
    }
    obj = (u8 *)*slot;
    *(VecQuad *)obj->position = *pos;
    payload = obj->pvars;
    payload->placed = 1;
}
