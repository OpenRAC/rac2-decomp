#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorChooseVars {
    /* 0x00 */ u8 pad_00[0x23C];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 pad_240[0x252];
    /* 0x492 */ s16 unk_492;
    /* 0x494 */ u8 pad_494[0x10C];
    /* 0x5A0 */ s32 unk_5A0;
} NotakActorChooseVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakObjectStartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NotakObjectStartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorAim2Vars {
    /* 0x00 */ u8 pad_00[0x2C0];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0x4];
    /* 0x2C8 */ f32 unk_2C8;
} NotakActorAim2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorSteerVars {
    /* 0x00 */ u8 pad_00[0x470];
    /* 0x470 */ f32 unk_470;
    /* 0x474 */ f32 brake;
    /* 0x478 */ u8 pad_478[0x8];
    /* 0x480 */ s32 unk_480;
    /* 0x484 */ u8 pad_484[0x124];
    /* 0x5A8 */ s32 unk_5A8;
} NotakActorSteerVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorTickVars {
    /* 0x00 */ u8 pad_00[0x204];
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x40];
    /* 0x248 */ s32 timer;
    /* 0x24C */ u8 pad_24C[0x44];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ f32 unk_298;
} NotakActorTickVars;

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorSetVars {
    /* 0x00 */ u8 pad_00[0x31C];
    /* 0x31C */ f32 unk_31C;
} NotakActorSetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct WakeActorsVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} WakeActorsVars;

extern short *g_group_l06_id_lists[];
extern char *g_moby_l06_table[] __attribute__((sda));
extern float func_35A780(void);
extern void func_458138(char *);

extern int fast_dec_word_timer(char *);
extern int math_random_int_below(int);
extern int FloatToInt(float);
extern void gfx_update_color_fade(char *, char *);
extern int math_random_int_range(int, int);
/* EE argument banks preserve position/count/velocity/color/flags and four floats. */
extern char *SpawnSpinningSparkParticle(char *, float, float, float, int, char *, float, unsigned int, int);

extern char g_effect_items[];

extern int func_32D268(char *);
extern void func_366160(char *, char *, float, int, int);
extern int func_36C158();
extern int func_36C1B0(float);
extern void func_3BFBB8(char *, int);

extern char g_gate_trigger_vec[];
extern char g_str_gate_message_c[];
extern char g_str_gate_message_d[];
extern char g_str_gate_message_a[];
extern char g_str_gate_message_b[];
extern char g_gate_flag_a;
extern char g_gate_flag_b;
extern char g_gate_flag_c;

/* The two flags the re-arm sets, at 0x001395B8. */
typedef struct {
    char pad_000[0x13];
    char flag_013;
    char flag_014;
} L06ArmFlags;

extern L06ArmFlags g_gate_arm_flags;

extern int func_333898(void);
extern void func_2E3EF0(char *);
extern int func_360F58(char *, int);
extern void func_35A550(char *, int, int);
extern void func_35B810(int, int);
extern int func_35CBA0(char *, int, int);
extern int func_3A0948(int, int, char *);
extern void func_3661E0(char *, int, float);
extern void func_350388(char *);
extern void func_32D650(char *, char *, float);
/* Throws out a set of small debris particles around the object, one for each bit set in the mask. */
extern void part_spawn_debris_mask(Moby *, int, void *, int, float, float, float, float);
extern void func_32D5F8(char *, char *, char *);
extern void func_365030(char *, char *, char *, int);
extern float func_32DC80(float, float);
extern float func_32D740(char *);
extern void func_32D5C8(char *, char *, char *);
extern int func_32E728(float);
extern void func_352000(char *, int, int, int);
extern void func_32D8A8(char *, char *, float);
extern void moby_fade_out_update();
extern int g_machine_hit_counter __attribute__((sda));
extern int g_machine_hit_flag __attribute__((sda));
extern void func_L06_003DDCA8();
extern int func_32D238(char *);
extern int func_35A620(int);
extern void func_35A270(char *, int, int, int);
extern void *D_L06_002E1F00[];
extern char *func_31B0D0(char *, int, int, int, float, float, char *, char *, char *,
                         int);
