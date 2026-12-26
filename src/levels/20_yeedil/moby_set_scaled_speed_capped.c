#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/electric_orb.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobySet2Vars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 scaled_speed;
} YeedilMobySet2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilEnemyVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
} YeedilEnemyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CollectableVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 next_state;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 cuboid_index;
    /* 0x2C */ s32 group_id;
} CollectableVars;

/* This unit is built with -G8: every body here reaches a global through $gp.
   The markers below are the functions of L20_0039C448.c whose retail bodies access
   data through $gp; they are written in this file, which the build compiles with -G8. */


/* 0x1AEFF0 + 0x39F0 : this symbol is written through $gp (gas emits the
 * gp-relative form because the store sits in the bc1f delay slot), so the
 * file has to be compiled with -G8 and the symbol marked sda. */
extern float g_hero_timer_trigger_a __attribute__((sda));

/* 0x1AEFF0 + 0x39F0 again, under a second name: gcc must not see the two
 * stores as one dead store, and gas expands this one to lui $at / swc1. */
extern float D_L20_001B29E0_1;

/* Scales a speed value by 1.2 and caps a stored scale at 1.0 when it gets higher. */
void moby_set_scaled_speed_capped(Moby *moby) {
    YeedilMobySet2Vars *state = moby->pvars;
    float scaledSpeed = state->scaled_speed * 1.2f;

    g_hero_timer_trigger_a = scaledSpeed;
    if (scaledSpeed > 1.0f) {
        D_L20_001B29E0_1 = 1.0f;
    }
}

/* func_L20_0039D680 is defined in L20_0039D680-g8.c (it reads D_L20_001B2FB8 through $gp, which func_L20_0039E890 here reads absolutely). */

/* func_L20_0039E368 dispatches through the level's own jump table
   jtbl_002B4CA0 and reads D_L20_001AED04 and D_L20_001AED08 through
   $gp. The early exit has its own copy of case 5's tail, which
   cross-jumping merges after scheduling; with one shared label instead,
   the argument moves of case 5's func_0032DA58 call come out in another
   order. */
extern void moby_set_state(char *, int, int);
extern void object_life_timer_update(char *);
extern void trooper_aim_at_target(char *);
extern s32 flag_set_first_pending(char *);
extern void anim_start_blended(char *, s32, s32, s32);
extern void moby_transform_joint_point(char *, s32, char *);
extern void vec_scale_to_length(char *, char *, float);
extern char *projectile_l09_spawn(char *, char *, char *, s32, s32, float, float, float, float);
extern void FastVecSub(char *, void *, char *);
extern char *part_spawn_blast_effect_moby(char *, char *, char *, float);
extern void SetDeathBits(char *, s32, s32);
extern void DeleteMoby(char *);

extern int g_hero_vehicle_mode;
extern int g_level_l20_progress_stage __attribute__((nosda));
extern int g_frame_l20_counter;
extern void *g_camera_l20_position[];
extern float g_yeedil_enemy_speed __attribute__((sda));
extern float g_yeedil_enemy_scale __attribute__((sda));

/* Runs the per-frame states of this enemy: it picks its animation by state, spreads a trail effect while it walks, and removes itself when it dies. */
void yeedil_enemy_update(Moby *moby)
{
    char bufA[0x10];
    char bufB[0x40];
    char bufC[0x10];
    YeedilEnemyVars *state;

    state = moby->pvars;
    object_life_timer_update(moby);
    if (g_hero_vehicle_mode == 2 && g_level_l20_progress_stage >= 5) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 2:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 0)
            anim_start_blended(moby, 0, 0, 0xA);
        if (moby->in_view != 0 && moby->state_time >= 0xB5)
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 1)
            anim_start_blended(moby, 1, 0, 0xF);
        if ((g_frame_l20_counter & 0xF) == (((int)moby >> 8) & 0xF)) {
            moby_transform_joint_to_world(moby, 2, bufA);
            moby_transform_joint_point(moby, 2, bufB);
            vec_scale_to_length(bufC, bufB, g_yeedil_enemy_speed * 0.016666668f);
            projectile_l09_spawn(bufA, moby, bufC, 1, 1, (float)state->unk_34,
                              g_yeedil_enemy_scale, 1.0f, 1.0f);
        }
        if (moby->in_view == 0 || moby->state_time >= 0xB5)
            moby_set_state(moby, 2, -1);
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0 && moby->next_seq != 2)
            anim_start_blended(moby, 2, 0, 0xA);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, 2, -1);
        break;
    case 5:
        FastVecSub(bufA, g_camera_l20_position, moby->position);
        vec_scale_to_length(bufA, bufA, 1.0f);
        part_spawn_blast_effect_moby(moby, moby->position, bufA, 0.0f);
        SetDeathBits(moby, 0, 3);
        DeleteMoby(moby);
        return;
    default:
        break;
    case 1:
        return;
    }
    trooper_aim_at_target(moby);
}

