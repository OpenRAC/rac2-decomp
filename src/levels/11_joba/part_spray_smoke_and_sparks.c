#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/particle.h"
#include "pvars/joba_shot2.h"
#include "pvars/joba_beam_shot.h"
#include "pvars/joba_drone.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "structs/impact.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/camera.h"
#include "structs/world_quad.h"

/* Small-data unit: the bodies whose state lives at $gp-relative offsets. */

extern void joba_effect_update_particles(char *p);

extern void gfx_init_square_packet(char *p);

extern void part_spawn_random_spark_beam(char *p, float *v);

extern int g_effect_quad_color __attribute__((sda));

extern int g_joba_quad_color_base __attribute__((sda));

extern CameraSystem g_camera_l11;

extern float g_effect_offset_angle __attribute__((sda));

/* The level's script gate, read through $gp. */
extern s32 g_hollow_world_l11 __attribute__((sda));

/* The shared table of the level's live projectiles. */

/* The aiming target the level's spot checks measure against. */

extern void drone_update_lock_on(char *);

extern void drone_reset_to_idle(char *);

extern u8 *arena_get_center_point(u8 *);

extern int arena_is_point_in_inner_zone(u8 *, u8 *);

extern char *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);

extern void *part_spawn_spinning_particle(float, float, void *, void *, int, int, int, int, int, int, int);

extern float g_smoke_spray_speed_min __attribute__((sda));
extern float g_smoke_spray_speed_max __attribute__((sda));
extern float g_smoke_spray_rise_min __attribute__((sda));
extern float g_smoke_spray_rise_max __attribute__((sda));
extern float g_ground_effect_param __attribute__((sda));
extern float g_effect_size_min __attribute__((sda));
extern float g_effect_size_max __attribute__((sda));
extern int g_ground_effect_kind_a __attribute__((sda));
extern int g_ground_effect_kind_b __attribute__((sda));

/* Sprays smoke puffs and a few sparks out of a point, thrown toward the level's aim target. The mode picks the smaller puffs. */
void part_spray_smoke_and_sparks(float *center, int count, int mode)
{
    float vel[4], pos[4], axis[4], up[4], a[4], b[4], out[4];
    int i, j, sign;
    Particle *effect;
    float size, speed, angle, heading;

    FastVecSub(axis, g_camera_l11.pos, center);
    axis[2] = 0;
    up[0] = 0;
    up[1] = 0;
    up[2] = 1;
    up[3] = 1;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_effect_size_min, g_effect_size_max);
        sign = math_random_int_below(2);
        if (!sign)
            --sign;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(vel, axis, up, angle);
        speed = math_random_float_range(g_smoke_spray_speed_min, g_smoke_spray_speed_max) * (1.0f / 60.0f);
        vec_scale_to_length(vel, vel, speed);
        vel[2] = math_random_float_range(g_smoke_spray_rise_min, g_smoke_spray_rise_max) * (1.0f / 60.0f);
        qcopy(pos, center);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        if (!mode) {
            if (!(rand() & 1)) {
                FastVecScale(vel, vel, 1.5f);
                effect = part_spawn_ground_effect(pos, 60, size * 0.35f, size, g_ground_effect_kind_a, 0, sign, vel, g_ground_effect_param, 0);
                if (effect)
                    effect->draw_range = FloatToInt(4.0f) + 112;
                effect = part_spawn_ground_effect(pos, 60, size * 0.245f, size * 0.7f, g_ground_effect_kind_b, 1, -sign, vel, g_ground_effect_param, 0);
            } else {
                FastVecSub(a, g_camera_l11.pos, pos);
                vec_scale_to_length(a, a, speed);
                FastVecAdd(vel, vel, a);
                effect = part_spawn_ground_effect(pos, 40, size * 2.05f, size, g_ground_effect_kind_a, 0, sign, vel, g_ground_effect_param, 0);
                if (effect)
                    effect->draw_range = FloatToInt(4.0f) + 112;
                effect = part_spawn_ground_effect(pos, 40, size * 1.4350001f, size * 0.7f, g_ground_effect_kind_b, 1, -sign, vel, g_ground_effect_param, 0);
            }
        } else {
            if (!(rand() & 1)) {
                FastVecScale(vel, vel, 1.5f);
                effect = part_spawn_ground_effect(pos, 60, size * 0.3f, size, g_ground_effect_kind_a, 0, sign, vel, g_ground_effect_param, 0);
                if (effect)
                    effect->draw_range = FloatToInt(4.0f) + 112;
                effect = part_spawn_ground_effect(pos, 60, size * (0.3f * 0.7f), size * 0.7f, g_ground_effect_kind_b, 1, -sign, vel, g_ground_effect_param, 0);
            } else {
                FastVecSub(a, g_camera_l11.pos, pos);
                vec_scale_to_length(a, a, speed);
                FastVecAdd(vel, vel, a);
                effect = part_spawn_ground_effect(pos, 40, size * 0.25f, size, g_ground_effect_kind_a, 0, sign, vel, g_ground_effect_param, 0);
                if (effect)
                    effect->draw_range = FloatToInt(4.0f) + 112;
                effect = part_spawn_ground_effect(pos, 40, size * 0.175f, size * 0.7f, g_ground_effect_kind_b, 1, -sign, vel, g_ground_effect_param, 0);
            }
        }
        if (effect)
            effect->draw_range = FloatToInt(4.0f) + 112;
    }
    for (j = 1; j >= 0; j--) {
        angle = math_random_float_range(-DEG(55), -DEG(80));
        heading = math_random_angle();
        vec_build_spherical_offset(a, math_random_float_range(0, 0.5f) * (1.0f / 60.0f), heading, angle);
        FastVecSub(b, g_camera_l11.pos, center);
        vec_scale_to_length(b, b, 0.15f);
        FastVecAdd(center, center, b);
        size = math_random_float_range(30000, 60000);
        out[0] = center[0] + math_random_signed_float_range(0, 0.15f);
        out[1] = center[1] + math_random_signed_float_range(0, 0.15f);
        out[2] = center[2] + math_random_signed_float_range(0, 0.15f);
        if (mode)
            part_spawn_spinning_particle(size, 0.5f, out, a, 0x4F93E5FF, 0x102434EE, math_random_int_range(10, 20), 1, -1, -1, 0);
        else
            part_spawn_spinning_particle(size, 0.5f, out, a, 0x4F93E5FF, 0x102434EE, math_random_int_range(25, 60), 1, -1, -1, 0);
    }
}