extern char g_effect_vector[];
/* Pushes the moby away and starts its tumbling fall with a burst of effects. */
extern void object_start_tumble(Moby *);

extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(float *, float *, float *);
extern float FastVecLength(float *);
extern void vec_scale_to_length(float *, float *, float);
extern int moby_move_over_ground(char *, char *, char *, int, float, float, float, float);
extern float ApproachValue(float *, float, float);
extern float math_step_value_toward_target(float *, char *, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(char *, float, float, float, float, char *, int);
extern float FastDiffRots(float, float);
extern int ComputeRegionRouteHeading(char *, int, float *, char *, int, char *, char *, float,
                             float);


/* Picks the actor's next walking or idle animation after it reaches a goal or finishes a turn. */
void actor_choose_idle_anim(Moby *moby)
{
    NotakActorChooseVars *vars = moby->pvars;

    if (vars->unk_5A0 == 1) {
        if (vars->unk_23C == -1) {
            if (func_32D238((char *)vars + 0x25C)) {
                func_35A550(moby, 7, 2);
                if (moby->next_seq != 0x13) {
                    func_35A270(moby, 0x13, 0, 20);
                }
                ((char *)vars)[0x48] = func_32E728(20.0f);
                ((char *)vars)[0x4A] = func_32E728(24.0f);
            }
        } else {
            func_35A550(moby, 8, 2);
            if (moby->next_seq != 0x12) {
                func_35A270(moby, 0x12, 0, 20);
            }
            ((char *)vars)[0x48] = func_32E728(20.0f);
            ((char *)vars)[0x4A] = func_32E728(24.0f);
        }
    } else if (vars->unk_492 != 0 && func_32D238((char *)vars + 0x25C)) {
        vars->unk_492 = 0;
        func_35A550(moby, 7, 2);
        if (!func_35A620(2)) {
            if (moby->next_seq != 0x11) {
                func_35A270(moby, 0x11, 0, 20);
            }
            ((char *)vars)[0x48] = func_32E728(20.0f);
            ((char *)vars)[0x4A] = func_32E728(24.0f);
        } else {
            if (moby->next_seq != 0x13) {
                func_35A270(moby, 0x13, 0, 20);
            }
            ((char *)vars)[0x48] = func_32E728(20.0f);
            ((char *)vars)[0x4A] = func_32E728(24.0f);
        }
    } else if (vars->unk_492 == 0 && func_32D238((char *)vars + 0x25C)) {
        func_35A550(moby, 9, 2);
        if (moby->next_seq != 0x12) {
            func_35A270(moby, 0x12, 0, 20);
        }
        ((char *)vars)[0x48] = func_32E728(20.0f);
        ((char *)vars)[0x4A] = func_32E728(24.0f);
    }
}

/* Moves the moby by the velocity at the start of its pvars and tints it according to the
   machine's hit counter. When the machine hit flag is set, it also rescales that velocity, adds
   upward speed, switches the moby to the fade-out update, shrinks it to 75% and darkens it. */
void object_start_tumble(Moby *moby)
{
    NotakObjectStartVars *vars = moby->pvars;
    int red;

    func_32D5C8(moby->position, moby->position, vars);
    red = func_32E728((float)g_machine_hit_counter * 1.5f);
    func_352000(moby, red, func_32E728((float)g_machine_hit_counter * 1.25f), g_machine_hit_counter);
    if (g_machine_hit_flag != 0) {
        func_32D8A8(vars, vars, 0.11666667461395264f);
        vars->unk_08 = vars->unk_08 + 0.18333333730697632f;
        *(unsigned int *)&moby->update = (unsigned int)func_L06_003DDCA8;
        moby->scale = moby->scale * 0.75f;
        func_352000(moby, 0x10, 0x10, 0x10);
    }
}

/* Turns the head toward the hero, within a limited left-right and up-down range. */
void actor_aim_head_at_hero(Moby *moby)
{
    NotakActorAim2Vars *vars = moby->pvars;
    float to_hero[3];

    func_32D5F8((char *)to_hero, g_gate_trigger_vec, moby->position);
    func_365030(moby, (char *)to_hero, (char *)to_hero, 0);
    vars->unk_2C0 = func_32DC80(to_hero[0], to_hero[1]);
    if (vars->unk_2C0 > 0.78539825f) {
        vars->unk_2C0 = 0.78539825f;
    } else if (vars->unk_2C0 < -0.78539825f) {
        vars->unk_2C0 = -0.78539825f;
    }
    vars->unk_2C8 = -func_32DC80(func_32D740((char *)to_hero), to_hero[2]);
    if (vars->unk_2C8 > 0.52359885f) {
        vars->unk_2C8 = 0.52359885f;
    } else if (vars->unk_2C8 < -0.52359885f) {
        vars->unk_2C8 = -0.52359885f;
    }
}

/* A breakable object: waits to be hit, then bursts into particles and disappears. */
void breakable_l06_object_update(Moby *moby)
{
    char *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        func_35A550((char *)moby, 1, -1);
        break;
    case 1:
        if (func_35CBA0((char *)moby, 0x4010000, 0) != 0) {
            if (*(int *)vars == 0) {
                func_35A550((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2: {
        char offset[16];

        func_32D650(offset, (char *)moby->rot_rows[1], -0.033333335f);
        part_spawn_debris_mask((char *)moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        func_3A0948(0, 0, (char *)moby);
        func_3661E0((char *)moby, 1, 0.0f);
        func_350388((char *)moby);
        break;
    }
    }
}

/* Same breakable object behaviour as func_L06_00457AD0, used by another object type. */
void breakable_object_alt_update(Moby *moby)
{
    char *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        func_35A550((char *)moby, 1, -1);
        break;
    case 1:
        if (func_35CBA0((char *)moby, 0x4010000, 0) != 0) {
            if (*(int *)vars == 0) {
                func_35A550((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2: {
        char offset[16];

        func_32D650(offset, (char *)moby->rot_rows[1], -0.033333335f);
        part_spawn_debris_mask((char *)moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        func_3A0948(0, 0, (char *)moby);
        func_3661E0((char *)moby, 1, 0.0f);
        func_350388((char *)moby);
        break;
    }
    }
}

/* Switches on the linked object, if this object has one. */
void trigger_linked_object(Moby *moby)
{
    if (moby->group != 0xFF)
        func_35B810(moby->group, 1);
}

/* func_L06_0041DED8 is defined in L06_0041DED8-update.c. */

extern char g_str_actor_hit_debug[];
extern char g_hero_l06_position[];
extern int path_build_route_nodes(void *, int, void *, int);
extern void STUB_printf(const char *, ...);
extern float math_random_signed_float_range(float, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void actor_alert_group(u8 *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern void SetDeathBits(void *, int, int);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void DeleteMoby(void *);

/* A Notak enemy's update, the same shape as func_L06_00443A38: spawn-time setup, then the
   distance, target and ground checks. The fields are indexed through typed pointers (in-struct
   MEMs), and the setup's store order is the one that gives retail's schedule and registers.
   qzero_nc's bare volatile asm flushes cse, so the later `m[0x43] != 3` test builds a fresh 3
   rather than keeping the setup's 3 in a saved register across the calls, as retail does. */
#define B(o) (v[o])
#define H(o) (((short *)v)[(o) / 2])
#define I(o) (((int *)v)[(o) / 4])
#define F(o) (((float *)v)[(o) / 4])

void actor_init_and_check_hits(Moby *moby)
{
    u8 *v = moby->pvars;
    int hit_result;

    if (moby->state == 0) {
        I(0x480) = path_build_route_nodes(moby, I(0x230), v + 0x260, 16);
        STUB_printf(g_str_actor_hit_debug, I(0x480));
        qcopy(v + 0x460, moby->position);
        F(0x46C) = moby->rot[2];
        B(0x70) = 15;
        I(0xA8) = 3;
        B(0x71) = 12;
        F(0x90) = 0.5f;
        B(0x28) = 1;
        B(0xD4) = 0;
        H(0x26) = 0;
        B(0x72) = 16;
        B(0x76) = 14;
        B(0x77) = 15;
        F(0x7C) = 0.20000002f;
        F(0x80) = 0.125f;
        F(0x84) = 0.00555555569f;
        F(0x88) = 0.00972222257f;
        F(0x8C) = 0.00416666688f;
        F(0x94) = 0.5f;
        F(0x9C) = 0.4f;
        B(0xCC) = 7;
        B(0xCD) = 12;
        B(0xCE) = 3;
        B(0xCF) = 5;
        B(0xD2) = 10;
        B(0xD3) = 17;
        F(0x5AC) = (float)B(0x34);
        B(0x29) = 1;
        F(0x30) = 0.75f;
        F(0x47C) = math_random_signed_float_range(10.0f, 25.0f) * 0.0174532942f;
        I(0x478) = 0;
        H(0x24C) = math_random_int_range(0, 0x5F);
        I(0x498) = -1;
        I(0x5A0) = H(0x490);
        qzero_nc(v + 0x5B0);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 1)
            anim_start_blended(moby, 1, 0, 0);
        B(0x48) = FloatToInt(20.0f);
        B(0x4A) = FloatToInt(8.0f);
        if (H(0x492) != 0) {
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 0);
            B(0x48) = FloatToInt(20.0f);
            B(0x4A) = FloatToInt(24.0f);
        }
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_hero_l06_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
    hit_result = moby_apply_damage_to_object(moby, v + 0x60, 0);
    if (hit_result != 0) {
        if (B(0x37) == 10)
            B(0xD7) = 1;
        if (hit_result == 5) {
            I(0xF0) = 0;
            F(0xF4) = 0.837758183f;
        }
        actor_alert_group(moby);
        moby->hit_slot = 0xFF;
    }
    I(0x228) = weapon_select_aim_target(moby, I(0x220), F(0x240), 10.0f, 0, 0);
    I(0x22C) = weapon_select_aim_target(moby, I(0x224), F(0x244), 10.0f, 0, 0);
    if (moby->position[2] < 48.0f) {
        SetDeathBits(moby, 0, 3);
        part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
        DeleteMoby(moby);
    }
}

#undef B
#undef H
#undef I
#undef F

/* Turns the actor toward its target and keeps the two angles it stores at +0x470 and
   +0x474 of its state; returns 1 when the actor's state changed. */
int actor_steer_toward_goal(Moby *moby, char *goal, float default_yaw, float speed_scale, float slow_distance, float turn_rate)
{
    NotakActorSteerVars *vars = moby->pvars;
    float to_goal[4];
    float step[4];
    float next_pos[4];
    float d = 0.0f;
    float desired_yaw;
    float distance;
    float accel_step;
    int changed = 0;

    FastVecSub(to_goal, (float *)goal, moby->position);
    to_goal[2] = 0.0f;
    distance = FastVecLength(to_goal);
    accel_step = speed_scale * 0.0008333333535119891f;
    if (slow_distance < distance) {
        int path_count = vars->unk_480;

        desired_yaw = 0.0f;
        ComputeRegionRouteHeading(moby->position, (int)goal, &desired_yaw, (char *)vars + 0x260, path_count, (char *)vars + 0x488,
                          (char *)vars + 0x48C, turn_rate, 0.5f);
        math_approach_target_with_direction_mode(&moby->rot[2], desired_yaw, 0.0037815470714122057f,
                      0.0037815470714122057f, 0.29670602083206177f, &vars->brake, 0);
        if (FastDiffRots(moby->rot[2], desired_yaw) < 1.3089970350265503f) {
            math_step_value_toward_target(&d, &vars->unk_470, distance, accel_step, accel_step, speed_scale * 0.01666666753590107f);
        } else {
            vars->unk_470 = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&moby->rot[2], default_yaw, 0.0037815470714122057f,
                      0.0037815470714122057f, 0.29670602083206177f, &vars->brake, 0);
        ApproachValue(&vars->unk_470, 0.0f, accel_step);
        if (vars->unk_470 == 0.0f) {
            if (FastDiffRots(moby->rot[2], default_yaw) < 0.0872664749622345f) {
                vars->brake = 0.0f;
                changed = 1;
            }
        }
    }
    vec_scale_to_length(step, moby->rot_rows, vars->unk_470);
    FastVecAdd(next_pos, step, moby->position);
    if (moby_move_over_ground(moby, moby->position, (char *)next_pos, 0, 0.8999999761581421f, 1.0f, 0.5f,
                     0.7853982448577881f) == 0) {
        vars->unk_5A8 = vars->unk_5A8 + 1;
    }
    /* The counter at +0x5A8 wraps at 0x14, and the actor then reports the change. */
    if (vars->unk_5A8 < 0x14) {
        goto done;
    }
    vars->unk_5A8 = 0;
    changed = 1;
done:
    return changed;
}

/* func_L06_0041F558 is defined in L06_0041F558.c. */

extern char g_hero_l06_position[];
extern int func_35A620(int);
extern float func_35A718(float, float);
extern void func_361300(void *, void *, void *, float);
extern char *func_37A018(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern int func_32E728(float);
extern float func_35A6B8(float, float);

/* Throws a burst of colored particles away from the hero's side of the given position. */
void part_spawn_colored_burst(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    char *particle;
    func_32D5F8((char *)direction, (char *)g_hero_l06_position, (char *)pos);
    func_32D8A8((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = func_35A6B8(0.5f, 2.0f);
        sign = func_35A620(2);
        if (!sign) sign--;
        angle = func_35A6B8(-1.0471977f, 1.0471977f);
        func_361300(velocity, direction, axis, angle);
        func_32D8A8((char *)velocity, (char *)velocity, func_35A6B8(0.05f, 3.0f) * 0.0166666675f);
        velocity[2] = func_35A6B8(1.0f, 5.0f) * 0.0166666675f;
        func_32D5C8((char *)origin, (char *)pos, (char *)offset);
        pos[0] += func_35A718(0, 0.15f);
        pos[1] += func_35A718(0, 0.15f);
        pos[2] += func_35A718(0, 0.15f);
        particle = func_37A018(origin, 20, size * 0.1f, size, 0x7F801010, 0, sign, velocity, 0, 0.002f);
        if (particle) particle[9] = func_32E728(4.0f) + 0x70;
        particle = func_37A018(origin, 20, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        if (particle) particle[9] = func_32E728(4.0f) + 0x70;
    }
}



/* func_L06_0041FC58 is matched in its own unit, src/levels/06_notak/actor_find_path_area_point.c (-frac2-qcopy -frac2-qcopy-barrier). */

/* Counts down the actor's timers and puffs out a few dust particles each frame. */
void actor_tick_timers_spawn_dust(Moby *moby)
{
    NotakActorTickVars *vars = moby->pvars;
    float velocity[4], position[4];
    int count;
    unsigned char *first, *particle;
    gfx_update_color_fade(moby, (char *)vars + 0x50);
    if (moby->unk_BC) {
        moby->unk_BC = 0;
        if (vars->timer < 300)
            vars->timer = math_random_int_range(480, 600);
    }
    if (fast_dec_word_timer((char *)vars + 0x24C) && vars->unk_204 != 2)
        fast_dec_word_timer(&vars->timer);
    fast_dec_word_timer((char *)vars + 0x240);
    if (moby->state_time < 65534) ++moby->state_time;
    if (fast_dec_word_timer((char *)vars + 0x250)) vars->unk_290 = vars->unk_298;
    velocity[0] = 0;
    velocity[2] = -0.05f;
    velocity[3] = 1;
    velocity[1] = 0;
    count = math_random_int_below(16);
    if (math_random_int_below(2)) count = -count;
    qcopy(position, moby->position);
    position[2] -= 0.2f;
    first = SpawnSpinningSparkParticle((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
    if (first) {
        unsigned char *state;
        *(short *)(first + 0xA) = 9;
        state = first + 0x20;
        first[9] = FloatToInt(4) + 0x70;
        *(int *)(state + 4) = 2;
        state[0xA] = 0xDF;
        state[0xB] = first[0xA];
    }
    {
        unsigned char *second = SpawnSpinningSparkParticle((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
        if (second) {
            unsigned char *state = second + 0x20;
            /* Retail reuses the first particle header here. */
            *(short *)(first + 0xA) = 9;
            first[9] = FloatToInt(4) + 0x70;
            *(int *)(state + 4) = 2;
            state[0xA] = 0xDF;
            state[0xB] = first[0xA];
        }
    }
    particle = SpawnSpinningSparkParticle((char *)position, .05f, 1, .97f, 16, (char *)velocity, 157500, 0x8FFFFFFF, 0);
    if (particle) {
        unsigned char *state;
        state = particle + 0x20;
        particle[9] = FloatToInt(4) + 0x70;
        *(short *)(particle + 0xA) = 23;
        particle[8] = math_random_int_below(255);
        *(int *)(state + 4) = 2;
        state[0xA] = 0x8F;
        state[0xB] = first[0xA];
    }
}

/* func_L06_00420080 is defined in L06_00420080.c. */


/* func_L06_00420548 is defined in L06_00420548-g.c. */

/* func_L06_00420740 is defined in L06_00420740.c. */

/* func_L06_00420AE8 is defined in L06_00420AE8-g8.c. */

/* The object runs through five states. The dispatch reads the level's own jump table (five
   words in the level's data at 0x2E1F00); `cases` only keeps the labels alive. */
/* Opens and closes a mechanism in five steps, playing an animation for each step. */
void five_state_mechanism_update(char *moby)
{
    static void *cases[5] = {&&state_init, &&state_wait_trigger, &&state_first_anim, &&state_wait_timer, &&state_last_anim};
    Moby *obj = moby;
    char *vars;
    unsigned int step;

    step = obj->state;
    vars = obj->pvars;
    if (step < 5)
        goto *D_L06_002E1F00[step];
    goto done;
state_init:
    obj->state = 1;
    *(int *)vars = 0x5DC;
    goto done;
state_wait_trigger:
    if (obj->unk_BC == 0)
        goto done;
    obj->state = 2;
    if (obj->next_seq != 1)
        func_35A270(obj, 1, 0, 0);
    obj->collision = 0;
    goto done;
state_first_anim:
    if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    obj->state = 3;
    if (obj->next_seq == 2)
        goto done;
    func_35A270(obj, 2, 0, 0);
    goto done;
state_wait_timer:
    if (func_32D238(vars) == 0)
        goto done;
    obj->state = 4;
    if (obj->next_seq == 3)
        goto done;
    func_35A270(obj, 3, 0, 0);
    goto done;
state_last_anim:
    if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    obj->state = 1;
    if (obj->next_seq == 0)
        goto restore;
    func_35A270(obj, 0, 0, 0);
restore:
    obj->collision = *(int *)((int)((u8 *)obj->pclass) + 0x10);
    *(int *)vars = 0x5DC;
    func_35B810(obj->group, 0);
    goto done;
done:
    return;
}

/* func_L06_00430318 is defined in L06_00430318-g8.c. */


/* func_L06_00443280 is defined in L06_00443280-g8.c. */

/* func_L06_00443A38 is defined in L06_0041DED8-g8.c. */

/* Starts or stops the actor's glow effect. */
int actor_set_glow_effect(Moby *moby, int unused, int mode)
{
    NotakActorSetVars *vars = moby->pvars;
    int result;

    if (mode == 0) {
        result = func_36C158();
    } else {
        result = func_36C1B0(vars->unk_31C);
    }
    return result;
}

/* Counts down the actor's timers, ages it by one frame and updates its effects. */
void actor_tick_timers_effects(Moby *moby)
{
    char *vars = moby->pvars;
    unsigned int age;

    func_32D268(vars + 0x310);
    func_32D268(vars + 0x312);
    age = moby->state_time;
    if (age <= 0xFFFE)
        moby->state_time = age + 1;
    func_366160(moby, vars + 0x260, 2.5f, 0, 1);
}


/* func_L06_00444168 and func_L06_00444300 live in L06_0041DED8-g8.c (func_L06_00444300 reaches
 * its constants through $gp; the pair is the level 6 twin of func_L14_00428A08/func_L14_00428BA0). */

/* The same re-arm, with two probe addresses and two flags. */
/* When the hero reaches the object's trigger, switches on both gate flags and moves the object to its next state. */
void gate_trigger_two_flags_update(Moby *moby)
{
    int handle;

    if (moby->state != 0)
        return;
    handle = *(int *)((int)moby->pvars);
    if (handle == -1)
        return;
    if (func_360F58(g_gate_trigger_vec, handle) == 0)
        return;
    func_2E3EF0(g_str_gate_message_a);
    func_2E3EF0(g_str_gate_message_b);
    g_gate_arm_flags.flag_013 = 1;
    g_gate_arm_flags.flag_014 = 1;
    func_35A550(moby, 1, -1);
}

/* Re-arms the object when the shared probe accepts its live handle. */
/* When the hero reaches the object's trigger, sets the first gate flag and moves the object to its next state. */
void gate_trigger_flag_a_update(Moby *moby)
{
    int handle;

    if (moby->state != 0)
        return;
    handle = *(int *)((int)moby->pvars);
    if (handle == -1)
        return;
    if (func_360F58(g_gate_trigger_vec, handle) == 0)
        return;
    func_2E3EF0(g_str_gate_message_c);
    g_gate_flag_a = 1;
    func_35A550(moby, 1, -1);
}

/* The same re-arm, with the level's second probe address. */
/* When the hero reaches the object's trigger, sets the second gate flag and moves the object to its next state. */
void gate_trigger_flag_b_update(Moby *moby)
{
    int handle;

    if (moby->state != 0)
        return;
    handle = *(int *)((int)moby->pvars);
    if (handle == -1)
        return;
    if (func_360F58(g_gate_trigger_vec, handle) == 0)
        return;
    func_2E3EF0(g_str_gate_message_d);
    g_gate_flag_b = 1;
    func_35A550(moby, 1, -1);
}

/* The same re-arm, gated on the shared live-object probe. */
/* When the hero reaches the object's trigger and the level check passes, sets the third gate flag and moves on. */
void gate_trigger_flag_c_update(Moby *moby)
{
    int handle;

    if (moby->state != 0)
        return;
    handle = *(int *)((int)moby->pvars);
    if (handle == -1)
        return;
    if (func_360F58(g_gate_trigger_vec, handle) == 0)
        return;
    if (func_333898() == 0)
        return;
    g_gate_flag_c = 1;
    func_35A550(moby, 1, -1);
}

/* func_L06_00455BC0 is in L06_0041DED8-f7-g8.c. */

/* func_L06_00456278 is in L06_00456278.c. */


/* Clears the level's pool of small effect objects. */
void effect_pool_clear(void)
{
    func_3BFBB8(g_effect_items, 0x30);
}

/* func_L06_00456F08 is defined in L06_00456F08.c. */

/* func_L06_00457270 is in L06_00457270.c: its zeroed vector is a por. */

/* func_L06_004573E8 is in L06_004573E8-g8.c. */


/* func_L06_004577B0 lives in L06_0041DED8-g8.c: it reads its first angle through $gp. */



extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern char *cam_moby_create(char *, int, int, int, char *, char *,
                           float *, int, float, float);

/* Throws debris particles from the object, one for each of the low 15 bits set in mask. Each
   flies in a random horizontal direction with a random upward speed (the speed ranges are in
   units per second), plus the velocity in offset. */
void part_spawn_debris_mask(Moby *object, int mask, void *offset, int color,
                      float speed_min, float speed_max,
                      float vertical_min, float vertical_max)
{
    float velocity[3];
    float angle, speed, life, size;
    char *particle;
    unsigned char shade = color;
    int i;

    for (i = 0; i < 15; i++) {
        if (((mask >> i) ^ 1) & 1)
            continue;
        angle = math_random_angle();
        speed = math_random_float_range(speed_min, speed_max) * (1.0f / 60.0f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = 0.0f;
        velocity[2] = math_random_float_range(vertical_min, vertical_max) * (1.0f / 60.0f);
        FastVecAdd(velocity, velocity, offset);
        life = math_random_float_range(90.0f, 270.0f);
        size = math_random_float_range(10.0f, 20.0f);
        particle = cam_moby_create(object, 2, object->oclass, i,
                                object->position, object->rot, velocity, shade,
                                life, size);
        if (particle)
            *(unsigned short *)(particle + 0x34) |= 0x10;
    }
}

/* When hit, wakes up the actors in its linked groups and then removes itself. */
void wake_actors_trigger_update(Moby *moby)
{
    WakeActorsVars *vars;
    char *hit_moby;
    short *id_list, *id_cursor;
    Moby *actor;
    char *actor_vars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
    vars = moby->pvars;
    hit_moby = (char *)func_35CBA0((char *)moby, 0x10000, 0);
    if (hit_moby && *(short *)(*(char **)(hit_moby + 0x20) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        if (*(int *)vars == 255) { func_458138((char *)moby); return; }
        {
            id_list = g_group_l06_id_lists[*(int *)vars];
            if (id_list == 0) { func_458138((char *)moby); return; }
            {
                id_cursor = id_list;
                do {
                    actor = g_moby_l06_table[0] + ((*id_cursor & 0x7FFF) << 8);
                    if ((signed char)actor->state >= 0 && actor->oclass == 0xBBA /* moby class 3002 */) {
                        actor_vars = actor->pvars;
                        if (*(float *)(actor_vars + 0x20) > 0.0f) {
                            *(float *)(actor_vars + 0x5A4) = func_35A780();
                            qcopy(actor_vars + 0x5B0, actor_vars + 0x460);
                            *(short *)(actor_vars + 0x24C) = 0x10E;
                            actor->state = 4;
                            func_35A270(actor, 6, 0, 10);
                            *(int *)(actor_vars + 0x5A0) = 0;
                            *(short *)(actor_vars + 0x492) = 0;
                            actor->state = 5;
                            actor->behavior = 1;
                        }
                    }
                } while (*id_cursor++ >= 0);
            }
        }
        if (vars->unk_04 == 255) goto destroy;
        id_list = g_group_l06_id_lists[vars->unk_04];
        if (id_list == 0) {
 destroy:
            func_458138((char *)moby); return;
        }
        {
            id_cursor = id_list;
            do {
                actor = g_moby_l06_table[0] + ((*id_cursor & 0x7FFF) << 8);
                if ((signed char)actor->state >= 0 && actor->oclass == 0xBBA /* moby class 3002 */) {
                    actor_vars = actor->pvars;
                    *(float *)(actor_vars + 0x5A4) = func_35A780();
                    qcopy(actor_vars + 0x5B0, actor_vars + 0x460);
                    *(short *)(actor_vars + 0x24C) = 0x10E;
                    actor->state = 4;
                    func_35A270(actor, 6, 0, 10);
                    actor->state = 5;
                    actor->behavior = 1;
                }
            } while (*id_cursor++ >= 0);
        }
        func_458138((char *)moby);
    }
    moby->hit_slot = 255;
}
