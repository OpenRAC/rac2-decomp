#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/audio.h"
#include "structs/camera.h"

/* mining_vehicle_update_pal, the PAL copy of mining_vehicle_update: the same hover-vehicle update, where
   the per-frame float steps and timers are scaled for 50 Hz. g_mining_hit_cooldown is read as a word here,
   since the scale needs its whole value. Same profile as the template's unit (config/cflags.txt). */

typedef struct VehicleVars VehicleVars;

/* The vehicle moby: only the fields this update touches. */

/* Its instance data (moby + 0x68). */
struct VehicleVars {
    float vel[4];             /* 0x00 */
    u8 pad10[0x10];
    float roll;               /* 0x20 */
    float pitch;              /* 0x24 */
    float yaw;                /* 0x28 */
    u8 pad2c[4];
    float home[4];            /* 0x30 */
    u8 pad40[8];
    float bob_phase;           /* 0x48 */
    float bob_offset;          /* 0x4c */
    float sway[2];            /* 0x50 */
    float last_z;              /* 0x58 */
    float throttle;           /* 0x5c */
    float health;             /* 0x60 */
    u8 pad64[4];
    float f68;                /* 0x68 */
    struct Moby *f6c;                  /* 0x6c */
    u8 pad70[4];
    void *f74;                /* 0x74 */
    float power;              /* 0x78 */
    s16 timer7c;              /* 0x7c */
    u8 pad7e[0x0a];
    s16 timer88;              /* 0x88 */
    u8 mode8a;                /* 0x8a */
    u8 hit_cooldown;           /* 0x8b */
    s16 f8c;                  /* 0x8c */
    u8 pad8e[2];
    u8 flash[7];              /* 0x90 */
    u8 flash_rgb[3];           /* 0x97 */
    u8 pad9a[6];
    u8 *last_hit;              /* 0xa0 */
    s32 fa4;                  /* 0xa4 */
    s32 fa8;                  /* 0xa8 */
    u8 padac[4];
    struct {
        u8 hdr[0x10];
        float mtx[3][4];
    } rotor[3];               /* 0xb0 */
    float angle[3];           /* 0x170 */
    float f17c;               /* 0x17c */
    float rate[3];            /* 0x180 */
    s32 sound;                /* 0x18c */
    s32 f190;                 /* 0x190 */
    s32 f194;                 /* 0x194 */
    u8 pad198[4];
    s32 f19c;                 /* 0x19c */
    u8 pad1a0[4];
    s32 fx1a4;                /* 0x1a4 */
    s32 fx1a8;                /* 0x1a8 */
    s32 fx1ac;                /* 0x1ac */
    s32 fx1b0;                /* 0x1b0 */
    s32 fx1b4;                /* 0x1b4 */
    u8 pad1b8[8];
    float trail[4];           /* 0x1c0 */
};

extern s32 g_current_game_mode_l08;
extern float g_mining_vehicle_class_scale __attribute__((sda));
extern s32 g_mining_hit_cooldown __attribute__((sda));
extern void gfx_start_color_fade_pal(u8 *, u8 *);
extern void gfx_update_color_fade_pal(u8 *, u8 *);
extern void moby_set_group_flags(s32, s32, s32, s32);