/* Rebuilds the state's offset block from its rotation and installs the next handler. */
void joba_effect_prepare_offsets(Moby *moby)
{
    JobaBeamShotVars *vars = moby->pvars;
    float rotation[4];

    vec_scale_to_length(rotation, vars->direction, 1.0f);
    math_build_axis_angle_quat(rotation, rotation, vars->angle);
    FastVecScale(vars->beam_start, vars, vars->progress);
    vec_rotate_by_quaternion(vars->beam_start, vars->beam_start, rotation);
    vars->beam_end[0] = -vars->beam_start[0];
    vars->beam_end[1] = -vars->beam_start[1];
    vars->beam_end[2] = -vars->beam_start[2];
    FastVecAdd(vars->beam_start, moby->position, vars->beam_start);
    FastVecAdd(vars->beam_end, moby->position, vars->beam_end);
    vars->angle = fast_subtract_rotations(vars->angle,
                                         g_effect_offset_angle * DEG_PER_SEC(1));
    gfx_add_draw_callback_first(joba_effect_update_particles, moby);
}

/* Aims the object's stage at the level's aim vector and dispatches the resulting packet. */
void joba_effect_spawn_quad(Moby *moby)
{
    WorldQuad pkt;
    float matrix[16];
    float quat[4];
    float point[4];
    JobaBeamShotVars *vars = moby->pvars;
    float scale;
    int parity;
    int alpha_shift;

    gfx_init_square_packet(&pkt);
    lerp_vector(point, vars->beam_start, vars->beam_end, math_random_float_range(0.0f, 1.0f));

    point[0] += math_random_float_range(-0.1f, 0.1f) * vars->progress;
    point[1] += math_random_float_range(-0.1f, 0.1f) * vars->progress;
    point[2] += math_random_float_range(-0.1f, 0.1f) * vars->progress;

    pkt.tex0 = GetEffectTextureDescriptor(0xB);
    pkt.tex1 = GS_TEX1_SMOOTH;
    pkt.clamp = 0LL;

    parity = rand();
    pkt.alpha = ((long long)((parity % 2) + 1) << 2) | 0x8000000040LL;
    alpha_shift = math_random_int_range(0x40, 0x7F) << 24;
    pkt.colors[3] = (g_effect_quad_color & 0xFFFFFF) + alpha_shift;
    pkt.colors[2] = (g_effect_quad_color & 0xFFFFFF) + alpha_shift;
    pkt.colors[1] = (g_effect_quad_color & 0xFFFFFF) + alpha_shift;
    pkt.colors[0] = (g_effect_quad_color & 0xFFFFFF) + alpha_shift;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l11.pos[0] - point[0], g_camera_l11.pos[1] - point[1]);
    quat[1] = -fast_arc_tan(vec_distance_xy(point, g_camera_l11.pos),
                             g_camera_l11.pos[2] - point[2]);
    quat[0] = math_random_angle();
    euler_to_matrix(matrix, quat);

    matrix[12] = point[0];
    matrix[13] = point[1];
    matrix[14] = point[2];
    matrix[15] = 1.0f;

    scale = math_random_float_range(0.05f, 0.15f) * vars->progress;
    FastVecScale(&pkt, &pkt, scale);
    FastVecScale(pkt.corners[1], pkt.corners[1], scale);
    FastVecScale(pkt.corners[2], pkt.corners[2], scale);
    FastVecScale(pkt.corners[3], pkt.corners[3], scale);
    draw_world_quad(&pkt, matrix, 0);

    pkt.colors[3] = (g_joba_quad_color_base & 0xFFFFFF) + alpha_shift;
    pkt.colors[2] = (g_joba_quad_color_base & 0xFFFFFF) + alpha_shift;
    pkt.colors[1] = (g_joba_quad_color_base & 0xFFFFFF) + alpha_shift;
    pkt.colors[0] = (g_joba_quad_color_base & 0xFFFFFF) + alpha_shift;

    FastVecScale(&pkt, &pkt, 0.5f);
    FastVecScale(pkt.corners[1], pkt.corners[1], 0.5f);
    FastVecScale(pkt.corners[2], pkt.corners[2], 0.5f);
    FastVecScale(pkt.corners[3], pkt.corners[3], 0.5f);
    draw_world_quad(&pkt, matrix, 0);

    part_spawn_random_spark_beam(moby, point);
}

