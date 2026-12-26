#include "common.h"
#include "enums/cheat.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/audio.h"

/*
 * func_003136D0, the nanotech ball update (RAC1 nanotech_ball_update_us2). It has a unit of its own
 * because PAL and USA v2.00 have func_003146C0 but not this function, and its jump table must not
 * reach their .rodata.
 *
 * Eight initial values below are overwritten before they are read: both `c = m`, `i = 0` in the
 * state 2 block, `n = 5`, `e = 0`, `p = 0`, `old_health = 0` and `n = 0` in the fly-in arm. Each is
 * a value that local really holds at some point. They bring the function to 1024 RTL insns at gcse,
 * which sizes the PRE hash table at 513: that is what puts the four PRE registers of &v10, &v20,
 * &d->v20 and &m->rot_row2 into retail's spill slots 0x7C-0x88. 988-1003 or 1024-1039 insns all fit.
 * Without them the code is the same apart from those four slots.
 */
/* Adapted from RAC1 nanotech_ball_update_us2 (OpenRAC/rac1-decomp, GPL-3.0). */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_2D9EA0;
typedef struct Part {
    int f0;
    int f4;
    unsigned char b8;
    char p9[3];
    float fC;
    V_2D9EA0 pos;
} Part;
typedef struct Ext {
    int f0;
    union {
        struct { Moby *owner; float scale; float ang; } s;
        Vec3f a;
    } u;
    Vec3f b;
    short flight_duration;
    short frames_left;
} Ext;
typedef struct D_2D9EA0 {
    float bob_offset;
    float bob_phase;
    short h8;
    unsigned char hA;
    unsigned char pending_heals;
    Moby *owner;
    V_2D9EA0 pos;
    V_2D9EA0 v20;
    Part *slots[8];
    int f50;
    short flight_timer;
    unsigned char collected;
    unsigned char is_purple;
    short pair_timers[4];
    float pair_angles[4];
    char p70[0xC];
    int f7C;
} D_2D9EA0;
extern Vec g_nanotech_ball_axes[], g_nanotech_ball_basis_vectors[];
extern float D_001AF180_gp[] SDATA(D_001AF180);
extern char g_camera_l00_position[];
extern Moby *g_nanotech_ball_moby;
extern int g_player_stats;
extern unsigned char g_cheat_mirrored_levels[] MACRO_ADDR;
extern unsigned char g_extras_unlocked_flag;
extern int g_turret_target_moby, g_game_time;
extern int g_nanotech_special_phase __attribute__((sda)), g_nanotech_amount_alt __attribute__((sda));
extern int moby_transform_point_by_attachment(void *,void *,void *,void *);
extern int moby_is_state_six(void *), moby_is_in_selected_zone(void *);
extern void moby_set_state(void *,int,int), level_forward_value_b_us2(int);
extern float g_nanotech_base_length __attribute__((sda));
extern float g_nanotech_scale_wobble __attribute__((sda));
extern unsigned short g_nanotech_duration __attribute__((sda));
extern float g_nanotech_hero_offset __attribute__((sda));
extern float g_nanotech_hero_push __attribute__((sda));
extern int g_nanotech_life_max __attribute__((sda));
extern int g_nanotech_life_min __attribute__((sda));
extern int g_nanotech_random_value __attribute__((sda));
extern unsigned short g_nanotech_timer_init __attribute__((sda));
extern float g_nanotech_spin_step __attribute__((sda));
extern int g_nanotech_slot_phase __attribute__((sda));
extern float g_nanotech_slot_scale_alt __attribute__((sda));
extern float g_nanotech_slot_scale __attribute__((sda));
extern unsigned char g_nanotech_phase_step __attribute__((sda));
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);

