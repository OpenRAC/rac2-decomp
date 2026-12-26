#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilSwitchPlatformVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 acceleration;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
} YeedilSwitchPlatformVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyEnterVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x152];
    /* 0x178 */ u16 unk_178;
} YeedilMobyEnterVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilFallingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} YeedilFallingDebrisVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyChaseVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0x30];
    /* 0x84 */ f32 unk_84;
} YeedilMobyChaseVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilEnemyChooseVars {
    /* 0x00 */ u8 pad_00[0x17F4];
    /* 0x17F4 */ s32 previous_mode;
    /* 0x17F8 */ s32 unk_17F8;
    /* 0x17FC */ s32 unk_17FC;
    /* 0x1800 */ u8 pad_1800[0x10];
    /* 0x1810 */ s32 unk_1810;
} YeedilEnemyChooseVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyActivateVars {
    /* 0x00 */ u8 pad_00[0x238];
    /* 0x238 */ s32 unk_238;
} YeedilMobyActivateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilEnemyIsVars {
    /* 0x00 */ u8 pad_00[0x220];
    /* 0x220 */ s32 unk_220;
} YeedilEnemyIsVars;

/* The private data of the object, as far as this file uses it. */
typedef struct TumblingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ f32 unk_20;
} TumblingDebrisVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilGroupActivateVars {
    /* 0x00 */ u8 pad_00[0x21C];
    /* 0x21C */ s32 group;
} YeedilGroupActivateVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilEnemyFireVars {
    /* 0x00 */ u8 pad_00[0x36];
    /* 0x36 */ u8 unk_36;
} YeedilEnemyFireVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilEnemyComputeVars {
    /* 0x00 */ u8 pad_00[0x2B8];
    /* 0x2B8 */ f32 angle;
} YeedilEnemyComputeVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ElevatorVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 acceleration;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 slot_index;
} ElevatorVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CyclingPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 duration;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ f32 unk_8C;
} CyclingPlatformVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 timer;
} YeedilDebrisVars;

/* func_L20_0043F318 defined in L20_0043F318-g8.c. */

/* func_L20_0043F460 is defined in L20_0043ECB0-g8.c (it reaches a global through $gp). */

/* func_L20_0043F570 is defined in L20_0043F570-g8.c. */

/* func_L20_0043FC70 is defined in L20_0043F570-g8.c (it reaches data through $gp). */

/* func_L20_0043FFF0 is defined in L20_0043F570-g8.c (it reaches globals through $gp). */

/* func_L20_00440198 is defined in L20_00440198.c (its slot-table and func_002A7750 declarations conflict with this unit's). */

extern char *g_group_l20_id_lists[];

extern int g_group_count __attribute__((sda));

extern unsigned int g_group_l20_member_table __attribute__((sda));

/* Counts the objects of a group whose state byte (object + 0x20) is neither 6 nor negative.
   D_L20_001FBB20 holds a list of 16-bit object ids per group; the low 15 bits of an id index
   the 0x100-byte object records at D_L20_001B2F9C, and the last id of a list has its top bit
   set. The guards on the group and its list come before the walk and again after each record,
   as in func_L20_0039E0A0. The bound D_L20_001B2FB8 does not change in the loop, so cc1 hoists
   its repeated test into a register known to be zero, which the loop still tests (retail's
   `daddu $t0,$zero,$zero` and `bnez $t0`). */
