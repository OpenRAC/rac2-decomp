#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


/* The resident word the hero's key is read from. */

/* the two resident slots func_L22_003B8FE8 fills */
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

extern s32 snd_start_in_slot(s32, s32, s32);

extern void FastVecScale(void *, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float FastVecDot(void *, void *);

extern float fast_vec_dist(void *, void *);

extern void arena_push_point_out(void *, float);

/* makes sure the word chosen by the key holds an object (creating and aiming it when it does
   not), then moves it to the given position */
void keyed_object_place(Moby *owner, VecQuad *position, s32 is_alternate) {
    s32 *slot = &g_charged_shot_moby_other;
    VecQuad local;
    VecQuad *pos = &local;
    VecQuad dir;
    VecQuad facing;
    Moby *obj;
    u8 *payload;
    u8 *found;
    u8 *target;
    u8 *hero;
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
        if (obj->oclass != 0x5F3 /* moby class 1523 */) {
            return;
        }
        if (g_hero_flag_a != 0) {
            target = g_charged_shot_target_moby;
            if (target == 0) {
                *(s32 *)(payload + 0x48) = 0;
            } else if ((hero = (u8 *)(u32)g_hero.moby) == 0) {
                *(s32 *)(payload + 0x48) = 0;
            } else {
                if (is_alternate != 0) {
                    *(u8 **)(payload + 0x44) = target;
                } else {
                    *(u8 **)(payload + 0x44) = hero;
                }
                if (is_alternate != 0) {
                    FastVecScale(&dir, *(u8 **)(payload + 0x44) + 0xE0, 4.0f);
                    FastVecAdd(&dir, &dir, *(u8 **)(payload + 0x44) + 0x10);
                } else {
                    qcopy(&dir, *(u8 **)(payload + 0x44) + 0x10);
                    arena_push_point_out(&dir, 2.2f);
                }
                FastVecSub(payload + 0x50, &dir, owner->position);
                vec_scale_to_length(payload + 0x50, payload + 0x50, 1.0f);
                qcopy(&facing, owner->rot_rows);
                vec_scale_to_length(&facing, &facing, 1.0f);
                dot = FastVecDot(payload + 0x50, &facing);
                if (is_alternate != 0) {
                    dist = fast_vec_dist(target + 0x10, g_hero.motion.pos);
                    if (dot < g_keyed_object_dot_limit) {
                        *(s32 *)(payload + 0x44) = 0;
                    } else if (g_keyed_object_dist_limit < dist) {
                        *(s32 *)(payload + 0x44) = 0;
                    } else {
                        *(s16 *)(payload + 0x42) = 1;
                    }
                } else {
                    *(s32 *)(payload + 0x44) = 0;
                }
                *(s32 *)(payload + 0x48) = 0;
            }
        }
        *(s16 *)(payload + 0x40) = is_alternate;
    }
    obj = (u8 *)*slot;
    *(VecQuad *)obj->position = *pos;
    payload = obj->pvars;
    *(s16 *)(payload + 0x2E) = 1;
}