/* The launcher's state handler: re-arms the shot, aims the head at the level's
   target and hands the launch to the level's helpers. */
void drone_launcher_update_state(Moby *moby)
{
    JobaDroneVars *vars = moby->pvars;
    float vec0[4];
    float vec1[4];
    float vec2[4];
    float damage;
    float dot;
    float len;
    int slot;
    Impact *hit;
    VoicePoolRow *entry;
    Moby *other;

    if (moby->state == 0) {
        *(s32 *)&vars->blocks.move = (int)&vars->move.radius;
        moby->scale *= 0.75f;
        vars->slot = -1;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        vars->turn_speed =
            math_random_float_range(-vars->turn_speed, vars->turn_speed) *
            DEG(1);
        moby->update_dist = 0x80;
        vars->point_index = 1;
        vars->speed *= PER_SEC(1);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(100), PER_SEC(100),
                      DEG_PER_SEC(4), PER_SEC(DEG(360)));
        vars->move.flags |= 4;
        vars->move.radius = 0.75f;
        vars->move.max_step_up = 0.75f;
        vars->move.clearance = 0;
        vars->move.max_step_down = 0.5f;
        vars->move.max_slope = DEG(65);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PER_SEC_SQ(10);
        get_moby_color(moby, &vars->color, &vars->color_2, &vars->color_3);
        vars->info.weight = 3;
        vars->info.aim_height = 0;
        vars->has_aimed = 0;
        drone_reset_to_idle(moby);
    }
    if (vars->mode == 0 && moby->state != 0xE &&
        g_hollow_world_l11 == 0) {
        moby->flags |= MOBY_HAS_SHADOW;
        if (moby->in_view != 0) {
            if (fast_vec_dist(moby->position, g_camera_l11.pos) < 24.0f) {
                moby_update_ground_check(moby);
                moby->shadow_range = 0x16;
            }
        }
    } else {
        moby->flags &= ~MOBY_HAS_SHADOW;
    }
    if (moby->behavior >= 2) {
        if (snd_is_voice_playing_for_owner(moby, vars->slot) == 0)
            vars->slot = PlayMobySound(1, 4, moby);
    } else {
        if (snd_is_voice_playing_for_owner(moby, vars->slot)) {
            slot = vars->slot;
            if (slot != -1) {
                entry = VOICE_ROW(slot);
                if ((char *)entry->voice.moby == moby && entry->voice.state != VOICE_FREE)
                    snd_stop_voice(slot);
            }
            vars->slot = -1;
        }
    }
    if (vars->mode != 0)
        vars->move.flags &= ~0x10;
    else
        vars->move.flags |= 0x10;
    hit = moby_get_hit(moby, 0x10000, 0);
    if (hit != 0) {
        other = *(u8 **)(&hit->source);
        if (other != 0) {
            if (other->oclass == MOBY_CLASS_SND_EMITTER)
                *(int *)(&hit->damage) = 0;
            else if (moby->in_view == 0 && other->oclass == MOBY_CLASS_BEAM_HAZARD)
                *(int *)(&hit->damage) = 0;
        }
    }
    damage = moby_update_aim_target_strength(moby, hit);
    moby->hit_slot = 0xFF;
    vars->info.health -= damage;
    if (damage != 0.0f) {
        if (moby->state != JOBA_DRONE_ENTERS && moby->state != 0xE) {
            vec_scale_to_length(vec0, hit->push, PER_SEC(50));
            vec_random_direction(vec1, -PER_SEC_SQ(500), PER_SEC_SQ(500));
            FastVecAdd(vec0, vec0, vec1);
            if (vars->mode == 0) {
                vec0[2] = math_random_float_range(0.0f, 0.0f) * PER_SEC_SQ(1);
                vec0[3] = HIT_PUSH_MARK;
            } else {
                FastVecSub(vec2, arena_get_center_point(moby->parent),
                              moby->position);
                vec2[2] = 0.0f;
                vec_scale_to_length(vec2, vec2, 1.0f);
                dot = FastVecDot(vec0, vec2);
                if (dot < 0.0f) {
                    vec_scale_to_length(vec2, vec2, dot);
                    len = FastVecLength(vec0);
                    FastVecSub(vec0, vec0, vec2);
                    vec_scale_to_length(vec0, vec0, len);
                }
            }
            FastVecAdd(vars->move.velocity, vars->move.velocity, vec0);
            vec_random_direction(vec1, DEG_PER_SEC(6), DEG(0.4f));
            vars->spin[0] = FastAddRotations(vars->spin[0], vec1[0]);
            vars->spin[1] = FastAddRotations(vars->spin[1], vec1[1]);
            vars->spin[2] = FastAddRotations(vars->spin[2], vec1[2]);
            gfx_start_color_fade(moby, &vars->flash);
            moby_set_state(moby, JOBA_DRONE_IS_HIT, JOBA_DRONE_WAS_HIT);
        }
    }
    if (vars->mode != 0) {
        matrix_from_basis_rows(vars->inverse_rot, moby->rot_rows);
        gravity_get_up_direction(moby->position, vars->up, 0);
        if (arena_is_point_in_inner_zone(moby->parent, moby->position) == 0) {
            vars->info.health = 0;
            moby_set_state(moby, 0xE, JOBA_DRONE_WAS_HIT);
        }
        if (moby->state != 0xE) {
            len = moby->position[2];
            other = arena_get_center_point(moby->parent);
            FastVecSub(vec0, moby->position, other);
            vec0[2] = 0.0f;
            if (vector_length_sq(vec0) > 225.0f) {
                vec_scale_to_length(vec0, vec0, 15.0f);
                other = arena_get_center_point(moby->parent);
                FastVecAdd(moby->position, vec0, other);
                moby->position[2] = len;
            }
        }
    }
    if (moby->state >= 2 && vars->info.morph == 2)
        drone_reset_to_idle(moby);
    drone_update_lock_on(moby);
}

extern unsigned short g_joba_shot_lifetime __attribute__((sda));

/* Initialises a spawned object: clears its state flags, copies the two start vectors and the
   caller's parameters into the object and its state block, and aims it along the first vector. */
void joba_shot_init(Moby *moby, int owner, int controller, int goal_object, float gravity, float damage, void *start_pos,
                       float *velocity, int fade_time)
{
    JobaShot2Vars *vars = moby->pvars;

    int flags_word;

    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    flags_word = moby->pclass->collision;
    moby->flags &= ~MOBY_IS_TARGET;
    moby->collision = flags_word;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    moby->state = 2;
    vars->unbreakable = owner;
    *(int *)&moby->parent = controller;
    qcopy(moby->position, start_pos);
    qcopy(vars->move.velocity, velocity);
    vars->lifetime = g_joba_shot_lifetime;
    vars->duration = fade_time;
    vars->move.gravity = gravity;
    vars->bounces = 0;
    *(int *)moby->rot = 0;
    moby->rot[1] = 0;
    moby->rot[2] = fast_arc_tan(velocity[0], velocity[1]);
    vars->damage = damage;
    refresh_moby_spatial_bounds(moby);
    vars->target = goal_object;
    moby->glow_color = 0xFF84E643;
}