int group_count_active_members(int group) {
    unsigned short *id_list = (unsigned short *)g_group_l20_id_lists[group];
    int count = 0;

    if ((group & 0xFF) == 0xFF) {
        goto end;
    }
    if (g_group_count < group) {
        goto end;
    }
    if (id_list == 0) {
        goto end;
    }
    for (;;) {
        char *object = (char *)g_group_l20_member_table + ((*id_list & 0x7FFF) << 8);

        if (object == 0) {
            goto end;
        }
        if (*(unsigned char *)(object + 0x20) != 6 && *(signed char *)(object + 0x20) >= 0) {
            count++;
        }
        id_list++;
        if ((group & 0xFF) == 0xFF) {
            goto end;
        }
        if (g_group_count < group) {
            goto end;
        }
        if (id_list == 0) {
            goto end;
        }
        if (*(short *)(id_list - 1) >= 0) {
            continue;
        }
        if (id_list == (unsigned short *)g_group_l20_id_lists[group]) {
            continue;
        }
        break;
    }
end:
    return count;
}

extern void moby_set_state(int, int, int);

/* Gets a moby ready for its next state: clears a counter, sets its hit value and flags, then switches to state 6. */
void moby_enter_state_six(Moby *moby) {
    YeedilMobyEnterVars *state = moby->pvars;

    state->unk_178 = 0;
    state->unk_20 = (float)state->unk_24;
    moby->collision = 0;
    moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
    moby_set_state(moby, 6, 3);
}
extern void FastVecAdd(char *, char *, char *);
extern void FastVecScale(char *, char *, float);
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);
extern int fast_dec_word_timer(char *);
extern void DeleteMoby(char *);

/* Moves the debris, applies gravity and damping, then sweeps for collisions. Marks the moby as
   spawned when its timer expires. */
void falling_l20_debris_update(Moby *moby) {
    char *position = moby->position;
    YeedilFallingDebrisVars *state = moby->pvars;

    FastVecAdd(position, position, state);
    state->unk_08 = state->unk_08 - state->unk_14;
    FastVecScale(state, state, state->unk_10);
    coll_sweep_from_object(moby->parent, position, 0x10001, 0,
                  state->unk_18, 3.0f, 1.0f, 1, 0);
    if (fast_dec_word_timer((char *)state + 0x1C) != 0) {
        DeleteMoby(moby);
    }
}

extern void gfx_set_clear_color_packet(int, int, int, int);

/* Starts a screen-wide effect with fixed settings. */
void gfx_start_screen_effect(void) {
    gfx_set_clear_color_packet(0, 0, 0, 0x80);
}

/* func_L20_00440598 is defined in L20_00440598-g8.c (it reaches data through $gp and needs -frac2-hazard-labels). */

/* func_L20_00441CB8 is defined in L20_00441CB8-g8.c. */

/* func_L20_004421A8 is defined in L20_004421A8-g8.c. */

/* func_L20_004424A0 is defined in L20_004424A0-helpers-g8.c. */
/* func_L20_004424A0 reads four constants through $gp: its near miss is in
   nonmatching/levels/func_L20_004424A0.c and belongs in the -G8 sibling. */

/* func_L20_00442550 is defined in L20_00442550-g8.c. */

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);

extern float vec_distance_xy(char *, char *);

extern int moby_step_controller(char *, char *, float);

extern int moby_l01_turn_toward_target(char *, char *);

/* Draws an effect at the moby, then moves it toward a target if it is close enough, or uses the other approach when it is far away. */
void moby_chase_target_update(Moby *moby, char *target, float speed) {
    YeedilMobyChaseVars *state = moby->pvars;

    coll_sweep_from_object(moby, moby->position, 0x04010000, 0,
                  state->unk_50 + 0.5f, 50.0f, 1.0f, 1, 0);
    if (vec_distance_xy(moby->position, target) <= state->unk_84) {
        moby_step_controller(moby, target, speed);
    } else {
        moby_l01_turn_toward_target(moby, target);
    }
}


/* func_L20_004429F0 is defined in L20_004429F0-g8.c. */

extern int math_random_int_range(int, int);

extern char *yeedil_boss_find_group_target(char *);

extern int math_random_int_below(int);

