#include "common.h"
#include "structs/particle.h"
#include "pvars/breakable_object4050.h"
#include "pvars/breakable_object_alt.h"
#include "pvars/five_mechanism.h"
#include "pvars/notak_path_gunner.h"
#include "pvars/notak_wandering_creature.h"
#include "pvars/patrol_shooter.h"
#include "pvars/wake_actors.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/render.h"

extern void anim_start_blended(struct Moby *object, int animation, int frame, int rate);
extern void part_spawn_explosion_with_sparks(struct Moby *moby, void *position, int sound, float scale,
    float effect_size);
extern void part_spawn_scaled_bolts(struct Moby *moby, int multiplier, float height);

/* The private data of the object, as far as this file uses it. */
typedef struct NotakObjectStartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NotakObjectStartVars;

extern short *g_group_l06_id_lists[];
extern char *g_moby_l06_table[] __attribute__((sda));
extern void part_emit_spark_burst_remove(char *);

/* EE argument banks preserve position/count/velocity/color/flags and four floats. */
extern char *SpawnSpinningSparkParticle(char *, float, float, float, int, char *, float, unsigned int, int);

extern char g_effect_items[];

extern void joint_turn_set_cheat_scale(char *, char *, int, int, float);
extern int moby_l01_turn_toward_target();
extern int moby_turn_toward_target_and_step(float);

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

extern void moby_set_byte_on_group(int, int);
extern void *moby_get_hit(char *, int, int);
/* Throws out a set of small debris particles around the object, one for each bit set in the mask. */
extern void part_spawn_debris_mask(Moby *, int, void *, int, float, float, float, float);
extern void moby_fade_out_update();
extern int g_machine_hit_counter __attribute__((sda));
extern int g_machine_hit_flag __attribute__((sda));
extern void *D_L06_002E1F00[];
extern char *func_31B0D0(char *, int, int, int, float, float, char *, char *, char *,
                         int);
extern char g_effect_vector[];
/* Pushes the moby away and starts its tumbling fall with a burst of effects. */
extern void object_start_tumble(Moby *);

extern int moby_move_over_ground(char *, char *, char *, float, float, float, float, int);
extern f32 math_approach_target_with_direction_mode(char *, float, char *, float, float, float, int);