extern char *g_group_l20_id_lists[];

extern int g_group_count;

extern char *g_group_l20_member_table;

extern char *g_linked_moby_table __attribute__((sda));

extern void func_0032F5B0(void *, int, int);

/* Wakes every object of a group that is waiting in state 1 and starts it moving, and can store a new amount for it. */
void group_activate_waiting_members(int group, float amount) {
    char *idList = g_group_l20_id_lists[group];
    int groupByte = group & 0xFF;
    float amountCopy = amount;

    if (groupByte == 0xFF) {
        goto end;
    }
    if (g_group_count < group) {
        goto end;
    }
    if (idList == 0) {
        goto end;
    }
    for (;;) {
        Moby *member = (char *)g_group_l20_member_table + ((*(u16 *)idList & 0x7FFF) << 8);

        if (member == 0) {
            goto end;
        }
        if (member->state == 1) {
            u16 flags = member->flags;
            char *parentRec = member->pclass;

            flags = (u16)((flags & 0xFFBE) | 0x1000);
            member->flags = flags;
            member->collision = *(int *)(parentRec + 0x10);
            func_0032F5B0(member, 2, -1);
            if (0.0f < amountCopy) {
                char *memberVars = member->pvars;

                *(f32 *)((char *)g_linked_moby_table + 0x38 + (*(int *)(memberVars + 0x84) << 7)) = amountCopy;
            }
        }
        idList += 2;
        if ((group & 0xFF) == 0xFF) {
            goto end;
        }
        if (g_group_count < group) {
            goto end;
        }
        if (idList == 0) {
            return;
        }
        if (*(s16 *)(idList - 2) >= 0) {
            continue;
        }
        if (idList == g_group_l20_id_lists[group]) {
            continue;
        }
        break;
    }
end:
    return;
}

/* func_L20_0039E9F8 is defined in L20_0039E9F8-g8.c (it reaches D_L20_001B308C by absolute address and needs -mno-split-addresses). */

/* func_L20_0039ED78 reads D_L20_001AEDA8 and D_L20_001AED90 through
   $gp. Each branch makes its own func_00283D38 call; cross-jumping
   merges the two identical call tails, which puts the 0.5f add in the
   jal delay slot as in the retail. */
extern int fast_dec_word_timer(void *);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(float, int, int);
extern float IntToFloat(int);
extern void gfx_add_draw_callback_first(void *, void *);
extern void electric_orb_draw(char *);

extern int g_electric_orb_spin_rate __attribute__((sda));
extern int g_electric_orb_color_a __attribute__((sda));
extern int g_electric_orb_color_b;
extern int g_electric_orb_color_c;
extern int g_electric_orb_color_d;

