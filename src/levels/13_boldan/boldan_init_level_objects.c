#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LiftArmVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} LiftArmVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RisingPlatformVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} RisingPlatformVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BoldanLinkedDoorVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 timer_24;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 sound_index;
} BoldanLinkedDoorVars;

extern f32 func_2F9748(f32, f32);
extern s32 func_32A4D0(u8 *, s32);
extern void func_31A718(u8 *);
extern void func_3248E0(u8 *, s32, s32);
extern void func_337400(s32, s32);
extern s32 func_2AF870(u8 *);
extern void func_327D00(f32 *, f32 *, f32, f32, f32, f32);
extern char g_hero_position[];
extern f32 g_hero_l13_height_limit __attribute__((sda));
extern u32 g_object_table_base[] __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern void func_2F8A20(u8 *, u8 *, f32);
extern u8 g_moby_group_flags[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_moby_slot_table __attribute__((sda));
extern u8 *D_L13_001B291C_2;
extern u8 g_hero[];

typedef struct {
    unsigned char pad00[0x34];
    unsigned short flags;
    unsigned char pad36[0x68 - 0x36];
    unsigned int p68;
    unsigned char pad6C[0xAA - 0x6C];
    short type;
} Mob;

typedef struct {
    unsigned char pad00[0x30];
    int mode;
    unsigned char pad34[0x44 - 0x34];
    short count;
    unsigned char pad46[0x18C - 0x46];
    Mob *mobs[1];
} MobList;

extern MobList ref_L13_00306F38_00;
extern int g_current_map_index __attribute__((sda));
extern void anim_start_startup_animations(void);
extern void UpdateEquipmentPieces(void *);
extern void math_store_angle_update_result(void *, void *, int, int, float);
typedef struct { unsigned char pad[0x7C]; short f7C; } ObjectView;

/* Walks the level's list of mobs like func_L02_00300CE8; when the game state is 0xD and the
   list's word at +0x30 is 0 or 1 it sets the 0x7C halfword of two of the list's objects. */
/* Sets up the level's objects each load: shows some, runs setup on others, and prepares two special ones. */
void boldan_init_level_objects(void) {
    int i;

    anim_start_startup_animations();
    for (i = 0; i < ref_L13_00306F38_00.count; i++) {
        Mob *mob = ref_L13_00306F38_00.mobs[i];

        if (mob != 0 && mob->type == 0xE29)
            mob->flags |= 0x800;
        if (mob->type == 0xD54)
            UpdateEquipmentPieces(mob);
        if (mob != 0 && mob->type == 0xFA0 && mob->p68 != 0)
            math_store_angle_update_result(mob, (unsigned char *)mob->p68 + 0xC, 0x80AAAAD2, 0x80396464, 0.0610865355f);
    }
    if (g_current_map_index == 0xD) {
        switch (ref_L13_00306F38_00.mode) {
        case 0:
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A0))->f7C = 7;
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A4))->f7C = 7;
            break;
        case 1:
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x19C))->f7C = 7;
            (*(ObjectView **)((char *)&ref_L13_00306F38_00 + 0x1A0))->f7C = 7;
            break;
        }
    }
}




/* func_L13_0035E890 is in ../shared/L13_0035E890-init-g8.c; v2.00/PAL also use it in Notak. */

/* func_L13_0038C328 is in the -g8 sibling (L13_00306F38-g8.c): it addresses its
   three globals through $gp. */

/* Toggles between two states each time the player enters a trigger box, calling a switch action each time. */
void toggle_switch_trigger_boxes_update(Moby *moby) {
    s32 *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        func_3248E0(moby, 1, -1);
        break;
    case 1:
        if (func_32A4D0(g_hero_position, vars[0]) != 0) {
            func_337400(vars[4], vars[6]);
            func_3248E0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_32A4D0(g_hero_position, vars[1]) != 0) {
            func_337400(vars[5], vars[7]);
            func_3248E0(moby, 1, -1);
        }
        break;
    }
}

/* func_L13_00397600 is in L13_00397600.c. */

/* func_L13_00397A18 is in L13_00397A18.c. */