/* Picks the next behaviour state for an enemy based on what it did last, and remembers the choice. */
void enemy_choose_next_state(Moby *moby) {
    YeedilEnemyChooseVars *state = moby->pvars;
    int previous_mode = state->previous_mode;
    int result;

    if (previous_mode == 2) goto other;
    if (previous_mode >= 3) goto other;
    if (previous_mode != 1) goto other;
    result = yeedil_boss_find_group_target(moby);
    state->unk_17FC = result;
    if (result == 0) {
        moby_set_state(moby, 0xC, 4);
    } else {
        moby_set_state(moby, 4, 2);
    }
    goto done;
other:
    result = math_random_int_below(2) + 2;
    state->unk_17F8 = result;
    state->unk_1810 = math_random_int_range(0xB4, 0x168);
    moby_set_state(moby, 3, 1);
done:
    state->previous_mode = moby->behavior;
}

/* func_L20_00442CD8 is defined in L20_00442CD8-g8.c. */

/* func_L20_00442E68 is defined in L20_00442E68-g8.c (it reaches data through $gp). */

extern int moby_is_in_special_class_range(char *);

extern void moby_finish_release_child(char *);

extern void moby_reset_to_idle(char *);

/* Runs the right extra update for a moby depending on what kind of moby it is. */
void moby_run_type_update(Moby *moby) {
    if (moby_is_in_special_class_range(moby) != 0) {
        moby_finish_release_child(moby);
    } else if (moby->oclass == 0x12D3) {
        moby_reset_to_idle(moby);
    }
}

/* func_L20_00442F80 is defined in L20_00442F80-g8.c. */

/* func_L20_004431E0 is defined in L20_004431E0-g8.c (it reads D_L20_001B2FB8 through $gp and needs -frac2-keep-block-order). */
/* func_L20_004431E0 reads a global through $gp: its near miss is in
   nonmatching/levels/func_L20_004431E0.c and belongs in the -G8 sibling. */

extern unsigned int g_group_l20_member_table __attribute__((sda));
extern int moby_is_first_state(char *);
/* func_L20_004499E8 is defined in L20_004499E8-g8.c. */
extern int func_L20_00449AC8(char *);

extern void func_0039BDF0(char *, char *, int, int);

/* Sets up the linked child moby at the target and returns it, or returns nothing if it is busy. */
char *moby_activate_linked_child(Moby *moby, char *target) {
    YeedilMobyActivateVars *state = moby->pvars;
    unsigned int child_address = g_group_l20_member_table + (state->unk_238 << 8);

    if (func_L20_00449AC8((char *)child_address) != 0) {
        moby_start_path_movement((char *)child_address, moby, target);
        func_0039BDF0((char *)child_address, (char *)(child_address + 0x10), 0x168, 0);
        return (char *)child_address;
    }
    return 0;
}
/* func_L20_004433B0 is defined in L20_004433B0-g8.c (it reaches a global through $gp). */

extern int func_0033E808(char *, int);

extern int func_003BA3F8(char *);

extern int moby_get_targeted_flag(char *);

/* Tells whether a moby is a valid thing for this enemy to target. */
int enemy_is_valid_target(Moby *moby, Moby *candidate) {
    YeedilEnemyIsVars *state = moby->pvars;
    short class_id;

    if (func_0033E808(candidate->position, state->unk_220) == 0) {
        goto ret0;
    }
    class_id = candidate->oclass;
    if (class_id < 0x1FF) {
        goto ret0;
    }
    if (class_id < 0x201) {
        goto other;
    }
    if (class_id != 0x12D3) {
        goto ret0;
    }
    if (func_L20_00449AC8(candidate) != 0) {
        goto ret0;
    }
    if (moby_get_targeted_flag(candidate) != 0) {
        goto ret0;
    }
    return 1;
other:
    return func_003BA3F8(candidate) == 0;
ret0:
    return 0;
}

/* func_L20_004435A0 is in L20_004435A0-g8.c. */

/* func_L20_00443790 is defined in L20_00443790-helpers-g8.c. */

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec4;

extern void matrix_mul_vec3(void *, void *, void *);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);

