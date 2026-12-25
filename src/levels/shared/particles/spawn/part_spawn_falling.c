#include "structs/moby.h"
#include "structs/hit_descriptor.h"
#include "vector_math.h"

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Quad;

#define PER_FRAME (1.0f / 60.0f) /* the speeds are in units a second */

/* ---- The falling particles ---- */

/* The own data of the moby that lets the particles fall, as far as this file reads it. */
typedef struct {
    u8 unk_00[0x35];
    /* 0x35 */ u8 damage; /* of the hit below its joints */
} FallingVars;

extern int coll_sweep_from_object(void *moby, void *start, int flags, int first, int second, int mode, f32 radius,
                                  f32 damage, f32 scale);
extern void *part_spawn_scaling(void *position, void *velocity, unsigned int color, int end_color, int life,
                                int size_start, int size_gain, int adds);
extern f32 g_hero_position[];
extern float g_falling_part_hero_range __attribute__((sda));
extern float g_falling_l09_part_gravity __attribute__((sda)); /* how far below a joint it looks, not a gravity */
extern float g_falling_part_sweep_radius __attribute__((sda));
/* KEPT: MACRO_ADDR: retail reads these three by their address, and a load in a delay slot through $gp. */
extern float g_hero_busy_amount_b MACRO_ADDR; /* above 0.95 the level draws less (assumed) */
extern float g_hero_busy_amount_a MACRO_ADDR; /* the same */
extern int g_frame_l09_counter MACRO_ADDR;

/* Lets particles fall from joints 5 to 7 of a moby, and hits what is below them while the hero is near. When it is in
   view and the level is not busy, joints 3 and 4 also throw some out behind it. */
void part_spawn_falling(Moby *moby)
{
    FallingVars *vars = moby->pvars;
    Quad position, velocity, down;
    int i, j, life, size;

    for (i = 5; i < 8; i++) {
        moby_transform_joint_to_world(moby, i, &position);
        if (vec_distance_xy(&position, g_hero_position) < g_falling_part_hero_range) {
            /* velocity: here the place to look at. */
            qcopy(&velocity, &position);
            velocity.f[2] -= g_falling_l09_part_gravity;
            coll_sweep_from_object(moby, &velocity, 0x10001, 0, 1, 0, g_falling_part_sweep_radius,
                                   (float)vars->damage, 2.0f);
        }
        if ((!(g_hero_busy_amount_b > 0.95f) && !(g_hero_busy_amount_a > 0.95f) && moby->in_view)
            || math_random_int_below(2)) {
            down.q = 0;
            down.f[2] = -(math_random_float_range(4.5f, 5.5f) * PER_FRAME);
            velocity.q = down.q;
            if (g_frame_l09_counter & 1) {
                part_spawn_scaling(&position, &velocity, 0xCF0000FF, 0xCF, math_random_int_range(18, 22), 180, -10, 1);
            } else {
                part_spawn_scaling(&position, &velocity, 0x6000FFFF, 0x80, math_random_int_range(20, 24), 350, -10, 1);
            }
            size = math_random_int_range(20, 90);
            life = math_random_int_range(10, 15);
            part_spawn_scaling(&position, &velocity, 0xEFFF7F4F, 0xFF0000, life, size, -size, 1);
        }
    }
    if (!(g_hero_busy_amount_b > 0.95f) && !(g_hero_busy_amount_a > 0.95f) && moby->in_view) {
        for (j = 3; j < 5; j++) {
            vec_scale_to_length(&velocity, moby->rot_rows, -(math_random_float_range(4.5f, 5.5f) * PER_FRAME));
            moby_transform_joint_to_world(moby, j, &position);
            if (g_frame_l09_counter & 1) {
                part_spawn_scaling(&position, &velocity, 0xCF0000FF, 0xCF, math_random_int_range(18, 22), 50, -10, 1);
            } else {
                part_spawn_scaling(&position, &velocity, 0x6000FFFF, 0x80, math_random_int_range(20, 24), 100, -10, 1);
            }
            size = math_random_int_range(10, 25);
            life = math_random_int_range(10, 15);
            part_spawn_scaling(&position, &velocity, 0xEFFF7F4F, 0xFF0000, life, size, -size, 1);
        }
    }
}

/* ---- A walking enemy ---- */