/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw(Moby *moby) {
    moby->rot[1] = func_2F9748(moby->rot[1], 0.017453296f);
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_alt(Moby *moby) {
    moby->rot[1] = func_2F9748(moby->rot[1], 0.017453296f);
}

/* Spins the object around its vertical axis each frame, a little faster. */
void moby_spin_yaw_fast(Moby *moby) {
    moby->rot[1] = func_2F9748(moby->rot[1], 0.029088825f);
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_slow(Moby *moby) {
    moby->rot[1] = func_2F9748(moby->rot[1], 0.017453296f);
}

/* Spins the object a small step around its vertical axis each frame. */
void moby_spin_yaw_small(Moby *moby) {
    moby->rot[1] = func_2F9748(moby->rot[1], 0.017453296f);
}

/* func_L13_003E8850 is in L13_003E8850.c. */

/* func_L13_003EFD58 is in L13_003EFD58.c. */

/* func_L13_003FE420 is in the -gate sibling. */

/* The level's lift platform: it picks its next state from the neighbour it hangs on,
   then drives the platform through it. func_002AAA00 takes two pointers, four floats
   (radians) and an integer, in that order. */
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 math_approach_target_with_direction_mode(void *, void *, f32, f32, f32, f32, s32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);

/* Lift arm that tilts down when the player is near or presses the control, then slides back after a short wait. */
void lift_arm_tilt_down_update(Moby *moby) {
    LiftArmVars *vars = moby->pvars;
    f32 step[4];

    if (*(s32 *)vars != 0) {
        if (vec_distance_xy(moby->position, g_hero_position) < 8.0f) {
            if (moby->state == 0) {
                moby->state = 1;
            }
        }
    } else if (vars->unk_08 != 0) {
        if (fast_vec_dist(moby->position, g_hero_position) < 8.0f) {
            if (moby->state == 0) {
                if (*(s16 *)(g_hero_position + 0x2C8) == 1) {
                    moby->state = 2;
                }
            }
        }
    } else {
        if (moby->state == 0) {
            moby->collision = 0;
            moby->state = 3;
        }
    }

    if (moby->state == 1) {
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, -0.78539824f, 0.0017453295f, 0.0017453295f, 0.0349065922f, 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, -1.5707965f, 0.0017453295f, 0.0017453295f, 0.0349065922f, 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], -0.16666667f);
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 ticks = moby->state_time + 1;

        moby->state_time = ticks;
        if ((u16)ticks >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], 0.16666667f);
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}

/* Lift arm that tilts up when the player is near or presses the control, then slides back after a short wait. */
void lift_arm_tilt_up_update(Moby *moby) {
    LiftArmVars *vars = moby->pvars;
    f32 step[4];

    if (*(s32 *)vars != 0) {
        if (vec_distance_xy(moby->position, g_hero_position) < 8.0f) {
            if (moby->state == 0) {
                moby->state = 1;
            }
        }
    } else if (vars->unk_08 != 0) {
        if (fast_vec_dist(moby->position, g_hero_position) < 8.0f) {
            if (moby->state == 0) {
                if (*(s16 *)(g_hero_position + 0x2C8) == 1) {
                    moby->state = 2;
                }
            }
        }
    } else {
        if (moby->state == 0) {
            moby->collision = 0;
            moby->state = 3;
        }
    }

    if (moby->state == 1) {
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, 2.3561947345733643f, 0.0017453295f, 0.0017453295f, 0.0349065922f, 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, 1.5707965f, 0.0017453295f, 0.0017453295f, 0.0349065922f, 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], 0.16666667f);
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 ticks = moby->state_time + 1;

        moby->state_time = ticks;
        if ((u16)ticks >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], -0.16666667f);
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}

/* func_L13_004067F8 is in L13_004067F8-g8.c. */


/* Sets a camera distance value depending on which of two trigger boxes the player is in. */
void cam_set_value_from_trigger_boxes(Moby *moby) {
    s32 *vars = moby->pvars;
    u8 *base = g_hero_position;
    if (func_32A4D0(base, vars[0]) != 0) g_hero_l13_height_limit = 30.0f;
    if (func_32A4D0(base, vars[1]) != 0) g_hero_l13_height_limit = 95.0f;
}

/* func_L13_0041BDA8 is in L13_0041BDA8.c. */

/* func_L13_0041CD18 is in L13_00306F38-f7-g8.c. */



/* The object's five states, state 0 to 4. The dispatch reads the level's own jump table
   (the five-word table in the level's data at 0x2ADD00); `cases` only keeps the labels alive. */