extern float g_nanotech_pulse_amp __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern float math_random_signed_float_range(float, float);
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern float fast_vec_dist(void *, void *);
extern int is_nanotech_ball_target_line_clear(void *);
extern void FastVecScale(void *, void *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, float, void *);
extern int math_random_int_range(int, int);
extern void update_nanotech_ball_slot_offsets(void);
extern void gfx_register_world_draw_callback(void (*)(unsigned char *), Moby *);
extern void draw_nanotech_ball(unsigned char *);
extern float vec_distance_xy(void *, void *);
extern void emitter_get_slot_position(void *, void *, int);
extern void part_spawn_sparkles(void *);
extern int EmitFourTimedParticlePairs(void *);
extern void moby_ground_snapped_update(void *);
extern int FastDecTimer(void *);
extern void part_kill(void *);
extern void DeleteMoby(void *);
extern float IntToFloat(int);
extern float cubic_hermite_scalar(float, float, float, float, float);

/* Updates a nanotech ball. It floats around its crate, then flies to the player to heal them and disappears. */
void nanotech_ball_update_us2(Moby *moby) {
    V_2D9EA0 v0, v10, v20, v30, v40, v50, v60;
    D_2D9EA0 *ball = (D_2D9EA0 *)moby->pvars;

    switch (moby->state) {
    /* States: 0 sets up, 1 rides on the crate, 2 floats free once the crate is gone, 3 flies to
       the player and heals. In the header note above, c is crate, m is moby, d is ball, e is
       particle and p is slot_particle. */
    case 0: {
        Moby *crate = moby;
        int i;
        moby->state = 1;
        moby->flags |= 0x41;
        moby->collision = 0;
        moby->command = 0;
        crate = moby->parent;
        qcopy_nc((Vec *)moby->position, (Vec *)crate->position);
        qcopy_nc((Vec *)moby->rot, (Vec *)crate->rot);
        vec_scale_to_length(&ball->pos, (Vec *)moby->rot_rows[2], 0.5f);
        FastVecAdd(&ball->pos, &ball->pos, (Vec *)moby->position);
        *(int *)&ball->bob_offset = 0;
        ball->h8 = 0;
        ball->bob_phase = math_random_float_range(ball->bob_offset, 3.1415927f);
        ball->collected = 0;
        ball->owner = 0;
        for (i = 0; i < 4; i++) ball->pair_angles[i] = (float)math_random_int_below(0xFF);
        for (i = 0; i < 4; i++) ball->pair_timers[i] = g_nanotech_duration;
        for (i = 0; i < 8; i++) ball->slots[i] = 0;
        if (g_nanotech_ball_moby == 0) {
            euler_rotation_basis((Vec *)moby->rot_rows[0], (Vec *)moby->rot);
            g_nanotech_ball_moby = moby;
            moby->update_dist = 0xFF;
            ball->pending_heals = 0;
            vec_scale_to_length(g_nanotech_ball_axes, (Vec *)moby->rot_rows[0], g_nanotech_base_length);
            qcopy_nc(g_nanotech_ball_basis_vectors, (Vec *)moby->rot_rows[2]);
            vec_scale_to_length(&g_nanotech_ball_axes[1], (Vec *)moby->rot_rows[1], g_nanotech_base_length);
            qcopy_nc(&g_nanotech_ball_basis_vectors[1], (Vec *)moby->rot_rows[0]);
            vec_scale_to_length(&g_nanotech_ball_axes[2], (Vec *)moby->rot_rows[2], g_nanotech_base_length);
            qcopy_nc(&g_nanotech_ball_basis_vectors[2], (Vec *)moby->rot_rows[1]);
            FastVecAdd(&g_nanotech_ball_axes[3], (Vec *)moby->rot_rows[0], (Vec *)moby->rot_rows[2]);
            vec_scale_to_length(&g_nanotech_ball_axes[3], &g_nanotech_ball_axes[3], g_nanotech_base_length);
            FastVecCross(&g_nanotech_ball_basis_vectors[3], &g_nanotech_ball_axes[3], (Vec *)moby->rot_rows[1]);
            FastVecAdd(&g_nanotech_ball_axes[4], (Vec *)moby->rot_rows[0], (Vec *)moby->rot_rows[1]);
            vec_scale_to_length(&g_nanotech_ball_axes[4], &g_nanotech_ball_axes[4], g_nanotech_base_length);
            FastVecCross(&g_nanotech_ball_basis_vectors[4], &g_nanotech_ball_axes[4], (Vec *)moby->rot_rows[2]);
            FastVecSub(&g_nanotech_ball_axes[5], (Vec *)moby->rot_rows[1], (Vec *)moby->rot_rows[2]);
            vec_scale_to_length(&g_nanotech_ball_axes[5], &g_nanotech_ball_axes[5], g_nanotech_base_length);
            FastVecCross(&g_nanotech_ball_basis_vectors[5], &g_nanotech_ball_axes[5], (Vec *)moby->rot_rows[0]);
            FastVecSub(&g_nanotech_ball_axes[6], (Vec *)moby->rot_rows[0], (Vec *)moby->rot_rows[2]);
            vec_scale_to_length(&g_nanotech_ball_axes[6], &g_nanotech_ball_axes[6], g_nanotech_base_length);
            FastVecCross(&g_nanotech_ball_basis_vectors[6], &g_nanotech_ball_axes[6], (Vec *)moby->rot_rows[1]);
            FastVecSub(&g_nanotech_ball_axes[7], (Vec *)moby->rot_rows[0], (Vec *)moby->rot_rows[1]);
            vec_scale_to_length(&g_nanotech_ball_axes[7], &g_nanotech_ball_axes[7], g_nanotech_base_length);
            FastVecCross(&g_nanotech_ball_basis_vectors[7], &g_nanotech_ball_axes[7], (Vec *)moby->rot_rows[2]);
        }
        {
            float a;
            a = math_random_float_range(0.0f, 6.2831855f);
            vec_build_spherical_offset(&ball->v20, 1.0f, a, math_random_float_range(-1.5707964f, 1.5707964f));
        }
        ball->v20.w = math_random_signed_float_range(0.785398006f, 1.5707964f);
    }
    case 1: {
        Moby *crate = moby;
        qcopy_nc((Vec *)moby->position, (Vec *)moby->parent->position);
        qcopy_nc(&ball->pos, (Vec *)moby->parent->position);
        gravity_offset_position((Vec *)moby->position, &ball->pos, &ball->pos, -0.5f);
        crate = moby->parent;
        if ((signed char)crate->state < 0 || moby_is_state_six(crate) || crate == moby) {
            moby->state = 2;
            ball->f50 = 0;
        }
    }
    case 2:
        if (moby->state == 2) {
            int i = 0;
            qcopy_nc(&ball->pos, (Vec *)moby->position);
            gravity_offset_position((Vec *)moby->position, &ball->pos, &ball->pos, -0.5f);
            moby_ground_snapped_update(moby);
            for (i = 0; i < 8; i++) {
                if (ball->slots[i] != 0) {
                    Ext *particle_vars = (Ext *)(ball->slots[i] + 1);
                    particle_vars->u.s.scale = g_nanotech_scale_wobble * FastSin(particle_vars->u.s.ang) + g_nanotech_base_length;
                    particle_vars->u.s.ang = FastAddRotations(particle_vars->u.s.ang, D_001AF180_gp[i]);
                }
            }
        }
        {
            Hero *hero = &g_hero;
            int max_health = g_player_stats;
            if (hero->vehicle_mode == HERO_AS_CLANK) max_health = 4;
            if (moby->state != 1 && g_nanotech_ball_moby != 0 && (D_2D9EA0 *)g_nanotech_ball_moby->pvars != 0 && hero->health.hp != 0
                && (hero->health.hp + ((D_2D9EA0 *)g_nanotech_ball_moby->pvars)->pending_heals < max_health || (g_cheat_mirrored_levels[CHEAT_HEALTH_INVINCIBLE - CHEAT_MIRRORED_LEVELS] != 0 && hero->invulnerable_frames == 0))
                && (ball->slots[0] || ball->slots[1] || ball->slots[2] || ball->slots[3] || ball->slots[4] || ball->slots[5] || ball->slots[6] || ball->slots[7])
                && fast_vec_dist((Vec *)moby->position, g_hero.motion.pos) < 10.0f
                && is_nanotech_ball_target_line_clear(moby)) {
                int i;
                moby->state = 3;
                ((D_2D9EA0 *)g_nanotech_ball_moby->pvars)->pending_heals++;
                if (g_cheat_mirrored_levels[CHEAT_HEALTH_INVINCIBLE - CHEAT_MIRRORED_LEVELS] != 0) g_hero.invulnerable_frames = 0x258;
                ball->flight_timer = g_nanotech_timer_init;
                FastVecScale(&v30, g_hero.gravity_dir, -g_nanotech_hero_offset);
                FastVecAdd(&v30, g_hero.motion.pos, &v30);
                FastVecScale(&v0, g_hero.gravity_dir, -g_nanotech_hero_push);
                FastVecSub(&v20, &v30, (Vec *)moby->position);
                gravity_offset_position((Vec *)moby->position, &v20, &v20, 0.5f);
                FastVecCross(&v40, &v20, &v0);
                FastVecCross(&v0, &v40, &v20);
                math_apply_axis_rotation_to_quat(&v0, &v0, -1.5707964f, &v20);
                vec_scale_to_length(&v0, &v0, g_nanotech_hero_push);
                FastVecScale(&v50, &v20, 0.5f);
                for (i = 0; i < 8; i++) {
                    if (ball->slots[i] != 0) {
                        Ext *particle_vars = (Ext *)(ball->slots[i] + 1);
                        math_apply_axis_rotation_to_quat(&v10, &v0, (float)i * 0.44854968786239624f, &v20);
                        FastVecAdd(&v60, &v50, &v10);
                        {
                            Vec3f *dst = &particle_vars->u.a;
                            dst->x = v60.x;
                            dst->y = v60.y;
                            dst->z = v60.z;
                        }
                        {
                            Vec3f *dst = &particle_vars->b;
                            Vec3f *src = (Vec3f *)&ball->slots[i]->pos;
                            dst->x = src->x;
                            dst->y = src->y;
                            dst->z = src->z;
                        }
                        particle_vars->frames_left = particle_vars->flight_duration = math_random_int_range(g_nanotech_life_min, g_nanotech_life_max);
                    }
                }
            }
        }
        ball->bob_offset = g_nanotech_pulse_amp * FastSin(ball->bob_phase);
        ball->bob_phase = FastAddRotations(ball->bob_phase, g_nanotech_spin_step);
        if (g_nanotech_ball_moby == moby) update_nanotech_ball_slot_offsets();
        qcopy(&v0, (Vec *)moby->position);
        gravity_offset_position((Vec *)moby->position, &v0, &v0, -0.5f);
        v0.w = 1.0f;
        if (fast_bsphere_check(&v0, 64.0f) >= 0) {
            int i;
            int n = 5;
            gfx_register_world_draw_callback(draw_nanotech_ball, moby);
            if (10.0f < vec_distance_xy((Vec *)moby->position, g_camera_l00_position)) n = 5;
            else n = 40;
            for (i = 0; i < 8; i++) {
                Part *particle = 0;
                Part *slot_particle = 0;
                emitter_get_slot_position(moby, &v10, i);
                particle = part_spawn_bluish_fade(&v10, n, 2, 0);
                if (particle != 0) {
                    Ext *particle_vars = (Ext *)(particle + 1);
                    qcopy(&v20, (Vec *)moby->position);
                    qzero_nc(&v30);
                    if (moby->state == 1) moby_transform_point_by_attachment(moby, moby->parent, (Vec *)moby->position, &v30);
                    else if (ball->owner) {
                        moby_transform_point_by_attachment(moby, ball->owner, (Vec *)moby->position, &v30);
                        FastVecSub(&v20, &v20, &v30);
                    }
                    FastVecAdd(&v10, &v10, &v30);
                    particle_vars->b.x = particle->pos.x - v20.x;
                    particle_vars->b.y = particle->pos.y - v20.y;
                    particle_vars->b.z = particle->pos.z - v20.z;
                    if (moby->state == 2) particle_vars->u.s.owner = moby;
                    else particle_vars->u.s.owner = moby->parent;
                    if (ball->is_purple) particle->f4 = g_nanotech_special_phase;
                    else particle->f4 = g_nanotech_slot_phase;
                    particle->fC = g_nanotech_slot_scale;
                }
                slot_particle = ball->slots[i];
                if (slot_particle == 0) {
                    ball->slots[i] = part_spawn_bluish_fade(&v10, 0, 1, 0);
                    if (ball->slots[i] != 0) {
                        Ext *particle_vars = (Ext *)(ball->slots[i] + 1);
                        particle_vars->u.s.scale = g_nanotech_base_length;
                        particle_vars->u.s.ang = 0.0f;
                        ball->slots[i]->fC = g_nanotech_slot_scale_alt;
                        if (ball->is_purple) ball->slots[i]->f4 = g_nanotech_special_phase;
                        else ball->slots[i]->f4 = g_nanotech_slot_phase;
                    }
                } else {
                    qcopy_nc(&slot_particle->pos, &v10);
                    slot_particle->b8 += g_nanotech_phase_step;
                }
            }
        } else if (g_turret_target_moby || ball->owner) {
            int i;
            for (i = 0; i < 8; i++) if (ball->slots[i]) qcopy_nc(&ball->slots[i]->pos, (Vec *)moby->position);
        }
        break;
    case 3:
        if (g_nanotech_ball_moby == moby) update_nanotech_ball_slot_offsets();
        if (ball->collected != 0) {
            FastVecScale((Vec *)moby->position, g_hero.gravity_dir, -g_nanotech_hero_offset);
            FastVecAdd((Vec *)moby->position, g_hero.motion.pos, (Vec *)moby->position);
            moby->rot[3] = 0.523598849773407f;
            if (EmitFourTimedParticlePairs(moby) != 0 && math_random_int_below(5) == 0) part_spawn_sparkles(moby);
        }
        {
            Hero *hero = &g_hero;
            int max_health = g_player_stats;
            if (hero->vehicle_mode == HERO_AS_CLANK) max_health = 4;
            if (hero->health.hp == max_health && hero->invulnerable_frames != 0 && g_cheat_mirrored_levels[CHEAT_HEALTH_INVINCIBLE - CHEAT_MIRRORED_LEVELS] != 0) {
                int r = g_nanotech_random_value;
                if (ball->flight_timer < r) {
                    int i;
                    ball->flight_timer = r;
                    for (i = 0; i < 4; i++) ball->pair_timers[i]++;
                }
            }
        }
        if (FastDecTimer(&ball->flight_timer)) {
            int i;
            for (i = 0; i < 8; i++) {
                if (ball->slots[i] != 0) {
                    part_kill(ball->slots[i]);
                    ball->slots[i] = 0;
                }
            }
            if (g_nanotech_ball_moby == moby) moby->state = 4;
            else DeleteMoby(moby);
        } else {
            int i;
            FastVecScale(&v20, g_hero.gravity_dir, -g_nanotech_hero_offset);
            FastVecAdd(&v20, g_hero.motion.pos, &v20);
            for (i = 0; i < 8; i++) {
                Part *particle = ball->slots[i];
                Ext *particle_vars;
                if (particle == 0) continue;
                particle_vars = (Ext *)(particle + 1);
                if (FastDecTimer(&particle_vars->frames_left)) {
                    if (ball->collected == 0) {
                        Hero *hero = &g_hero;
                        int max_health = g_player_stats;
                        int old_health = 0;
                        if (hero->vehicle_mode == HERO_AS_CLANK) max_health = 4;
                        old_health = hero->health.hp;
                        if (hero->health.hp != 0) {
                            int amount = 1;
                            if (g_extras_unlocked_flag) amount = g_nanotech_amount_alt;
                            if (ball->is_purple) {
                                int t = hero->health.hp + amount * 4;
                                hero->health.hp = (max_health < t) ? max_health : t;
                            } else {
                                int t = hero->health.hp + amount;
                                hero->health.hp = (max_health < t) ? max_health : t;
                            }
                            if (old_health != g_hero.health.hp) level_forward_value_b_us2(0x168);
                        }
                        {
                            D_2D9EA0 *o = (D_2D9EA0 *)g_nanotech_ball_moby->pvars;
                            o->pending_heals--;
                            if ((signed char)o->pending_heals < 0) o->pending_heals = 0;
                        }
                        if (ball->is_purple) snd_play_from_class_bank(1, 0x20, moby, MOBY_CLASS_PURPLE_NANOTECH_CRATE);
                        else snd_play_from_class_bank(1, 0x20, moby, MOBY_CLASS_NANOTECH_CRATE);
                        ball->collected = 1;
                    }
                    part_kill(particle);
                    ball->slots[i] = 0;
                } else {
                    float t;
                    float time_left_fraction;
                    Part *n = 0;
                    V_2D9EA0 *trail_end = &v40;
                    {
                        qcopy(trail_end, &particle->pos);
                    }
                    time_left_fraction = IntToFloat(particle_vars->flight_duration);
                    time_left_fraction = (float)particle_vars->frames_left / time_left_fraction;
                    {
                        Vec3f *src = &particle_vars->b;
                        v10.x = src->x;
                        v10.y = src->y;
                        v10.z = src->z;
                    }
                    v10.w = 0.0f;
                    t = 1.0f - time_left_fraction;
                    v0.x = v10.x - particle_vars->u.a.x;
                    v0.y = v10.y - particle_vars->u.a.y;
                    v0.z = v10.z - particle_vars->u.a.z;
                    v30.x = v20.x - particle_vars->u.a.x;
                    v30.y = v20.y - particle_vars->u.a.y;
                    v30.z = v20.z - particle_vars->u.a.z;
                    particle->pos.x = cubic_hermite_scalar(v0.x, v10.x, v20.x, v30.x, t);
                    particle->pos.y = cubic_hermite_scalar(v0.y, v10.y, v20.y, v30.y, t);
                    particle->pos.z = cubic_hermite_scalar(v0.z, v10.z, v20.z, v30.z, t);
                    v50.x = math_random_signed_float_range(0.0f, 0.00999999978f) + particle->pos.x;
                    v50.y = math_random_signed_float_range(0.0f, 0.00999999978f) + particle->pos.y;
                    v50.z = math_random_signed_float_range(0.0f, 0.00999999978f) + particle->pos.z;
                    n = part_spawn_bluish_fade(&v50, 0x14, 0, 0);
                    if (n != 0) {
                        if (ball->is_purple) n->f4 = g_nanotech_special_phase;
                        else n->f4 = g_nanotech_slot_phase;
                        n->fC = g_nanotech_slot_scale;
                    }
                    FastVecAdd(&v40, &particle->pos, &v40);
                    FastVecScale(&v40, &v40, 0.5f);
                    v50.x = math_random_signed_float_range(0.0f, 0.00999999978f) + v40.x;
                    v50.y = math_random_signed_float_range(0.0f, 0.00999999978f) + v40.y;
                    v50.z = math_random_signed_float_range(0.0f, 0.00999999978f) + v40.z;
                    n = part_spawn_bluish_fade(&v50, 0x14, 0, 0);
                    if (n != 0) {
                        if (ball->is_purple) n->f4 = g_nanotech_special_phase;
                        else n->f4 = g_nanotech_slot_phase;
                        n->fC = g_nanotech_slot_scale;
                    }
                }
            }
        }
        break;
    case 4:
        if (g_nanotech_ball_moby == moby) update_nanotech_ball_slot_offsets();
        break;
    case 5:
        if ((g_game_time & 1) && moby_is_in_selected_zone((Vec *)moby->position)) moby_set_state(moby, 2, -1);
        break;
    }
}