/* Its own data, as far as this file reads it. */
typedef struct {
    u8 unk_000[0x180];
    /* 0x180 */ u8 damage_state[0x70]; /* what moby_apply_damage_to_object works on */
    /* 0x1F0 */ s16 held_moby; /* the number of a moby, -1: none */
    u8 unk_1F2[0x162];
    /* 0x354 */ s32 aim_target; /* passed to weapon_select_aim_target (assumed) */
} WalkerVars;

#define HURT_RESULT 4 /* from this result on, the hit is a hard one (assumed) */

extern int g_current_map_index __attribute__((sda));
extern int g_release_busy_flag __attribute__((sda));
extern Moby *g_moby_record_table __attribute__((sda)); /* the mobys of the level */
extern f32 g_camera_l09_position[];
extern void walker_init(Moby *moby);
extern void moby_update_ground_check(void *moby);
extern int moby_apply_damage_to_object(Moby *moby, void *state, int flag);
extern int moby_is_hero_or_special(Moby *moby);
extern void moby_set_state(Moby *moby, int state, int behavior);
extern int weapon_select_aim_target(Moby *moby, int target, int a2, int a3, f32 a4, f32 a5);

/* Updates a walking enemy: sets it up the first time, gives it a shadow near the camera and takes its hits. After a
   hard one it goes to state 6, and in level 9 lets go of the moby it holds. Then it aims. */
void enemy_step_animation(Moby *moby)
{
    WalkerVars *vars = moby->pvars;
    s16 held_moby;
    int result;

    if (moby->behavior == 0) {
        walker_init(moby);
    }
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l09_position) < 32.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 30;
        }
    }
    result = moby_apply_damage_to_object(moby, vars->damage_state, 0);
    if (result >= HURT_RESULT) {
        if (g_current_map_index == 9) {
            held_moby = vars->held_moby;
            if (held_moby != -1) {
                if (moby_is_hero_or_special(g_moby_record_table + held_moby) == 0) {
                    g_release_busy_flag = 0;
                }
                vars->held_moby = -1;
            }
        }
        moby_set_state(moby, 6, -1);
    }
    weapon_select_aim_target(moby, vars->aim_target, 0, 0, 0.0f, 0.0f);
}

/* ---- The Megacorp trooper ---- */

/* The own data of the trooper's legs, as far as this file reads it. */
typedef struct {
    u8 unk_000[0x2E0];
    /* 0x2E0 */ s16 spawn_timer; /* the timers are in frames */
    /* 0x2E2 */ s16 timer_2E2;
    u8 unk_2E4[2];
    /* 0x2E6 */ s16 timer_2E6;
    /* 0x2E8 */ u16 rearm_timer;
    /* 0x2EA */ u8 wants_delay; /* set the spawn timer again when it is short */
    u8 unk_2EB[0xD];
    /* 0x2F8 */ s32 smooth_target; /* passed to value_set_and_smooth (assumed) */
    u8 unk_2FC[6];
    /* 0x302 */ u8 is_out; /* the two functions below leave it out (assumed) */
    u8 unk_303[0x11D];
    /* 0x420 */ s32 squad_value; /* its meaning is not known */
    u8 unk_424[0xC];
    /* 0x430 */ u8 smooth_state[4]; /* the size is not known */
} TrooperVars;

extern int g_trooper_rearm_threshold __attribute__((sda));
extern int g_trooper_spawn_delay_min __attribute__((sda));
extern int g_trooper_spawn_delay_max __attribute__((sda));
extern u16 g_trooper_rearm_timer_init __attribute__((sda));
extern int g_max_l09_group_id __attribute__((sda));
/* g_moby_record_table. KEPT: another name with a size above 8, because retail reads it by its address here. */
extern Moby *D_L09_001B285C_1[3] __attribute__((sda));
extern u16 *g_track_entry_table[]; /* each entry: the number of a moby, the last one with the top bit set */
extern int FastDecTimer(void *timer);
extern void value_set_and_smooth(int target, void *state, int a2, int a3, f32 a4);