extern void *D_L13_002ADD00[];
extern u8 g_sound_state[];
extern u8 g_str_linked_door_msg_a[];
extern u8 g_str_linked_door_msg_b[];
extern u16 *g_door_list_table[];
extern s32 g_level_l13_progress_stage __attribute__((sda));
extern void STUB_printf(void *);
extern void DeleteMoby(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 IsPointInCuboid(u8 *, s32);
extern s32 flag_set_first_pending(u8 *);
extern void snd_stop_voice(s32);
extern s32 snd_start_in_slot(s32, s32, u8 *);
extern s32 fast_dec_word_timer(u8 *);

/* Controls a door-like object: moves between its open and closed states and switches other objects on or off as it goes. */
void linked_l13_door_update(Moby *moby) {
    static void *cases[5] = {&&state_setup, &&state_wait_for_hero, &&done, &&state_switch_on, &&state_switch_off};
    BoldanLinkedDoorVars *vars = moby->pvars;
    u16 *listEntry;
    Moby *target;
    u8 *soundSlot;
    s32 soundIndex;
    s32 soundId;
    u32 stateIndex;

    stateIndex = moby->state;
    if (stateIndex < 5)
        goto *D_L13_002ADD00[stateIndex];
    goto done;
state_setup:
    vars->sound_index = -1;
    if (g_door_list_table[*(s32 *)vars] == 0) {
        STUB_printf(g_str_linked_door_msg_a);
        DeleteMoby(moby);
        return;
    }
    if (vars->unk_04 == -1) {
        STUB_printf(g_str_linked_door_msg_b);
        DeleteMoby(moby);
        return;
    }
    vars->unk_18 = 0;
    vars->unk_14 = 0;
    vars->timer_24 = vars->unk_08;
    vars->timer_28 = vars->unk_0C;
    moby_set_state(moby, 1, -1);
    goto done;
state_wait_for_hero:
    if (IsPointInCuboid((u8 *)g_hero_position, vars->cuboid_index) != 0)
        moby_set_state(moby, 3, -1);
    soundIndex = vars->sound_index;
    if (soundIndex != -1) {
        soundSlot = g_sound_state + soundIndex * 0x70;
        if (*(u8 **)(soundSlot + 0x88) == moby && soundSlot[0x74] != 0)
            snd_stop_voice(soundIndex);
    }
    vars->sound_index = -1;
    goto done;
state_switch_on:
    flag_set_first_pending(moby);
    soundId = vars->sound_index;
    if (soundId == -1 || *(u8 **)((soundSlot = g_sound_state + soundId * 0x70) + 0x88) != moby || soundSlot[0x74] == 0)
        vars->sound_index = snd_start_in_slot(0x13, 4, moby);
    if (fast_dec_word_timer((u8 *)vars + 0x24) != 0 && vars->unk_14 == 0) {
        for (listEntry = g_door_list_table[*(s32 *)vars];
             (*(s32 *)vars & 0xFF) != 0xFF && *(s32 *)vars <= g_level_l13_progress_stage && listEntry != 0 &&
             ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == g_door_list_table[*(s32 *)vars]);
             listEntry++) {
            target = (u8 *)g_object_table_base[0] + ((*listEntry & 0x7FFF) << 8);
            if (target == 0)
                break;
            if (target->oclass == 0xEE7)
                *(s32 *)(target->pvars + 0x628) = 1;
        }
        vars->unk_14 = 1;
    }
    if (fast_dec_word_timer((u8 *)vars + 0x28) != 0 && vars->unk_18 == 0) {
        *(s32 *)(*(u8 **)((u8 *)g_object_table_base[0] + (vars->unk_04 << 8) + 0x68) + 0x3C) = 1;
        vars->unk_18 = 1;
    }
    if (vars->unk_18 != 0 && vars->unk_14 != 0) {
        vars->timer_28 = vars->unk_1C;
        vars->timer_24 = vars->unk_20;
        moby_set_state(moby, 4, -1);
    }
    goto done;
state_switch_off:
    if (fast_dec_word_timer((u8 *)vars + 0x24) != 0 && vars->unk_14 != 0) {
        for (listEntry = g_door_list_table[*(s32 *)vars];
             (*(s32 *)vars & 0xFF) != 0xFF && *(s32 *)vars <= g_level_l13_progress_stage && listEntry != 0 &&
             ((listEntry != 0 && (s16)listEntry[-1] >= 0) || listEntry == g_door_list_table[*(s32 *)vars]);
             listEntry++) {
            target = (u8 *)g_object_table_base[0] + ((*listEntry & 0x7FFF) << 8);
            if (target == 0)
                break;
            if (target->oclass == 0xEE7)
                *(s32 *)(target->pvars + 0x628) = 0;
        }
        vars->unk_14 = 0;
    }
    if (fast_dec_word_timer((u8 *)vars + 0x28) != 0 && vars->unk_18 != 0) {
        *(s32 *)(*(u8 **)((u8 *)g_object_table_base[0] + (vars->unk_04 << 8) + 0x68) + 0x3C) = 0;
        vars->unk_18 = 0;
    }
    if (vars->unk_18 == 0 && vars->unk_14 == 0) {
        vars->timer_24 = vars->unk_08;
        vars->timer_28 = vars->unk_0C;
        moby_set_state(moby, 1, -1);
    }
done:
    return;
}