/* Makes a glowing orb pulse: it spins the angle, blends two colours with a wave and fades the colour, then queues the orb to be drawn. */
void electric_orb_update(Moby *moby) {
    ElectricOrbVars *state = moby->pvars;

    if (fast_dec_word_timer(state) != 0) {
        DeleteMoby(moby);
    } else {
        f32 angle = state->angle;
        f32 newAngle, wave;
        int blendColour, mixedColour, rgbPart, alphaPart;

        if (state->unk_0C != 0) {
            newAngle = FastAddRotations(angle, (f32)g_electric_orb_spin_rate * 0.0002908882452f);
            state->angle = newAngle;
            wave = FastSin(newAngle);
            blendColour = FastTweenColor(wave * 0.5f + 0.5f, g_electric_orb_color_a, g_electric_orb_color_b);
        } else {
            newAngle = FastAddRotations(angle, (f32)g_electric_orb_spin_rate * 0.0002908882452f);
            state->angle = newAngle;
            wave = FastSin(newAngle);
            blendColour = FastTweenColor(wave * wave * 0.5f + 0.5f, g_electric_orb_color_c, g_electric_orb_color_d);
        }
        mixedColour = FastTweenColor(0.15f, state->unk_10 | state->unk_04, blendColour);
        rgbPart = mixedColour & 0xFFFFFF;
        alphaPart = mixedColour & 0xFF000000;
        state->unk_10 = alphaPart;
        state->unk_04 = rgbPart;
        state->unk_14 = IntToFloat(alphaPart >> 24) * 0.00390625f;
        gfx_add_draw_callback_first(electric_orb_draw, moby);
    }
}

/* func_L20_003A0320 is in L20_003A0320-g8.c, where its independent
   address materializations use -mno-split-addresses. */

/* func_L20_003BFEB8: the tail is the moby collection record of func_L01_003D8AD0 (RAC1's
   helga_update tail): the current table's collected[] entry is always written, the
   checkpoint's when the mission byte is 0xFF, or its group bit is clear in D_L20_001B2DE0
   and set in the level's D_0019B2E8 row. */

extern int moby_count_group_not_in_state(int, int);
extern int IsPointInCuboid(void *, int);
extern void moby_set_group_enabled(int, int);

extern u8 g_moby_group_flags[] __attribute__((nosda));
extern u8 g_collectable_group_flags[] __attribute__((nosda));
extern struct { u8 header[0x464]; u8 collected[0]; } g_collected_l20_flags;
extern struct { u8 header[0x464]; u8 collected[0]; } g_collected_l20_flags_2;
extern s32 g_current_map_index __attribute__((sda));

/* Once its conditions are met, marks this collectable as picked up in the level save tables and then removes it or moves it to its next state. */
void collectable_update(Moby *moby) {
    CollectableVars *state = moby->pvars;
    s32 *slot = (s32 *)state;
    s32 count;
    s32 nextState;
    Hero *hero;

    for (count = 0; count < 8; count++) {
        if (*slot != -1) {
            if (moby_count_group_not_in_state(*slot, -1) != 0) {
                return;
            }
            slot++;
        }
    }
    hero = &g_hero;
    if (hero->state.current == HERO_STATE_RIDE) {
        return;
    }
    if (state->cuboid_index != -1 && IsPointInCuboid(&hero->motion, state->cuboid_index) == 0) {
        return;
    }
    if (state->unk_24 != -1) {
        moby->unk_BC = *(u8 *)&state->unk_24;
    }
    nextState = state->next_state;
    if (nextState == 0xFF) {
        u8 group;

        g_collected_l20_flags.collected[moby->uid] = moby->mission + 2;
        if (moby->mission == MISSION_NONE) {
            goto record;
        }
        group = moby->mission;
        if (!(g_collectable_group_flags[group] & 0x80) && (g_moby_group_flags[group + (g_current_map_index << 4)] & 0x80)) {
        record:
            g_collected_l20_flags_2.collected[moby->uid] = moby->mission + 2;
        }
        DeleteMoby(moby);
        return;
    }
    if (nextState != -1) {
        moby->state = *(u8 *)&state->next_state;
    }
    if (state->group_id != -1) {
        moby_set_group_enabled(state->group_id, 1);
    }
}

/* func_L20_003C0048 is defined in L20_003C0048-g8.c. */

/* func_L20_00408D98 is defined in L20_00408D98-g8.c (its switch owns .rodata). */

/* func_L20_00438F98 is in L20_0039C448-f7-g8.c. */

/* func_L20_004395B0 reads three floats through $gp; its near miss is in
   nonmatching/levels/func_L20_004395B0.c and belongs in this -G8 unit. */
/* func_L20_004395B0 is defined in L20_004395B0-g8.c (it reads three floats through $gp and uses common.h qcopy, whose typedefs clash with this unit's). */