/* Counts the trooper legs in a moby's group that have the wanted squad value. -1 when that is 0. */
int trooper_legs_count_with_value(Moby *moby, int wanted_value)
{
    u16 *id;
    Moby *member;
    TrooperVars *vars;
    int count = 0;

    if (wanted_value == 0) {
        return -1;
    }
    /* The first entry has none before it to look at. */
    for (id = g_track_entry_table[moby->group];
         (moby->group != 0xFF) && (moby->group <= g_max_l09_group_id) && (id != 0)
             && (((id != 0) && ((s16)id[-1] >= 0)) || (id == g_track_entry_table[moby->group]));
         id++) {
        member = D_L09_001B285C_1[0] + (*id & 0x7FFF);
        if (member == 0) {
            break;
        }
        vars = member->pvars;
        if (member->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
            if ((vars != 0) && ((vars->is_out ^ 1) & 1)) {
                if (vars->squad_value == wanted_value) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* Returns the largest squad value of the trooper legs in a moby's group, at least 0. */
int trooper_legs_find_largest_value(Moby *moby)
{
    u16 *id;
    Moby *member;
    TrooperVars *vars;
    int largest = 0;
    int value;

    for (id = g_track_entry_table[moby->group];
         (moby->group != 0xFF) && (moby->group <= g_max_l09_group_id) && (id != 0)
             && (((id != 0) && ((s16)id[-1] >= 0)) || (id == g_track_entry_table[moby->group]));
         id++) {
        member = D_L09_001B285C_1[0] + (*id & 0x7FFF);
        if (member == 0) {
            break;
        }
        vars = member->pvars;
        if (member->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
            if ((vars != 0) && (vars->is_out == 0)) {
                value = vars->squad_value;
                if (value >= largest) {
                    largest = value;
                }
            }
        }
    }
    return largest;
}

/* Counts the trooper's timers down and its time in this state up. */
void trooper_rearm_spawn_timers(Moby *moby)
{
    TrooperVars *vars = moby->pvars;

    if (vars->wants_delay != 0) {
        vars->wants_delay = 0;
        if (vars->spawn_timer < g_trooper_rearm_threshold) {
            vars->spawn_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
        }
    }
    if (FastDecTimer(&vars->spawn_timer) == 0) {
        vars->rearm_timer = g_trooper_rearm_timer_init;
    }
    FastDecTimer(&vars->timer_2E2);
    FastDecTimer(&vars->timer_2E6);
    FastDecTimer(&vars->rearm_timer);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time = moby->state_time + 1;
    }
    value_set_and_smooth(vars->smooth_target, vars->smooth_state, 4, 1, 1.9f);
}

/* ---- A projectile ---- */

/* Its own data, as far as this file reads it. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    u8 unk_10[0x28];
    /* 0x38 */ s32 timer; /* in frames */
    /* 0x3C */ Moby *owner;
    /* 0x40 */ f32 damage;
} ProjectileVars;

#define ANGLE_6 0.10471977293491364f /* 6 degrees */
#define NO_HIT_CLASS 0x4E /* moby class 78: it takes no hit */

extern Moby *g_collision_hit_object NOT_SDA; /* what the last collision query hit, 0: the level */
extern float g_default_particle_vec[] MACRO_ADDR;
extern int func_001163B0(void); /* rand */
extern int math_fast_float_d(void *timer); /* counts a timer down; not 0 when it is over (assumed) */
extern void *part_spawn_burst(void *position, void *velocity, int life, int alpha, int rgb, int spin_speed, float size,
                              float size_step, float velocity_scale, float up_speed, float carry);
extern void *part_spawn_trailing_spark(void *position, void *velocity, int color, int end_color, int life,
                                       int has_trail, float size);
extern void make_hit_descriptor(void *hit, Moby *source, int flags, float damage, void *push);
extern int CollLine(void *from, void *to, int flags, void *ignored, HitDescriptor *hit);
extern int coll_test_point(void *position, int flags, void *ignored, float radius);
extern int coll_process_hit(void *position, int flags, void *ignored, HitDescriptor *hit, float radius);
extern void SpawnExplosionEffects(void *owner, void *direction, void *position, float radius, float damage, int sparks,
                                  int flashes, int smoke, float glow, float white, float cutoff, float scale,
                                  int sound, float blast, int shake, int debris, int quality, int channels, int flags);
extern int PlayMobySound(int sound, int flags, void *moby);
extern void moby_mark_spawned(void *moby); /* deletes the moby */

/* Updates a spinning projectile that flies straight on and leaves smoke and sparks behind; when the level is busy only
   every other frame. When it hits something other than its owner, or its time is over, it explodes. */
void projectile_update_trail_impact(Moby *moby)
{
    struct {
        float next_position[4];
        /* KEPT: retail uses the same part of the stack for both. */
        union {
            struct {
                Quad point, velocity, random;
            } effects;
            HitDescriptor hit;
        } shared;
    } f;
    ProjectileVars *vars = moby->pvars;
    Moby *hit_moby;
    float speed;
    int has_hit;
    int is_busy;

    if (moby->state) {
        return;
    }
    moby->rot[0] = FastAddRotations(moby->rot[0], ANGLE_6);
    FastVecAdd(f.next_position, moby->position, vars->velocity);
    is_busy = (g_hero_busy_amount_a > 0.9f) || (g_hero_busy_amount_b > 0.9f);
    if (!is_busy || !(g_frame_l09_counter & 1)) {
        /* The smoke flies on with a part of the velocity, a little to a random side. */
        speed = FastVecLength(vars->velocity);
        f.shared.effects.random.q = 0;
        f.shared.effects.random.f[0] = math_random_float_range(-1.0f, 1.0f);
        f.shared.effects.random.f[1] = math_random_float_range(-1.0f, 1.0f);
        f.shared.effects.random.f[2] = math_random_float_range(-1.0f, 1.0f);
        f.shared.effects.velocity.q = f.shared.effects.random.q;
        vec_scale_to_length(f.shared.effects.velocity.f, f.shared.effects.velocity.f,
                            math_random_float_range(0.04f, 0.08f) * PER_FRAME);
        FastVecScale(f.shared.effects.point.f, vars->velocity, math_random_float_range(0.2f, 0.99f));
        FastVecAdd(f.shared.effects.velocity.f, f.shared.effects.velocity.f, f.shared.effects.point.f);
        /* The spark starts somewhere on this frame's way and flies off to the side. */
        vec_scale_to_length(f.shared.effects.point.f, vars->velocity, math_random_float_range(0.0f, 1.0f) * speed);
        FastVecAdd(f.shared.effects.point.f, f.shared.effects.point.f, moby->position);
        part_spawn_burst(moby->position, f.shared.effects.velocity.f, 7, 127, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f,
                         -0.0004f, 0.0f);
        f.shared.effects.random.q = 0;
        f.shared.effects.random.f[2] = 0.01f;
        matrix_mul_vec3(f.shared.effects.random.f, f.shared.effects.random.f, moby->rot_rows);
        math_apply_axis_rotation_to_quat(f.shared.effects.random.f, f.shared.effects.random.f, moby->rot_rows,
                                         math_random_angle());
        if (func_001163B0() & 1) {
            part_spawn_trailing_spark(f.shared.effects.point.f, f.shared.effects.random.f, 0x4F007FFF, 0x1FFFFFFF, 13,
                                      1, 25000.0f);
        }
    }
    make_hit_descriptor(&f.shared.hit, vars->owner, 0x10001, vars->damage, vars->velocity);
    f.shared.hit.source_class = (u16)moby->oclass;
    /* It pushes away from the owner. */
    FastVecSub(f.shared.hit.push, moby->position, vars->owner->position);
    f.shared.hit.push[2] = 0.0f;
    vec_scale_to_length(f.shared.hit.push, f.shared.hit.push, 1.6666667f);
    f.shared.hit.push[3] = HIT_PUSH_W;
    f.shared.hit.has_push |= 1;
    f.shared.hit.kind = 4;
    has_hit = CollLine(moby->position, f.next_position, 0, moby, &f.shared.hit);
    if (has_hit || coll_test_point(moby->position, 1, moby, 0.3f) || math_fast_float_d(&vars->timer)) {
        hit_moby = g_collision_hit_object;
        if (hit_moby) {
            if (hit_moby == vars->owner) {
                qcopy(moby->position, f.next_position);
                return;
            }
            if (hit_moby->oclass != NO_HIT_CLASS) {
                coll_process_hit(moby->position, 0, vars->owner, &f.shared.hit, 0.5f);
            }
            /* KEPT: the calls stand in both branches: with shared ones the compiler joins the ends of the branches. */
            SpawnExplosionEffects(moby, g_default_particle_vec, 0, 0.0f, 0.0f, 0, 2, 10, 0.0f, 0.0f, 9.0f, 0.666f, -1,
                                  0.0f, 0, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, moby);
            moby_mark_spawned(moby);
        } else {
            SpawnExplosionEffects(moby, g_default_particle_vec, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f, -1,
                                  0.0f, 0, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, moby);
            moby_mark_spawned(moby);
        }
    } else {
        qcopy(moby->position, f.next_position);
    }
}