/* Picks the actor's next walking or idle animation after it reaches a goal or finishes a turn. */
void actor_choose_idle_anim(Moby *moby)
{
    PatrolShooterVars *vars = moby->pvars;

    if (vars->is_firing == 1) {
        if (vars->path == -1) {
            if (fast_dec_word_timer(&vars->alert_timer)) {
                moby_set_state(moby, 7, 2);
                if (moby->next_seq != 0x13) {
                    anim_start_blended(moby, 0x13, 0, 20);
                }
                vars->info.look_range = FloatToInt(20.0f);
                vars->info.look_height = FloatToInt(24.0f);
            }
        } else {
            moby_set_state(moby, 8, 2);
            if (moby->next_seq != 0x12) {
                anim_start_blended(moby, 0x12, 0, 20);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
    } else if (vars->is_alert != 0 && fast_dec_word_timer(&vars->alert_timer)) {
        vars->is_alert = 0;
        moby_set_state(moby, 7, 2);
        if (!math_random_int_below(2)) {
            if (moby->next_seq != 0x11) {
                anim_start_blended(moby, 0x11, 0, 20);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        } else {
            if (moby->next_seq != 0x13) {
                anim_start_blended(moby, 0x13, 0, 20);
            }
            vars->info.look_range = FloatToInt(20.0f);
            vars->info.look_height = FloatToInt(24.0f);
        }
    } else if (vars->is_alert == 0 && fast_dec_word_timer(&vars->alert_timer)) {
        moby_set_state(moby, 9, 2);
        if (moby->next_seq != 0x12) {
            anim_start_blended(moby, 0x12, 0, 20);
        }
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(24.0f);
    }
}

/* Moves the moby by the velocity at the start of its pvars and tints it according to the
   machine's hit counter. When the machine hit flag is set, it also rescales that velocity, adds
   upward speed, switches the moby to the fade-out update, shrinks it to 75% and darkens it. */
void object_start_tumble(Moby *moby)
{
    NotakObjectStartVars *vars = moby->pvars;
    int red;

    FastVecAdd(moby->position, moby->position, vars);
    red = FloatToInt((float)g_machine_hit_counter * 1.5f);
    set_moby_color(moby, red, FloatToInt((float)g_machine_hit_counter * 1.25f), g_machine_hit_counter);
    if (g_machine_hit_flag != 0) {
        vec_scale_to_length(vars, vars, 0.11666667461395264f);
        vars->unk_08 = vars->unk_08 + 0.18333333730697632f;
        *(unsigned int *)&moby->update = (unsigned int)moby_fade_out_update;
        moby->scale = moby->scale * 0.75f;
        set_moby_color(moby, 0x10, 0x10, 0x10);
    }
}

/* Turns the head toward the hero, within a limited left-right and up-down range. */
void actor_aim_head_at_hero(Moby *moby)
{
    NotakWanderingCreatureVars *vars = moby->pvars;
    float to_hero[3];

    FastVecSub((char *)to_hero, g_gate_trigger_vec, moby->position);
    vec_transform_by_object_or_given(moby, (char *)to_hero, (char *)to_hero, 0);
    vars->joint0_turn.goal[0] = fast_arc_tan(to_hero[0], to_hero[1]);
    if (vars->joint0_turn.goal[0] > 0.78539825f) {
        vars->joint0_turn.goal[0] = 0.78539825f;
    } else if (vars->joint0_turn.goal[0] < -0.78539825f) {
        vars->joint0_turn.goal[0] = -0.78539825f;
    }
    vars->joint0_turn.goal[2] = -fast_arc_tan(vec_length_xy((char *)to_hero), to_hero[2]);
    if (vars->joint0_turn.goal[2] > 0.52359885f) {
        vars->joint0_turn.goal[2] = 0.52359885f;
    } else if (vars->joint0_turn.goal[2] < -0.52359885f) {
        vars->joint0_turn.goal[2] = -0.52359885f;
    }
}

/* A breakable object: waits to be hit, then bursts into particles and disappears. */
void breakable_l06_object_update(Moby *moby)
{
    BreakableObject4050Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (vars->unk_00 == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2: {
        char offset[16];

        FastVecScale(offset, (char *)moby->rot_rows[1], -0.033333335f);
        part_spawn_debris_mask((char *)moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}

/* Same breakable object behaviour as breakable_l06_object_update, used by another object type. */
void breakable_object_alt_update(Moby *moby)
{
    BreakableObjectAltVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (vars->unk_00 == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2: {
        char offset[16];

        FastVecScale(offset, (char *)moby->rot_rows[1], -0.033333335f);
        part_spawn_debris_mask((char *)moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}

/* Switches on the linked object, if this object has one. */
void trigger_linked_object(Moby *moby)
{
    if (moby->group != 0xFF)
        moby_set_byte_on_group(moby->group, 1);
}

extern char g_str_actor_hit_debug[];
extern char g_hero_l06_position[];
extern void STUB_printf(const char *, ...);
extern void moby_set_state(void *, int, int);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void actor_alert_group(u8 *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);

/* A Notak enemy's update, the same shape as notak_enemy_update: spawn-time setup, then the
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
        qcopy(((PatrolShooterVars *)v)->home, moby->position);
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
        qzero_nc(((PatrolShooterVars *)v)->goal);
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
    hit_result = moby_apply_damage_to_object(moby, &((PatrolShooterVars *)v)->reaction.fade.timer, 0);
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
    PatrolShooterVars *vars = moby->pvars;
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
        int path_count = vars->node_count;

        desired_yaw = 0.0f;
        ComputeRegionRouteHeading(moby->position, (int)goal, &desired_yaw, vars->route_nodes, path_count, &vars->route_node,
                          &vars->route_next, turn_rate, 0.5f);
        math_approach_target_with_direction_mode(&moby->rot[2], desired_yaw, &vars->brake, 0.0037815470714122057f, 0.0037815470714122057f, 0.29670602083206177f, 0);
        if (FastDiffRots(moby->rot[2], desired_yaw) < 1.3089970350265503f) {
            math_step_value_toward_target(&d, &vars->step_speed, distance, accel_step, accel_step, speed_scale * 0.01666666753590107f);
        } else {
            vars->step_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&moby->rot[2], default_yaw, &vars->brake, 0.0037815470714122057f, 0.0037815470714122057f, 0.29670602083206177f, 0);
        ApproachValue(&vars->step_speed, 0.0f, accel_step);
        if (vars->step_speed == 0.0f) {
            if (FastDiffRots(moby->rot[2], default_yaw) < 0.0872664749622345f) {
                vars->brake = 0.0f;
                changed = 1;
            }
        }
    }
    vec_scale_to_length(step, moby->rot_rows, vars->step_speed);
    FastVecAdd(next_pos, step, moby->position);
    if (moby_move_over_ground(moby, moby->position, (char *)next_pos, 0.8999999761581421f, 1.0f, 0.5f, 0.7853982448577881f, 0) == 0) {
        vars->shots_fired = vars->shots_fired + 1;
    }
    /* The counter at +0x5A8 wraps at 0x14, and the actor then reports the change. */
    if (vars->shots_fired < 0x14) {
        goto done;
    }
    vars->shots_fired = 0;
    changed = 1;
done:
    return changed;
}

extern char g_hero_l06_position[];
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Throws a burst of colored particles away from the hero's side of the given position. */
void part_spawn_colored_burst(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    char *particle;
    FastVecSub((char *)direction, (char *)g_hero_l06_position, (char *)pos);
    vec_scale_to_length((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, math_random_float_range(0.05f, 3.0f) * 0.0166666675f);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * 0.0166666675f;
        FastVecAdd((char *)origin, (char *)pos, (char *)offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 20, size * 0.1f, size, 0x7F801010, 0, sign, velocity, 0.002f, 0);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 20, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0.002f, 0);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
    }
}

/* Counts down the actor's timers and puffs out a few dust particles each frame. */
void actor_tick_timers_spawn_dust(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    float velocity[4], position[4];
    int count;
    unsigned char *first;
    Particle *particle;
    gfx_update_color_fade(moby, (char *)vars + 0x50);
    if (moby->command) {
        moby->command = 0;
        if (vars->timer < 300)
            vars->timer = math_random_int_range(480, 600);
    }
    if (fast_dec_word_timer(&vars->attack_delay) && vars->aim_kind != 2)
        fast_dec_word_timer(&vars->timer);
    fast_dec_word_timer(&vars->timer_240);
    if (moby->state_time < 65534) ++moby->state_time;
    if (fast_dec_word_timer(&vars->slow_timer)) vars->speed = vars->normal_speed;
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
        Particle *second = SpawnSpinningSparkParticle((char *)position, .1f, 1, .9f, count, (char *)velocity, 315000, 0xDF204080, 0);
        if (second) {
            unsigned char *state = second->data;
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
        state = particle->data;
        particle->draw_range = FloatToInt(4) + 0x70;
        particle->timer = 23;
        particle->spin = math_random_int_below(255);
        *(int *)(state + 4) = 2;
        state[0xA] = 0x8F;
        state[0xB] = first[0xA];
    }
}

/* The object runs through five states. The dispatch reads the level's own jump table (five
   words in the level's data at 0x2E1F00); `cases` only keeps the labels alive. */
/* Opens and closes a mechanism in five steps, playing an animation for each step. */
void five_state_mechanism_update(char *moby)
{
    static void *cases[5] = {&&state_init, &&state_wait_trigger, &&state_first_anim, &&state_wait_timer, &&state_last_anim};
    Moby *obj = moby;
    FiveMechanismVars *vars;
    unsigned int step;

    step = obj->state;
    vars = obj->pvars;
    if (step < 5)
        goto *D_L06_002E1F00[step];
    goto done;
state_init:
    obj->state = 1;
    vars->unk_00 = 0x5DC;
    goto done;
state_wait_trigger:
    if (obj->command == 0)
        goto done;
    obj->state = 2;
    if (obj->next_seq != 1)
        anim_start_blended(obj, 1, 0, 0);
    obj->collision = 0;
    goto done;
state_first_anim:
    if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    obj->state = 3;
    if (obj->next_seq == 2)
        goto done;
    anim_start_blended(obj, 2, 0, 0);
    goto done;
state_wait_timer:
    if (fast_dec_word_timer(vars) == 0)
        goto done;
    obj->state = 4;
    if (obj->next_seq == 3)
        goto done;
    anim_start_blended(obj, 3, 0, 0);
    goto done;
state_last_anim:
    if ((obj->anim_flags & MOBY_ANIM_ENDED) == 0)
        goto done;
    obj->state = 1;
    if (obj->next_seq == 0)
        goto restore;
    anim_start_blended(obj, 0, 0, 0);
restore:
    obj->collision = obj->pclass->collision;
    vars->unk_00 = 0x5DC;
    moby_set_byte_on_group(obj->group, 0);
    goto done;
done:
    return;
}

/* Starts or stops the actor's glow effect. */
int actor_set_glow_effect(Moby *moby, int unused, int mode)
{
    NotakWanderingCreatureVars *vars = moby->pvars;
    int result;

    if (mode == 0) {
        result = moby_l01_turn_toward_target();
    } else {
        result = moby_turn_toward_target_and_step(vars->group_side);
    }
    return result;
}

/* Counts down the actor's timers, ages it by one frame and updates its effects. */
void actor_tick_timers_effects(Moby *moby)
{
    NotakWanderingCreatureVars *vars = moby->pvars;
    unsigned int age;

    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    age = moby->state_time;
    if (age <= 0xFFFE)
        moby->state_time = age + 1;
    joint_turn_set_cheat_scale(moby, &vars->joint0_turn, 0, 1, 2.5f);
}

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
    if (IsPointInCuboid(g_gate_trigger_vec, handle) == 0)
        return;
    STUB_printf(g_str_gate_message_a);
    STUB_printf(g_str_gate_message_b);
    g_gate_arm_flags.flag_013 = 1;
    g_gate_arm_flags.flag_014 = 1;
    moby_set_state(moby, 1, -1);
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
    if (IsPointInCuboid(g_gate_trigger_vec, handle) == 0)
        return;
    STUB_printf(g_str_gate_message_c);
    g_gate_flag_a = 1;
    moby_set_state(moby, 1, -1);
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
    if (IsPointInCuboid(g_gate_trigger_vec, handle) == 0)
        return;
    STUB_printf(g_str_gate_message_d);
    g_gate_flag_b = 1;
    moby_set_state(moby, 1, -1);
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
    if (IsPointInCuboid(g_gate_trigger_vec, handle) == 0)
        return;
    if (flag_is_byte_set() == 0)
        return;
    g_gate_flag_c = 1;
    moby_set_state(moby, 1, -1);
}

/* Clears the level's pool of small effect objects. */
void effect_pool_clear(void)
{
    render_water_grids(g_effect_items, 0x30);
}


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
    PatrolShooterVars *actor_vars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
    vars = moby->pvars;
    hit_moby = (char *)moby_get_hit((char *)moby, 0x10000, 0);
    if (hit_moby && *(short *)(*(char **)(hit_moby + 0x20) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        if (vars->first_group == 255) { part_emit_spark_burst_remove((char *)moby); return; }
        {
            id_list = g_group_l06_id_lists[vars->first_group];
            if (id_list == 0) { part_emit_spark_burst_remove((char *)moby); return; }
            {
                id_cursor = id_list;
                do {
                    actor = g_moby_l06_table[0] + ((*id_cursor & 0x7FFF) << 8);
                    if ((signed char)actor->state >= 0 && actor->oclass == 0xBBA /* moby class 3002 */) {
                        actor_vars = actor->pvars;
                        if (actor_vars->info.health > 0.0f) {
                            actor_vars->goal_yaw = math_random_angle();
                            qcopy(actor_vars->goal, actor_vars->home);
                            actor_vars->timer = 0x10E;
                            actor->state = 4;
                            anim_start_blended(actor, 6, 0, 10);
                            actor_vars->is_firing = 0;
                            actor_vars->is_alert = 0;
                            actor->state = 5;
                            actor->behavior = 1;
                        }
                    }
                } while (*id_cursor++ >= 0);
            }
        }
        if (vars->second_group == 255) goto destroy;
        id_list = g_group_l06_id_lists[vars->second_group];
        if (id_list == 0) {
 destroy:
            part_emit_spark_burst_remove((char *)moby); return;
        }
        {
            id_cursor = id_list;
            do {
                actor = g_moby_l06_table[0] + ((*id_cursor & 0x7FFF) << 8);
                if ((signed char)actor->state >= 0 && actor->oclass == 0xBBA /* moby class 3002 */) {
                    actor_vars = actor->pvars;
                    actor_vars->goal_yaw = math_random_angle();
                    qcopy(actor_vars->goal, actor_vars->home);
                    actor_vars->timer = 0x10E;
                    actor->state = 4;
                    anim_start_blended(actor, 6, 0, 10);
                    actor->state = 5;
                    actor->behavior = 1;
                }
            } while (*id_cursor++ >= 0);
        }
        part_emit_spark_burst_remove((char *)moby);
    }
    moby->hit_slot = 255;
}