extern float g_mining_vehicle_spin_rate __attribute__((sda));
extern float g_mining_vehicle_sway_strength __attribute__((sda));
extern float g_mining_vehicle_player_range __attribute__((sda));
extern float g_mining_vehicle_bob_amplitude __attribute__((sda));
extern float g_mining_vehicle_bob_speed __attribute__((sda));
extern float g_mining_vehicle_sway_angle __attribute__((sda));
extern float g_mining_vehicle_sway_scale_x __attribute__((sda));
extern float g_mining_vehicle_sway_scale_y __attribute__((sda));
extern float g_mining_vehicle_turn_rate __attribute__((sda));
extern float g_mining_vehicle_drag_a __attribute__((sda));
extern float g_mining_vehicle_vertical_damping __attribute__((sda));
extern float g_mining_vehicle_push_scale __attribute__((sda));
extern float g_mining_vehicle_max_speed __attribute__((sda));
extern float g_mining_vehicle_hover_height_high __attribute__((sda));
extern float g_mining_vehicle_hover_spring __attribute__((sda));
extern float g_mining_vehicle_collision_radius __attribute__((sda));
extern s32 g_mining_vehicle_hero_animation __attribute__((sda));
extern s32 g_mining_vehicle_current_animation __attribute__((sda));
extern float g_mining_vehicle_gravity __attribute__((sda));
extern float g_mining_vehicle_drag_b __attribute__((sda));
extern float g_mining_vehicle_drag_c __attribute__((sda));
extern float g_mining_vehicle_bank_damping __attribute__((sda));
extern float g_mining_vehicle_bank_scale __attribute__((sda));
extern float g_mining_vehicle_throttle_scale __attribute__((sda));
extern float g_mining_vehicle_turn_push __attribute__((sda));
extern float g_mining_vehicle_bank_throttle_mix __attribute__((sda));
extern float g_mining_vehicle_pitch_scale __attribute__((sda));
extern float g_mining_vehicle_input_pitch_scale __attribute__((sda));
extern float g_mining_vehicle_steer_blend __attribute__((sda));
extern float g_mining_vehicle_accel_rate __attribute__((sda));
extern float g_mining_vehicle_brake_strength __attribute__((sda));
extern float g_mining_vehicle_hit_radius_a __attribute__((sda));
extern float g_mining_vehicle_reach_a __attribute__((sda));
extern float g_mining_vehicle_reach_b __attribute__((sda));
extern float g_mining_vehicle_reach_c __attribute__((sda));
extern float g_mining_vehicle_hit_radius_b __attribute__((sda));
extern float g_mining_vehicle_ground_offset __attribute__((sda));
extern float g_mining_vehicle_speed_limit __attribute__((sda));
extern float g_mining_vehicle_max_health_a __attribute__((sda));
extern float g_mining_vehicle_max_health_b __attribute__((sda));
extern float g_mining_vehicle_max_health_c __attribute__((sda));
extern float g_mining_vehicle_time_scale __attribute__((sda));
extern float g_mining_vehicle_power_decrease __attribute__((sda));
extern float g_mining_vehicle_power_increase __attribute__((sda));
extern float g_mining_vehicle_hover_height_low __attribute__((sda));
extern float g_mining_vehicle_hover_height_mid __attribute__((sda));
extern float g_mining_vehicle_hover_extra __attribute__((sda));
extern float g_mining_vehicle_tilt_scale __attribute__((sda));
extern float g_mining_vehicle_side_scale __attribute__((sda));
extern s32 g_mining_vehicle_trail_fade_near __attribute__((sda));
extern s32 g_mining_vehicle_trail_fade_far __attribute__((sda));
extern s32 g_mining_vehicle_timer_max __attribute__((sda));
extern float g_mining_vehicle_ring_param_c __attribute__((sda));
extern float g_mining_vehicle_ring_param_a __attribute__((sda));
extern float g_mining_vehicle_ring_param_b __attribute__((sda));
extern s32 g_mining_vehicle_ring_color __attribute__((sda));
extern float g_mining_vehicle_ring_speed __attribute__((sda));
extern float g_mining_vehicle_ring_rise __attribute__((sda));
extern float g_mining_vehicle_dust_param_c __attribute__((sda));
extern float g_mining_vehicle_dust_param_a __attribute__((sda));
extern float g_mining_vehicle_dust_param_b __attribute__((sda));
extern s32 g_mining_hit_ring_param_a __attribute__((sda));
extern float g_mining_hit_vec_y __attribute__((sda));
extern float g_mining_hit_vec_z __attribute__((sda));
extern float g_mining_hit_float_c __attribute__((sda));
extern float g_mining_hit_float_d __attribute__((sda));
extern float g_mining_hit_float_e __attribute__((sda));
extern s32 g_mining_hit_ring_param_b __attribute__((sda));
extern float g_mining_hit_float_f __attribute__((sda));
extern float g_mining_hit_float_g __attribute__((sda));
extern float g_mining_trail_param_a __attribute__((sda));
extern float g_mining_trail_param_b __attribute__((sda));
extern s32 g_current_map_index;
extern u8 g_sound_state[];
typedef struct {
    u8 pad00[0x74];
    u8 active;
    u8 pad75[0x13];
    Moby *owner;
} EffectSlot;
extern CollisionHit g_collision_hit_l08;
extern CameraSystem g_camera_l08;
extern float g_hud_bar_threshold_l08[] __attribute__((sda));
extern void DrawLevelStatusHud_any(void);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern s32 ui_set_hook_pal(s32, void *, s32);
extern s32 hero_set_move_state_l08_pal(s32, s32);
extern void set_hero_animation_pal(s32, s32, float);
extern void moby_mark_in_range(void *);
extern void part_spawn_ring_pal(void *, void *, s32, float, float, float, float, float, float);
extern int coll_process_hit(void *, s32, void *, void *, float);
extern void vehicle_end_ride_pal(void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, s32, s32, s32, float, float, float, float,
                          s32, float, s32, s32, s32, s32, s32);