/* Moves and spins a piece of debris, pulls it down, and removes it when its timer runs out. */
void tumbling_debris_update(Moby *moby) {
    TumblingDebrisVars *state = moby->pvars;
    Vec4 work[6];

    FastVecAdd(moby->position, moby->position, state);
    state->unk_08 = state->unk_08 - state->unk_20;
    work[2].q = 0;
    work[2].f[2] = 0.5f;
    matrix_mul_vec3(&work[0], &work[2], moby->rot_rows);
    quaternion_to_rotation_basis((char *)state + 0x10, &work[3]);
    multiply_matrix3x3(moby->rot_rows, &work[3], moby->rot_rows);
    matrix_mul_vec3(&work[1], &work[2], moby->rot_rows);
    FastVecSub(&work[2], &work[0], &work[1]);
    FastVecAdd(moby->position, moby->position, (char *)&work[2]);
    if (fast_dec_word_timer((char *)state + 0x24) != 0) {
        DeleteMoby(moby);
    }
}

/* func_L20_00443A10 lives in L20_00443A10-g8.c. */

/* func_L20_00443B60 is defined in L20_00443B60-helpers.c. */

extern void yeedil_boss_compute_shot_launch(char *, char *, char *, float *);
extern u8 *ActivateGroupMemberAt(int, const float *, const float *, float);

/* Finds the group member to activate along the enemy aim and returns it. */
u8 *group_activate_member_along_aim(Moby *moby) {
    YeedilGroupActivateVars *state = moby->pvars;
    TI128 origin;
    TI128 direction;
    float spread;

    spread = 1.0471977f;
    yeedil_boss_compute_shot_launch(moby, (char *)&origin, (char *)&direction, &spread);
    return ActivateGroupMemberAt(state->group, (float *)&origin, (float *)&direction, spread);
}

extern char *yeedil_projectile_spawn(char *, char *, char *, float, int, float);

/* Fires a new projectile along the enemy aim with a random lifetime. */
char *enemy_fire_projectile_along_aim(Moby *moby) {
    YeedilEnemyFireVars *state = moby->pvars;
    TI128 origin;
    TI128 direction;
    float spread;
    float spread_copy;
    int lifetime;

    spread = 1.0471977f;
    yeedil_boss_compute_shot_launch(moby, (char *)&origin, (char *)&direction, &spread);
    spread_copy = spread;
    lifetime = math_random_int_range(0x12C, 0x258);
    return yeedil_projectile_spawn(moby, (char *)&origin, (char *)&direction, spread_copy, lifetime, (float)state->unk_36);
}

/* func_L20_00443DF0 is defined in L20_00443DF0.c (it needs -frac2-hazard-labels). */

/* func_L20_00444018 is defined in L20_00444088-g8.c (it needs this unit's -fno-schedule-insns). */

/* func_L20_00444088 is defined in L20_00444088-g8.c (it reaches a global through
   $gp and needs its own -fno-schedule-insns). */


/* func_L20_00444138 is defined in L20_00444138-g8.c (it reads a global through $gp and
   needs its own -mno-split-addresses). */

/* func_L20_004441D8 is defined in L20_004441D8-g8.c (it reaches globals through $gp and
   needs -frac2-sticky-volatile-refs). */

/* func_L20_004448A8 is defined in L20_004448A8-g8.c (it needs the -G8 profile with split addresses). */

extern float fast_arc_tan(float, float);

extern float fast_subtract_rotations(float, float);

/* Works out how far an enemy must turn to face a point and stores it, limited to about 60 degrees. */
void enemy_compute_aim_turn_angle(Moby *moby, float *target_pos) {
    YeedilEnemyComputeVars *state = moby->pvars;
    float angle;

    angle = fast_arc_tan(target_pos[0] - moby->position[0],
                      target_pos[1] - moby->position[1]);
    angle = fast_subtract_rotations(angle, moby->rot[2]);
    if (angle > 1.0471977f) {
        angle = 1.0471977f;
    } else if (angle < -1.0471977f) {
        angle = -1.0471977f;
    }
    state->angle = angle;
}

