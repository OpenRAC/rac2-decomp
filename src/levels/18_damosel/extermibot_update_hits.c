#include "common.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"

/* Built with -frac2-hazard-labels (config/cflags.txt). The second `t20 <= 0.0f` test reuses
   the compare its other path already made, so a forward branch reaches the join label
   between that c.le.s and its bc1fl. Retail keeps the label on the hazard nop the assembler
   inserts there; GNU as without the switch moves it behind the nop, and the bc1f at +0xE4
   lands one word late (docs/build/compiler-notes.md, labels in front of the hazard nop). */


extern u16 *g_condition_target_lists[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern s32 g_max_l18_group_index[] __attribute__((sda));

extern void moby_set_state(u8 *arg0, s32 arg1, s32 arg2);
extern u8 *moby_get_hit(u8 *, s32, s32);
extern s32 moby_apply_damage_to_object(u8 *, u8 *, s32);
extern void SetDeathBits(u8 *, s32, s32);
extern s32 math_random_int_below(s32);
extern int part_spawn_damage_debris(u8 *, u8 *, u8 *);
extern void func_002A0F48(u8 *);
extern void anim_start_blended(u8 *, s32, s32, s32);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
extern void set_moby_color(u8 *, s32, s32, s32);
extern s32 weapon_select_aim_target(u8 *, s32, s32, s32, float, float);
extern void extermibot_destroy_piece_and_parts(u8 *);
extern void extermibot_release_all_group_pieces(u8 *);
extern void extermibot_set_anim_on_parts(u8 *, s32, s32, s32);
extern s32 extermibot_is_in_attack_state(u8 *);

/* Handles hits on an Extermibot: its damage reactions, its death, the extra part it spawns, and keeping its attached parts sized and placed. */
void extermibot_update_hits(Moby *object)
{
    ExtermibotVars *state = object->pvars;
    u8 *hit;
    u8 *otherMoby;
    u16 *idList;
    u8 savedAnim;
    s32 red;
    s32 green;
    s32 blue;
    float health;

    hit = moby_get_hit(object, 0x10000, 1);
    if (hit != 0) {
        if (*(u8 **)(hit + 0x20) != 0) {
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == MOBY_CLASS_EXTERMIBOT_LEGS || *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0xF9E /* moby class 3998 */)
                *(s32 *)(hit + 0x2C) = 0;
        }
        if ((u8)(object->state - 1) < 2)
            *(s32 *)(hit + 0x2C) = 0;
    }
    savedAnim = object->prev_state;
    if (moby_apply_damage_to_object(object, &state->reaction.fade.timer, 0)) {
        if (object->prev_state == 0xD || object->prev_state == 9 || object->prev_state == 0xA || object->prev_state == 0xB ||
            object->prev_state == 0xC || object->prev_state == 5)
            object->prev_state = savedAnim;
        health = state->info.health;
        if ((void *)state->target_7C0 == 0) {
            if (health <= 0.0f) {
                SetDeathBits(object, 0, 3);
                extermibot_destroy_piece_and_parts(object);
                return;
            }
        }
        if (health <= 0.0f && math_random_int_below(7) == 0) {
            state->info.health = 8.0f;
            object->collision = object->pclass->collision;
            moby_set_state(object, 0xE, -1);
            state->reaction.flags = 0;
            state->reaction.phase = 0;
        } else {
            extermibot_set_anim_on_parts(object, object->next_seq, 0, 3);
        }
        extermibot_release_all_group_pieces(object);
    }
    object->hit_slot = MOBY_NO_HIT;
    if ((void *)state->move.ground_moby != 0 && *(s16 *)(((u8 *)(void *)state->move.ground_moby) + 0xAA) == 0xF59 /* moby class 3929 */) {
        SetDeathBits(object, 0, 3);
        extermibot_destroy_piece_and_parts(object);
    }
    if ((void *)state->target_7C0 != 0) {
        part_spawn_damage_debris((void *)state->target_7C0, *(u8 **)(((u8 *)(void *)state->target_7C0) + 0x68) + 0x20, &state->info.health);
        if (!(*(u16 *)(((u8 *)(void *)state->target_7C0) + 0x7C) & 2) && (void *)state->child_7C4 == 0) {
            Moby *newPart = CreateMoby(0xF0C /* moby class 3852 */);
            state->child_7C4 = newPart;
            if (newPart != 0) {
                newPart->update_dist = object->update_dist;
                *(u16 *)(((u8 *)(void *)state->child_7C4) + 0x32) = (u16)object->draw_dist;
                *(long *)(((u8 *)(void *)state->child_7C4) + 0x38) = object->light;
                func_002A0F48((void *)state->child_7C4);
                *(s32 *)(((u8 *)(void *)state->child_7C4) + 0x98) = 0;
                if ((((u8 *)(void *)state->child_7C4))[0x43] != 0x14)
                    anim_start_blended((void *)state->child_7C4, 0x14, 0, 3);
                *(u16 *)(((u8 *)(void *)state->child_7C4) + 0x34) |= 6;
                *(u16 *)(((u8 *)(void *)state->child_7C4) + 0x34) |= object->flags & MOBY_MIRRORED;
                *(float *)(((u8 *)(void *)state->child_7C4) + 0x2C) =
                    *(float *)(*(u8 **)(((u8 *)(void *)state->child_7C4) + 0x24) + 0x24) * state->unk_7E8;
            } else {
                extermibot_destroy_piece_and_parts(object);
            }
        }
        if ((void *)state->target_7C0 != 0) {
            get_moby_color(object, &red, &green, &blue);
            set_moby_color((void *)state->target_7C0, red, green, blue);
        }
    }
    if ((void *)state->child_7C4 != 0) {
        get_moby_color(object, &red, &green, &blue);
        set_moby_color((void *)state->child_7C4, red, green, blue);
    }
    if (state->unk_7F4 != -1) {
        state->unk_7F6 = 0;
        for (idList = g_condition_target_lists[object->group];
             object->group != MOBY_NO_GROUP && object->group <= g_max_l18_group_index[0] && idList != 0 &&
             ((idList != 0 && (s16)idList[-1] >= 0) || idList == g_condition_target_lists[object->group]);
             idList++) {
            otherMoby = g_moby_l18_table[0] + ((*idList & 0x7FFF) << 8);
            if (otherMoby == 0)
                break;
            if (extermibot_is_in_attack_state(otherMoby))
                state->unk_7F6 = state->unk_7F6 + 1;
        }
    } else {
        state->unk_7F6 = (u16)state->unk_7F4;
    }
    if (object->position[2] < 90.0f ||
        (state->unk_800 != -1.0f && object->position[2] < state->unk_800))
        extermibot_destroy_piece_and_parts(object);
    if (state->info.morph == 2)
        extermibot_destroy_piece_and_parts(object);
    if (state->info.health <= 0.0f) {
        if (object->state != 0xD)
            extermibot_destroy_piece_and_parts(object);
    }
    state->unk_79C =
        weapon_select_aim_target(object, state->unk_790, 0, 0, state->range, 0.0f);
    if (object->state < 4) {
        if (object->state != 3)
            return;
        if (object->unk_BC == 0)
            return;
    }
    if (state->unk_7E8 < 1.5f) {
        state->unk_7E8 = state->unk_7E8 + 0.01f;
        object->scale = object->pclass->scale * state->unk_7E8;
        if ((void *)state->target_7C0 != 0)
            *(float *)(((u8 *)(void *)state->target_7C0) + 0x2C) =
                *(float *)(*(u8 **)(((u8 *)(void *)state->target_7C0) + 0x24) + 0x24) * state->unk_7E8;
        if ((void *)state->child_7C4 != 0)
            *(float *)(((u8 *)(void *)state->child_7C4) + 0x2C) =
                *(float *)(*(u8 **)(((u8 *)(void *)state->child_7C4) + 0x24) + 0x24) * state->unk_7E8;
        if ((void *)state->child_7C8 != 0)
            *(float *)(((u8 *)(void *)state->child_7C8) + 0x2C) =
                *(float *)(*(u8 **)(((u8 *)(void *)state->child_7C8) + 0x24) + 0x24) * state->unk_7E8;
    }
}