/* func_L13_004230B0 is in L13_004230B0.c. */

extern s32 IsPointInCuboid(u8 *, s32);
extern u8 g_game_flag_table[];

/* Marks five progress flags when the player enters four trigger boxes or another object reaches a certain state. */
void boldan_set_progress_flags_from_triggers(Moby *moby) {
    s32 *vars = moby->pvars;
    if (IsPointInCuboid((u8 *)g_hero_position, vars[2]) != 0) {
        if (g_game_flag_table[0x25] == 0) {
            g_game_flag_table[0x25] = 1;
        }
    }
    if (IsPointInCuboid((u8 *)g_hero_position, vars[3]) != 0) {
        if (g_game_flag_table[0x24] == 0) {
            g_game_flag_table[0x24] = 1;
        }
    }
    if (IsPointInCuboid((u8 *)g_hero_position, vars[0]) != 0) {
        if (g_game_flag_table[0x27] == 0) {
            g_game_flag_table[0x27] = 1;
        }
    }
    if (IsPointInCuboid((u8 *)g_hero_position, vars[1]) != 0) {
        if (g_game_flag_table[0x28] == 0) {
            g_game_flag_table[0x28] = 1;
        }
    }
    if (*((u8 *)g_object_table_base[0] + (vars[4] << 8) + 0x20) == 2) {
        if (g_game_flag_table[0x26] == 0) {
            g_game_flag_table[0x26] = 1;
        }
    }
}


/* func_L13_0042BE60: the catalogue entry starts 8 bytes before the body (a stray
   "addiu $sp,$sp,0x190 ; nop" tail). Not a function start — left as retail asm. */


extern int PlayMobySound(s32, s32, u8 *);
extern float math_step_value_toward_target(f32 *, f32 *, f32, f32, f32, f32);

/* Waits for another object to reach its active state, then lifts this object up to its top height. */
void rising_l13_platform_update(Moby *moby) {
    RisingPlatformVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->unk_08 = moby->position[2];
        vars->unk_04 = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 v = *((u8 *)g_object_table_base[0] + (*(u32 *)vars << 8) + 0x20);
        if (v == 2) {
            PlayMobySound(0, 0, moby);
            moby->state = v;
        }
    }
    if (moby->state == 2) {
        math_step_value_toward_target(&moby->position[2], (f32 *)((u8 *)vars + 0xC), vars->unk_04,
                      0.0016666667f, 0.0016666667f, 0.200000018f);
    }
}

extern s32 func_2AF870(u8 *);
extern void func_327D00(f32 *, f32 *, f32, f32, f32, f32);
extern u8 g_str_rising_platform_sound[];

/* Waits for another object to reach its active state, then lifts this object up to its top height and starts a sound. */
void rising_platform_sound_update(Moby *moby) {
    RisingPlatformVars *vars = moby->pvars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        vars->unk_08 = moby->position[2];
        vars->unk_04 = moby->position[2] - 6.0f;
        moby->state = 1;
    }
    if (moby->state == 1) {
        u8 v = *((u8 *)g_object_table_base[0] + (*(u32 *)vars << 8) + 0x20);
        if (v == 2) {
            moby->state = v;
            func_2AF870(g_str_rising_platform_sound);
        }
    }
    if (moby->state == 2) {
        func_327D00(&moby->position[2], (f32 *)((u8 *)vars + 0xC), vars->unk_04,
                    0.0016666667f, 0.0016666667f, 0.200000018f);
    }
}

/* Separate camera activate, update and exit entries in camvtbl. */
/* Camera hook that does nothing. */
void cam_hook_noop(void *camera)
{
}

/* Camera hook that does nothing. */
void cam_hook_noop_alt(void *camera)
{
}

/* Camera hook that does nothing. */
void cam_hook_noop_extra(void *camera)
{
}