/* func_L20_00444B48 is defined in L20_00444B48-g8.c. */

extern void gfx_add_draw_callback_third(void (*)(void), int);

/* Puts a moby into state 18 and queues the screen effect. */
void moby_start_screen_effect_state(int moby) {
    moby_set_state(moby, 0x12, -1);
    gfx_add_draw_callback_third(gfx_start_screen_effect, moby);
}

/* func_L20_00444CA8 is defined in L20_00444CA8.c. */

/* func_L20_004450D8 is defined in L20_004450D8-g8.c (it reads a global through $gp). */

/* func_L20_004451C0 is defined in L20_004451C0-g16.c (it reaches two 16-byte vectors through $gp). */

/* The level's own jump table (the label of the data blob at 0x002B5960). */
extern void *jtbl_002B5960[];

extern int flag_set_first_pending(char *);

extern int flag_is_third_pending_set(char *);

extern float math_step_value_toward_target(char *, char *, float, float, float, float);

extern int PlayMobySound(int, int, char *);

extern unsigned char g_moby_group_flags[];
extern int g_current_map_index MACRO_ADDR;

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* Updates a platform that rises when a switch is pressed and plays a sound as it starts moving. */
void switch_platform_update(Moby *moby) {
    static void * volatile tab[] = { &&c0, &&c1, &&c2, &&c3, &&c4 };
    YeedilSwitchPlatformVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    if (sel >= 5) {
        goto end;
    }
    goto *jtbl_002B5960[sel];
c0:
    state->unk_10 = moby->position[0];
    moby_set_state(moby, 1, -1);
    goto out;
c1:
    if ((g_moby_group_flags[((unsigned char *)moby)[0xB0] + g_current_map_index * 16] & 0x80) == 0) {
        goto end;
    }
    moby_set_state(moby, 2, -1);
    goto out;
c2:
    if (flag_set_first_pending(moby) != 0) {
        state->unk_14 = 0;
        PlayMobySound(0, 0, moby);
    }
    math_step_value_toward_target(moby->position, &state->unk_14,
                  state->unk_10 - state->unk_00,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
c3:
    if (flag_is_third_pending_set(moby) == 0) {
        goto end;
    }
    moby_set_state(moby, 4, -1);
    goto out;
c4:
    if (flag_set_first_pending(moby) != 0) {
        PlayMobySound(0, 0, moby);
        state->unk_14 = 0;
    }
    math_step_value_toward_target(moby->position, &state->unk_14, state->unk_10,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
end:
out:
    return;
}

/* func_L20_00445890 is defined in L20_00445890-g8.c. */

/* The level's own jump table (the label of the data blob at 0x002B5980). */
extern void *jtbl_002B5980[];

extern int flag_set_first_pending(char *);

extern int flag_is_third_pending_set(char *);

extern float math_step_value_toward_target(char *, char *, float, float, float, float);

extern unsigned char g_moby_group_flags[];

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* Updates a platform that rises when a switch is pressed, like the one above but silent. */
void switch_platform_quiet_update(Moby *moby) {
    static void * volatile tab[] = { &&c0, &&c1, &&c2, &&c3, &&c4 };
    YeedilSwitchPlatformVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    if (sel >= 5) {
        goto end;
    }
    goto *jtbl_002B5980[sel];
c0:
    state->unk_10 = moby->position[0];
    moby_set_state(moby, 1, -1);
    goto out;
c1:
    if ((g_moby_group_flags[((unsigned char *)moby)[0xB0] + *(int *)0x001A79F0 * 16] & 0x80) == 0) {
        goto end;
    }
    moby_set_state(moby, 2, -1);
    goto out;
c2:
    if (flag_set_first_pending(moby) != 0) {
        state->unk_14 = 0;
    }
    math_step_value_toward_target(moby->position, &state->unk_14,
                  state->unk_10 - state->unk_00,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
c3:
    if (flag_is_third_pending_set(moby) == 0) {
        goto end;
    }
    moby_set_state(moby, 4, -1);
    goto out;
c4:
    if (flag_set_first_pending(moby) != 0) {
        state->unk_14 = 0;
    }
    math_step_value_toward_target(moby->position, &state->unk_14, state->unk_10,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
end:
out:
    return;
}

extern int hero_is_current_selected_id(char *);
extern float math_fabs(float);
extern int snd_is_voice_playing_for_owner(char *, int);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int moby_is_hit_by_player_or_aim(char *);
extern void mat_combine_and_store(void *, void *, void *, void *);
typedef struct { char pad[0x74]; unsigned char active; char pad2[0x13]; char *owner; } SoundSlot;
extern SoundSlot g_sound_state[];

/* Updates an elevator that slides between two heights with a sound, and carries anything standing on it. */
void elevator_l20_update(Moby *moby) {
    Vec4 pos, rot, delta;
    ElevatorVars *state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->unk_5C |= 1;
        {
            float target=state->unk_60;
            float start=moby->position[1];
            state->acceleration = 0.0011666667f;
            state->unk_64 = start;
            state->unk_70 = (start+target)*0.5f;
        }
        if (state->unk_78 == 0) state->unk_74=0;
        else state->unk_74=1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (flag_is_third_pending_set(moby)) {
            if (hero_is_current_selected_id(moby) || (moby->position[1]-state->unk_70)*(g_hero.motion.pos[1]-state->unk_70) < 0.0f) {
                if (state->unk_74==0) moby_set_state(moby,2,-1);
                else moby_set_state(moby,3,-1);
                if (!snd_is_voice_playing_for_owner(moby,state->slot_index)) state->slot_index=PlayMobySound(0,4,moby);
            }
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) state->unk_68=0;
        if (math_fabs(state->unk_60-moby->position[1]) < 0.03f) {
            int slot_index=state->slot_index;
            if (slot_index != -1) {
                SoundSlot *slot=(SoundSlot *)((char *)g_sound_state+slot_index*0x70);
                if (slot->owner==moby && slot->active) snd_stop_voice(slot_index);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_74=1;
                moby->position[1]=state->unk_60;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->unk_68,state->unk_60,state->acceleration,state->acceleration,0.20000002f);
        break;
    case 3:
        if (flag_set_first_pending(moby)) state->unk_68=0;
        if (math_fabs(moby->position[1]-state->unk_64) < 0.03f) {
            int slot_index=state->slot_index;
            if (slot_index != -1) {
                SoundSlot *slot=(SoundSlot *)((char *)g_sound_state+slot_index*0x70);
                if (slot->owner==moby && slot->active) snd_stop_voice(slot_index);
            }
            state->slot_index=-1;
            if (!moby_is_hit_by_player_or_aim(moby)) {
                state->unk_74=0;
                moby->position[1]=state->unk_64;
                moby_set_state(moby,1,-1);
            }
        } else math_step_value_toward_target(&moby->position[1],&state->unk_68,state->unk_64,state->acceleration,state->acceleration,0.20000002f);
        break;
    }
    FastVecSub(&delta,moby->position,&pos);
    mat_combine_and_store((char *)state+0x20,&delta,&rot,moby->rot);
}

extern void moby_set_flag_bit(char *, int);
extern void yeedil_destroy_group_protopets(char *);

/* Updates a platform that rises, waits, drops and waits again in a repeating cycle. */
void cycling_platform_update(Moby *moby) {
    CyclingPlatformVars *state;
    TI128 pos, rot, delta;
    float accel;

    state = moby->pvars;
    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);
    switch (moby->state) {
    case 0:
        qcopy(state->unk_60, moby->position);
        state->unk_5C |= 1;
        moby_set_flag_bit(moby, 1);
        moby_set_state((int)moby, 4, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            state->unk_88 = 0;
            state->timer = state->duration;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 2, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->unk_60[2] + speed;
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->unk_88, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->unk_78;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 3, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            state->unk_88 = 0;
            state->timer = state->unk_7C;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 4, -1);
        }
        {
            int duration = state->duration;
            float speed = state->speed;
            float start = state->unk_60[2];
            accel = (speed * 4.0f) / (float)(duration * duration);
            math_step_value_toward_target(&moby->position[2], &state->unk_88, start, accel,
                          accel, accel * (float)duration);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            state->timer = state->unk_80;
        }
        if (fast_dec_word_timer((char *)state + 0x84) != 0) {
            moby_set_state((int)moby, 1, -1);
        }
        break;
    }
    if (flag_is_third_pending_set(moby) == 0) {
        if (0.0f < state->unk_8C) {
            yeedil_destroy_group_protopets(moby);
            state->unk_8C = -1000.0f;
        }
    }
    FastVecSub(&delta, moby->position, &pos);
    mat_combine_and_store((char *)state + 0x20, &delta, &rot, moby->rot);
}

/* func_L20_00447640 is defined in L20_00447640-g8.c (it reads D_L20_001B2FB8 through $gp). */

/* func_L20_00447748 is defined in L20_00447748-g8.c. */

extern char g_water_tile_grid[];

extern void render_water_grids();

/* Starts the level effect with a fixed setting. */
void level_start_fixed_effect(void) {
    render_water_grids(g_water_tile_grid, 6);
}

/* func_L20_00447930 is defined in L20_00447930-g8.c (it reaches data through $gp). */

extern float FastAddRotations(float, float);
extern int coll_test_point(char *, int, char *, float);
extern float FastVecDot(char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern float FastVecLength(char *);

extern char g_debris_hit_info[];

/* Moves, spins and bounces a piece of debris off walls, then fades it out and removes it. */
void debris_l20_update(Moby *moby) {
    YeedilDebrisVars *state = moby->pvars;
    float velocity_z, speed;
    char bounce[0x10];

    velocity_z = state->velocity_z;
    state->velocity_z = velocity_z - (velocity_z > 0.0f ? state->unk_20 * 4.0f : state->unk_20);

    FastVecAdd(moby->position, moby->position, state);
    moby->rot[0] = FastAddRotations(moby->rot[0], state->unk_10);
    moby->rot[1] = FastAddRotations(moby->rot[1], state->unk_14);
    moby->rot[2] = FastAddRotations(moby->rot[2], state->unk_18);

    if (coll_test_point(moby->position, 0, moby, 1.5f) != 0) {
        char *hit_info = g_debris_hit_info;

        qcopy(moby->position, hit_info);
        if (FastVecDot(state, hit_info + 0x10) < 0.0f) {
            vec_scale_to_length(hit_info + 0x10, hit_info + 0x10, 1.0f);
            speed = FastVecLength(state);
            FastVecScale(bounce, hit_info + 0x10, -FastVecDot(state, hit_info + 0x10) * 1.25f);
            FastVecAdd(state, state, bounce);
            vec_scale_to_length(state, state, speed * 0.5f);
        }
        state->timer = 0;
        if ((unsigned char)(s8)moby->alpha > 0x60) {
            moby->alpha = 0x60;
        }
    }

    if (fast_dec_word_timer((char *)state + 0x24) != 0) {
        if ((unsigned char)(s8)moby->alpha < 5) {
            DeleteMoby(moby);
        } else {
            moby->alpha = (s8)moby->alpha - 4;
        }
    }
}

/* func_L20_00448A18 is defined in L20_00448A18-helpers-g8.c. */
/* func_L20_00448A18 reaches four globals through $gp: its near miss is in
   nonmatching/levels/func_L20_00448A18.c and belongs in the -G8 sibling. */