extern void *part_spawn_attached_effect(void *, void *);
extern s32 part_fill_effect_record_pal(void *, s32, s32, void *, float, float);
/* An effect record (0x70 bytes) still owned by this moby and active. */
#define EFFECT(i) ((EffectSlot *)(g_sound_state + (i) * 0x70))
#define EFFECT_LIVE(i) (EFFECT(i)->owner == moby && EFFECT(i)->active)

/* Update the rideable hovering vehicle and its player-control state. */
/* Updates the Mining Vehicle (moby class 3823): it lets the hero board and drive it, handles steering, boost, effects and sounds, and drops the hero off when the ride ends (PAL: 50 Hz timings). */
void mining_vehicle_update_pal(Moby *moby)
{
    VehicleVars *p = moby->pvars;
    s32 fresh;
    float inputTurn, inputThrottle, inputPitch, inputBrake, inputStrafe;
    /* basis: the ground-aligned matrix (rows x, y, normal, zero translation); its rows
     * are reused below as the probe point, its offset and the contact normal. */
    float forward[4], thrust[4], nextPos[4], basis[4][4], angles[4], scratch[16];

    if (g_current_game_mode_l08 == 2 || g_hero.state.current == HERO_STATE_CUTSCENE) {
        moby->in_view = 0;
        moby->flags |= 1;
        return;
    }
    moby->in_view = 1;
    moby->flags &= 0xfffe;
    if (fast_dec_byte_timer(&p->hit_cooldown))
        p->last_hit = 0;
    if (moby->state) {
        Impact *hit;
        Moby *target;
        moby->position[2] = p->last_z;
        hit = moby_get_hit(moby, 1, 0);
        if (hit && (target = hit->source)) {
            s32 kind = target->oclass;
            if (kind != MOBY_CLASS_MINING_VEHICLE && kind != 0x942 && kind != MOBY_CLASS_MUTANT_SANDFLY &&
                (target != p->last_hit || !p->hit_cooldown)) {
                p->flash_rgb[0] = 0xd2;
                p->flash_rgb[1] = 0xd2;
                p->flash_rgb[2] = 0xd2;
                gfx_start_color_fade_pal(moby, p->flash);
                p->health -= hit->damage;
                g_hero.ship_hp = p->health;
                if (p->health <= 0.0f)
                    moby->state = 5;
                p->last_hit = hit->source;
                p->hit_cooldown = (g_mining_hit_cooldown * 5 + 2) / 6;
            }
        }
        moby->hit_slot = 0xff;
    } else {
        p->last_z = moby->position[2];
    }
    gfx_update_color_fade_pal(moby, p->flash);
    moby->scale = moby->pclass->scale * g_mining_vehicle_class_scale;
    if (g_hero.ship_moby == moby && moby->state)
        g_hero.ship_hp_percent = (s32)(g_hero.ship_hp / g_hero.ship_hp_max * 200.0f);
    else
        g_hero.ship_hp_percent = 200;
    fresh = 0;
    if (p->sound != -1)
        moby_set_group_flags(p->sound, -1, -1, 1);
    switch (moby->state) {
    case 0:
        if (moby->next_seq)
            anim_start_blended_pal(moby, 0, 0, 10);
        if (!p->rotor[0].hdr[1]) {
            s32 j;
            for (j = 0; j < 3; j++)
                AttachManipulator(moby, j + 2, &p->rotor[j]);
        }
        p->fa4 = 0;
        p->fa8 = 255;
        qcopy(p->home, moby->position);
        qzero(p->vel);
        switch (g_current_map_index) {
        case LEVEL_TABORA:
            g_hero.ship_hp_max = g_mining_vehicle_max_health_b;
            break;
        case LEVEL_GRELBIN:
            g_hero.ship_hp_max = g_mining_vehicle_max_health_c;
            break;
        default:
            g_hero.ship_hp_max = g_mining_vehicle_max_health_a;
            break;
        }
        p->health = g_hero.ship_hp_max;
        g_hero.ship_hp = p->health;
        p->f74 = 0;
        moby->state = 1;
        p->fx1a4 = -1;
        p->power = 0.0f;
        p->fx1ac = 0;
        p->fx1b0 = 0;
        break;
    case 1:
        if (g_hero.state.current != HERO_STATE_VISIBOMB && g_hero.state.current != HERO_STATE_HURT &&
            g_hero.state.current != HERO_STATE_DYING && g_hero.state.current != HERO_STATE_STAND_STILL &&
            g_hero.state.control_mode != HERO_MODE_FALL && g_hero.state.control_mode != HERO_MODE_JUMP &&
            g_hero.state.control_mode != HERO_MODE_LEDGE && g_hero.state.control_mode < 13 &&
            g_hero.state.control_mode != HERO_MODE_HURT && g_hero.state.control_mode != HERO_MODE_PUSHBACK &&
            g_hero.state.control_mode != HERO_MODE_SLIDE && g_hero.state.control_mode != HERO_MODE_GLIDE &&
            g_hero.state.current != HERO_STATE_APPROACH_TARGET_POSE && g_hero.health.hp > 0 &&
            g_current_game_mode_l08 == 0 && g_hero.grounded_frames &&
            (!g_hero.ground_moby || (g_hero.ground_moby->oclass != MOBY_CLASS_TELEPORTER_3 &&
                                    g_hero.ground_moby->oclass != MOBY_CLASS_TELEPORTER)) &&
            moby_bounds_distance(moby, g_hero.moby) < g_mining_vehicle_player_range &&
            g_hero.state.current != HERO_STATE_RIDE) {
            s32 ready = TryClaimNotice(7, 0x12ea, 1) != 0;
            if ((g_pad_state.pressed & PAD_TRIANGLE) && ready) {
                p->f190 = 0;
                fresh = 1;
                ui_set_hook_pal(0, DrawLevelStatusHud_any, 1);
                script_queue_keyed_request(p->f194, p->f19c);
                hero_set_move_state_l08_pal(HERO_STATE_RIDE, 0);
                set_hero_animation_pal(g_mining_vehicle_hero_animation, 0, 15.0f);
                qcopy(g_hero.motion.rot, moby->rot);
                qcopy(g_hero.motion.pos, moby->position);
                g_hero.ship_moby = moby;
                moby->state = 3;
                if (p->fx1b4 != -1 && EFFECT_LIVE(p->fx1b4))
                    snd_stop_voice(p->fx1b4);
                p->fx1b4 = -1;
                (((Moby *)g_hero.moby))->ray_collision = -1;
                g_hero.hide_hero = 1;
            }
        }
        if (!EFFECT_LIVE(p->fx1b4))
            p->fx1b4 = snd_play_from_class_bank(9, 4, moby, 0x85c);
        /* Activation continues through the control/movement path this frame. */
    case 3:
        moby->collision = 0;
        FastDecTimer(&p->timer7c);
        inputStrafe = inputBrake = inputPitch = inputThrottle = inputTurn = 0.0f;
        if (moby->state == 3) {
            g_hero.hide_hero = 1;
            if (g_pad_state.held & PAD_SQUARE) {
                if ((moby->seq < 1 || moby->seq > 3) && moby->next_seq != 1 && moby->next_seq != 2 &&
                    moby->next_seq != 3) {
                    if (moby->next_seq != 1)
                        anim_start_blended_pal(moby, 1, 0, 10);
                } else if (moby->anim_flags & 2) {
                    if (moby->seq == 1) {
                        if (moby->next_seq != 2)
                            anim_start_blended_pal(moby, 2, 0, 10);
                    } else if (moby->next_seq == 3 || moby->next_seq == 0) {
                        if (moby->next_seq != 1)
                            anim_start_blended_pal(moby, 1, 0, 10);
                    }
                }
                p->power -= g_mining_vehicle_power_decrease * 1.2f;
                if (!math_random_int_below(9) || (g_pad_state.pressed & PAD_SQUARE))
                    moby_mark_in_range(moby);
            } else {
                if (moby->anim_flags & 2) {
                    if ((moby->seq >= 1 && moby->seq <= 2) ||
                        moby->next_seq == 1 || moby->next_seq == 2) {
                        if (moby->next_seq != 3)
                            anim_start_blended_pal(moby, 3, 0, 10);
                    } else if (moby->next_seq) {
                        anim_start_blended_pal(moby, 0, 0, 10);
                    }
                }
                p->power += g_mining_vehicle_power_increase * 1.2f;
            }
            if (g_mining_vehicle_current_animation != g_mining_vehicle_hero_animation && g_mining_vehicle_hero_animation != -1)
                set_hero_animation_pal(g_mining_vehicle_hero_animation, 0, 15.0f);
            vehicle_read_controls(&inputTurn, &inputThrottle, &inputPitch, &inputBrake, &inputStrafe);
            inputTurn *= p->power;
        } else {
            p->power -= g_mining_vehicle_power_decrease * 1.2f;
            if (moby->anim_flags & 2) {
                if ((moby->seq >= 1 && moby->seq <= 2) ||
                    moby->next_seq == 1 || moby->next_seq == 2) {
                    if (moby->next_seq != 3)
                        anim_start_blended_pal(moby, 3, 0, 2);
                } else if (moby->next_seq) {
                    anim_start_blended_pal(moby, 0, 0, 2);
                }
            }
        }
        if (p->power > 1.0f)
            p->power = 1.0f;
        else if (p->power < 0.0f)
            p->power = 0.0f;
        {
            float sign = 1.0f;
            float hoverHeight, rate, speed, speedMax, steer, turn, turnRad, bank;
            float turnFactor, damping, push, acceleration, spin, strength, height;
            float *angle, *rates;
            s32 special, grounded, collision;

            inputThrottle *= p->power;
            inputBrake += 1.0f - p->power;
            inputStrafe *= p->power;
            hoverHeight = g_mining_vehicle_hover_height_high * p->power + g_mining_vehicle_hover_height_low * (1.0f - p->power);
            if (moby->state == 3)
                hoverHeight = g_mining_vehicle_hover_height_high * p->power + g_mining_vehicle_hover_height_mid * (1.0f - p->power);
            p->throttle = inputThrottle;
            inputPitch *= DEG(1);
            inputPitch *= g_mining_vehicle_input_pitch_scale;
            speed = FastVecLength(p) * p->power;
            speedMax = g_mining_vehicle_max_speed * PAL_SPEED(PER_SEC(1));
            rate = g_mining_vehicle_accel_rate * PAL_SPEED(PER_SEC(1));
            steer = (speed < rate ? speed : rate) / rate * g_mining_vehicle_steer_blend + (1.0f - g_mining_vehicle_steer_blend) +
                    g_mining_vehicle_hover_extra * (1.0f - p->power);
            turn = inputTurn * steer * PAL_SPEED(DEG_PER_SEC(1));
            p->yaw = FastAddRotations(p->yaw, g_mining_vehicle_turn_rate * turn);
            turnRad = inputTurn * DEG(1);
            bank = g_mining_vehicle_bank_scale * turnRad;
            bank *= p->power;
            bank *= g_mining_vehicle_bank_throttle_mix * inputThrottle + (1.0f - g_mining_vehicle_bank_throttle_mix);
            bank -= moby->rot[0];
            bank *= g_mining_vehicle_bank_damping;
            p->roll += bank;
            forward[0] = FastCos(p->yaw);
            forward[1] = FastSin(p->yaw);
            forward[2] = 0.0f;
            if (inputThrottle < 0.0f)
                inputThrottle *= g_mining_vehicle_throttle_scale;
            if (inputThrottle < 0.0f)
                sign = -1.0f;
            turnFactor = math_fabs(inputTurn), damping = IntegerPower(2, (speedMax - speed) / speedMax);
            push = inputThrottle + g_mining_vehicle_turn_push * turnFactor * sign;
            push *= PAL_ACCEL(PER_SEC_SQ(1));
            push *= g_mining_vehicle_push_scale;
            acceleration = push * damping;
            spin = p->power * PAL_SPEED(DEG_PER_SEC(1));
            p->rate[0] = spin * g_mining_vehicle_spin_rate;
            strength = g_mining_vehicle_sway_strength * PAL_SPEED(DEG_PER_SEC(1));
            rates = p->rate;
            angle = p->angle;
            {
                s32 k;
                for (k = 1; k < 3; k++) {
                    float t = speed / speedMax + inputThrottle;
                    float x;
                    if (!(k & 1))
                        x = t - inputTurn;
                    else
                        x = t + inputTurn;
                    x = x * strength * 0.5f;
                    if (k & 1)
                        x = -x;
                    p->rate[k] = x;
                }
            }
            {
                s32 k;
                for (k = 0; k < 3; k++) {
                    angle[k] = FastAddRotations(angle[k], rates[k]);
                    build_axis_rotation_quaternion(p->rotor[k].mtx, k == 0 ? 2 : 0, angle[k]);
                }
            }
            FastVecAdd(nextPos, moby->position, p->vel);
            height = coll_probe_ground_height_below(nextPos, 0, 0.5f);
            special = 0;
            if (GetCollHitMaterial() == 1 || GetCollHitMaterial() == 11)
                special = 1;
            if (moby->position[2] < height + hoverHeight + 0.3f && special)
                moby->state = 5;
            grounded = 1;
            p->vel[2] -= g_mining_vehicle_gravity * PAL_ACCEL(PER_SEC_SQ(1));
            if (height != 0.0f) {
                vec_scale_to_length(basis[2], g_collision_hit_l08.normal.f, 1.0f);
                FastVecCross(basis[1], moby->rot_rows, basis[2]);
                FastVecCross(basis[0], basis[1], basis[2]);
                qzero_nc(basis[3]);
                mat_get_euler_angles(basis, angles);
                {
                    float tilt = inputPitch * 0.5f;
                    p->pitch = FastAddRotations(p->pitch,
                        fast_subtract_rotations(FastAddRotations(-angles[1], tilt * (g_mining_vehicle_tilt_scale * (p->power + 1.0f))),
                                      p->pitch) * g_mining_vehicle_pitch_scale);
                }
                if (nextPos[2] < height + hoverHeight + 0.2f) {
                    grounded = 0;
                    if (nextPos[2] + 0.1f < height || special) {
                        nextPos[2] = height;
                        FastVecScale(p, p, g_mining_vehicle_drag_c);
                    }
                    p->vel[2] += ((height + hoverHeight - nextPos[2]) * g_mining_vehicle_hover_spring - p->vel[2]) *
                                 g_mining_vehicle_hover_spring;
                    if (inputBrake > 0.0f) {
                        float brake = 1.0f - g_mining_vehicle_brake_strength * inputBrake;
                        p->vel[0] *= brake;
                        p->vel[1] *= brake;
                    }
                    FastVecScale(p, p, g_mining_vehicle_drag_a);
                    matrix_from_basis_rows(scratch, moby->rot_rows);
                    transform_vector(p, p, scratch);
                    p->vel[1] *= g_mining_vehicle_vertical_damping;
                    matrix_mul_vec3(p, p, moby->rot_rows);
                }
                vec_scale_to_length(thrust, moby->rot_rows, acceleration);
                if (p->pitch < -DEG(45)) {
                    if (thrust[2] > 0.0f)
                        thrust[2] = 0.0f;
                    vec_scale_to_length(thrust, thrust, acceleration);
                } else {
                    float climb = g_mining_vehicle_gravity * PAL_ACCEL(PER_SEC_SQ(0.25f));
                    if (thrust[2] > climb)
                        thrust[2] = climb;
                    vec_scale_to_length(thrust, thrust, acceleration);
                }
                {
                    float side = inputStrafe * PAL_ACCEL(PER_SEC_SQ(1));
                    vec_scale_to_length(scratch, moby->rot_rows[1], g_mining_vehicle_side_scale * side * p->power);
                }
                FastVecAdd(thrust, thrust, scratch);
                FastVecAdd(p, p, thrust);
            }
            qcopy(moby->position, nextPos);
            moby_transform_joint_to_world(moby, 0, basis[0]);
            basis[0][2] += g_mining_vehicle_collision_radius - g_mining_vehicle_hover_height_low;
            FastVecSub(basis[1], moby->position, basis[0]);
            moby->collision = 0;
            collision = coll_process_triangles(basis[0], g_mining_vehicle_collision_radius);
            if (!collision) {
                if (g_current_map_index == LEVEL_GRELBIN) {
                    s32 saved = (s32)(((Moby *)g_hero.moby))->collision;
                    (((Moby *)g_hero.moby))->collision = 0;
                    collision = coll_test_point(basis[0], 0, moby, g_mining_vehicle_collision_radius);
                    (((Moby *)g_hero.moby))->collision = saved;
                } else {
                    collision = coll_test_point(basis[0], 2, moby, g_mining_vehicle_collision_radius);
                }
            }
            moby->collision = moby->pclass->collision;
            if (collision) {
                if (GetCollHitMaterial() == 1 || GetCollHitMaterial() == 11)
                    moby->state = 5;
                if ((Moby *)g_collision_hit_l08.moby != g_hero.moby) {
                    float give = 1.0f;
                    if (grounded) {
                        g_collision_hit_l08.pushed.f[0] -= basis[0][0];
                        g_collision_hit_l08.pushed.f[1] -= basis[0][1];
                        if (g_collision_hit_l08.pushed.f[0] < PAL_SPEED(0.05f))
                            g_collision_hit_l08.pushed.f[0] *= p->power;
                        if (g_collision_hit_l08.pushed.f[1] < PAL_SPEED(0.05f))
                            g_collision_hit_l08.pushed.f[1] *= p->power;
                        g_collision_hit_l08.pushed.f[0] += basis[0][0];
                        g_collision_hit_l08.pushed.f[1] += basis[0][1];
                    } else {
                        give = p->power;
                    }
                    FastVecAdd(moby->position, g_collision_hit_l08.pushed.f, basis[1]);
                    FastVecCross(basis[3], g_collision_hit_l08.normal.f, p);
                    FastVecCross(basis[2], basis[3], g_collision_hit_l08.normal.f);
                    vec_scale_to_length(basis[2], basis[2], 1.0f);
                    vec_scale_to_length(p, basis[2], FastVecDot(p, basis[2]) * give);
                    FastVecScale(p, p, g_mining_vehicle_drag_b);
                    if (moby->position[2] < p->f17c)
                        moby->state = 5;
                }
            }
        }
        if (moby->state == 3) {
            if (moby->position[2] < g_collision_hit_l08.point.f[2])
                g_collision_hit_l08.point.f[2] = moby->position[2];
            if (p->power < 0.98f && (g_pad_state.held & PAD_SQUARE)) {
                if (p->fx1a8 == 0) {
                    if (!p->fx1ac)
                        snd_play_from_class_bank(1, 0, moby, 0x85c);
                    p->fx1a8 = 2;
                    p->fx1ac = 12;
                } else if (p->fx1a8 == 2) {
                    if (!EFFECT_LIVE(p->fx1a4)) {
                        p->fx1a4 = snd_play_from_class_bank(2, 4, moby, 0x85c);
                        if (p->fx1b4 != -1 && EFFECT_LIVE(p->fx1b4))
                            snd_stop_voice(p->fx1b4);
                        p->fx1b4 = -1;
                    }
                }
                if (p->f68 < g_hud_bar_threshold_l08[0]) {
                    part_spawn_ring_pal(moby, g_collision_hit_l08.point.f, g_mining_hit_ring_param_a,
                        g_mining_vehicle_dust_param_a, g_mining_vehicle_dust_param_b, g_mining_vehicle_dust_param_c,
                        g_mining_vehicle_dust_param_c, g_mining_hit_vec_y, g_mining_hit_vec_z);
                    if (!math_random_int_below(11)) {
                        g_camera_l08.shake[0].amplitude = (1.0f - p->power) * 0.05f;
                        g_camera_l08.shake[0].frames = 12;
                        g_camera_l08.shake[0].frames_max = 0;
                    }
                } else {
                    part_spawn_ring_pal(moby, g_collision_hit_l08.point.f, g_mining_hit_ring_param_b,
                        g_mining_hit_float_d, g_mining_hit_float_e, g_mining_hit_float_c,
                        g_mining_hit_float_c, g_mining_hit_float_f, g_mining_hit_float_g);
                }
                if (p->fx1b4 != -1 && EFFECT_LIVE(p->fx1b4))
                    snd_stop_voice(p->fx1b4);
                p->fx1b4 = -1;
            } else if (p->fx1a8 == 2) {
                if (p->fx1a4 != -1 && EFFECT_LIVE(p->fx1a4))
                    snd_stop_voice(p->fx1a4);
                p->fx1a4 = -1;
                if (p->fx1ac == 0)
                    snd_play_from_class_bank(4, 0, moby, 0x85c);
                p->fx1a8 = 0;
                p->fx1ac = 12;
            } else if (!EFFECT_LIVE(p->fx1b4)) {
                p->fx1b4 = snd_play_from_class_bank(9, 4, moby, 0x85c);
            }
            part_spawn_ring_pal(moby, g_collision_hit_l08.point.f, g_mining_vehicle_ring_color,
                g_mining_vehicle_ring_param_a, g_mining_vehicle_ring_param_b, g_mining_vehicle_ring_param_c,
                g_mining_vehicle_ring_speed, g_mining_vehicle_ring_rise, 1.0f);
        }
        moby_transform_joint_to_world(moby, 0, basis[0]);
        basis[0][2] += g_mining_vehicle_ground_offset;
        {
            float reach = g_mining_vehicle_reach_a;
            switch (g_current_map_index) {
            case LEVEL_TABORA:
                reach = g_mining_vehicle_reach_b;
                break;
            case LEVEL_GRELBIN:
                reach = g_mining_vehicle_reach_c;
                break;
            }
            make_hit_descriptor(basis[2], moby, 0x10000, p, reach);
        }
        coll_process_hit(basis[0], 0, moby, basis[2], g_mining_vehicle_hit_radius_a);
        if (FastVecLength(p) > g_mining_vehicle_speed_limit * PAL_SPEED(PER_SEC(1))) {
            moby_transform_joint_to_world(moby, 1, scratch);
            coll_process_hit(scratch, 0, moby, basis[2], g_mining_vehicle_hit_radius_b);
        }
        if (!fresh && g_hero.ship_moby == moby && (g_pad_state.pressed & PAD_TRIANGLE)) {
            vehicle_end_ride_pal(moby);
            moby->state = 1;
            if (!EFFECT_LIVE(p->fx1b4))
                p->fx1b4 = snd_play_from_class_bank(9, 4, moby, 0x85c);
        }
        break;
    case 2:
    case 4:
    case 6:
        break;
    case 5:
        vehicle_end_ride_pal(moby);
        moby_transform_joint_to_world(moby, 0, forward);
        SpawnExplosionEffects_pal(moby, p, forward, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f,
                      1, 1, -1, 0, 0x810001);
        qcopy(moby->position, p->home);
        moby->state = 0;
        break;
    }
    p->last_z = moby->position[2];
    {
        float step = p->power * PAL_SPEED(DEG_PER_SEC(1));
        p->bob_phase = FastAddRotations(p->bob_phase, g_mining_vehicle_bob_speed * step);
    }
    p->bob_offset = FastSin(p->bob_phase) * g_mining_vehicle_bob_amplitude * p->power;
    moby->position[2] += p->bob_offset * p->power;
    {
        float k = p->power * PAL_SPEED(DEG_PER_SEC(1));
        moby_wobble(moby, p->sway, &p->sway[1], g_mining_vehicle_sway_angle * DEG(1),
                      g_mining_vehicle_sway_scale_x * k, g_mining_vehicle_sway_scale_y * k);
    }
    moby->rot[2] = p->yaw;
    moby->rot[0] = FastAddRotations(moby->rot[0], p->roll);
    moby->rot[1] = FastAddRotations(moby->rot[1], p->pitch);
    if (moby->state == 3) {
        if (g_current_map_index == LEVEL_TABORA || g_current_map_index == LEVEL_GRELBIN) {
            switch (p->mode8a) {
            case 0:
                if (p->f68 < g_hud_bar_threshold_l08[0]) {
                    p->mode8a = 1;
                    p->timer88 = 0;
                }
                break;
            case 1:
                p->timer88++;
                if (p->timer88 > (g_mining_vehicle_timer_max * 5 + 2) / 6)
                    p->timer88 = (g_mining_vehicle_timer_max * 5 + 2) / 6;
                if (p->f68 > g_hud_bar_threshold_l08[0])
                    p->mode8a = 3;
                else if (p->timer88 >= (g_mining_vehicle_timer_max * 5 + 2) / 6)
                    p->mode8a = 2;
                break;
            case 2:
                if (p->f68 > g_hud_bar_threshold_l08[0])
                    p->mode8a = 3;
                break;
            case 3:
                FastDecTimer(&p->timer88);
                if (p->f68 < g_hud_bar_threshold_l08[0])
                    p->mode8a = 1;
                else if (p->timer88 == 0)
                    p->mode8a = 0;
                break;
            }
            if (p->mode8a && p->f6c) {
                u8 *other = ((u8 **)p->f6c->pvars);
                float num = IntToFloat(*(s32 *)(other + 4));
                p->f8c =
                    FloatToInt(g_mining_vehicle_time_scale * num / ((IntToFloat(*(s32 *)other) * 60.0f * 5 + 2) / 6));
            } else {
                p->f8c = 0x200;
            }
            if (p->f6c) {
                if (!p->f74)
                    p->f74 = part_spawn_attached_effect(moby, p->f6c->position);
                else
                    moby_store_position_in_pvars(p->f74, p->f6c->position);
            } else if (p->f74) {
                DeleteMoby(p->f74);
                p->f74 = 0;
            }
        }
        vec_scale_to_length(forward, moby->rot_rows, -0.5f);
        if (forward[2] < 0.0f)
            forward[2] = 0.0f;
        forward[2] += 1.5f;
        FastVecAdd(g_hero.motion.pos, forward, moby->position);
        qcopy(g_hero.ground_point, g_hero.motion.pos);
        g_hero.ground_point[2] = moby->position[2];
        qcopy(g_hero.motion.rot, moby->rot);
    }
    moby->collision = moby->pclass->collision;
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l08.pos) < 64.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 60;
    }
    if (p->sound != -1)
        moby_set_group_flags(p->sound, -1, 0, 0);
    if (p->throttle != 0.0f) {
        if (!EFFECT_LIVE(p->fx1a4)) {
            p->fx1a4 = snd_play_from_class_bank(0, 4, moby, 0x85c);
            part_fill_effect_record_pal(moby, p->fx1a4, 0, p->trail, g_mining_trail_param_a, g_mining_trail_param_b);
        } else {
            FastVecSub(forward, moby->position, p->trail);
            forward[2] = 0.0f;
            snd_fade_looping_by_distance(moby, p->trail, g_mining_vehicle_trail_fade_near, g_mining_vehicle_trail_fade_far, FastVecLength(forward));
            if (p->fx1b4 != -1 && EFFECT_LIVE(p->fx1b4))
                snd_stop_voice(p->fx1b4);
            p->fx1b4 = -1;
        }
    } else if (p->fx1a8 != 2) {
        if (p->fx1a4 != -1 && EFFECT_LIVE(p->fx1a4))
            snd_stop_voice(p->fx1a4);
        p->fx1a4 = -1;
    }
    fast_dec_word_timer(&p->fx1ac);
}
