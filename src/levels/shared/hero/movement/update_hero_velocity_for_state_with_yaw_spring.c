#include "common.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "structs/camera.h"
extern f32 ApproachValue(void *value, float target, float step);
extern float FastDiffRots(float, float);
extern int fast_dec_word_timer(void *);
extern float fast_subtract_rotations(float, float);
extern void vec_add_object_direction_scaled(void *object, void *destination, float scale);
extern void vec_set_length_xy(void *, void *, float);
extern void vec_transform_or_copy(void *dest, void *source);
#include "game/particles.h"
#include "game/hero.h"
extern int GetCollHitMaterial(void);
extern void reflect_vector(void *, void *, void *);
extern float cam_get_view_space_vector_length(void *vec);
extern void cam_set_view_space_height(void *dst, void *src, float k);
#include "game/collision.h"
#include "game/ui.h"
extern void *moby_spawn_scaled_effect(void *data, float scale);
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingProjectileVars;

extern unsigned char g_bouncing_weapon_index;
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_surfaces_l00 __attribute__((sda)), g_ripple_surface_count_l00 __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern int CollLine(void *, void *, int, void *, void *);
extern void RippleDisturb(int, int, int, float, float, float, float);

extern char g_paths_l07[];
extern void path_sample_position();

extern int g_spherical_world_l07 MACRO_ADDR;
extern float g_hero_speed_scale MACRO_ADDR;
extern CameraSystem g_camera_l07;
extern void cam_offset_point_by_side_direction(VecQuad *, VecQuad *, float);
extern void cam_set_view_space_vector_length(void *, const void *, float);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);

/* Update directional movement, including the state-44 yaw spring.
 * Shares the resident views and locomotion arms with UpdateHeroVelocityForState. */
void UpdateHeroVelocityForStateWithYawSpring(void)
{
    union { VecQuad q; float f[4]; } local;
    float smoothed;
    float oldHeading;
    int state = g_hero.state.current;

    if (state == HERO_STATE_PACK_JUMP) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == HERO_STATE_PACK_LONG_JUMP) {
        float speed;
        Hero *hero = &g_hero;
        if (g_hero.state_timer > 54) {
            ApproachValue(&g_hero.jump_gravity, PER_SEC_SQ(25), PER_SEC_SQ(7));
        }
        if (g_hero.state_timer <= 54) speed = g_hero.long_jump_speed;
        else speed = PER_SEC(3.5f);
        hero->target_speed = speed;
        hero_approach_speed(PER_SEC_SQ(44), 0.0125f);
        cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction((VecQuad *)((VecQuad *)g_hero.motion.velocity), (VecQuad *)((VecQuad *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (state == HERO_STATE_LEDGE_JUMP) {
        if (g_hero.state_timer > 40) {
            hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(860)));
            hero_approach_velocity(PER_SEC_SQ(20));
        }
        if (13.0f <= g_hero.anim_frame && g_hero.anim_frame <= 30.0f) {
            if (27.0f < g_hero.anim_frame)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, PER_SEC_SQ(8));
            else ApproachValue(&g_hero.ledge_jump_speed, PER_SEC(2), PER_SEC_SQ(8));
        }
        local.f[0] = g_hero.ledge_jump_speed;
        local.f[1] = 0.0f;
        local.f[2] = FastVecDot((VecQuad *)g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3((VecQuad *)g_hero.motion.velocity, &local, ((Hero *)&g_hero));
    } else if (state == HERO_STATE_HIGH_JUMP) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.takeoff_forward);
        hero_steer_heading(0, 0.04f, 0.2f, DEG_PER_SEC(400));
        if (g_hero.high_jump_dir != 3) g_hero.ground_speed = g_hero.air_target_speed;
        else g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes != 0) {
            float rate = g_hero.stick_magnitude * PER_SEC(5);
            if (rate < PER_SEC(2)) rate = PER_SEC(2);
            ApproachValue(&g_hero.high_jump_drift_speed, rate, PER_SEC_SQ(37));
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex != 0 && g_hero.past_apex_frames <= 11)
                ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, PER_SEC_SQ(8));
            else ApproachValue(&g_hero.high_jump_drift_speed, 0.07f, PER_SEC_SQ(8));
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] = FastCos(g_hero.high_jump_drift_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] *= g_hero.high_jump_drift_speed;
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] = FastSin(g_hero.high_jump_drift_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(&local, (VecQuad *)g_hero.high_jump_dir_vec, g_hero.high_jump_drift_speed);
            cam_set_view_space_height(&local.q, &local.q, 0.0f);
            cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
            FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &local);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN && g_hero.high_jump_strafes == 0) {
            float angle = FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw);
            float cosine = FastSin(angle);
            float amount = g_hero.air_target_speed * cosine;
            float component = FastCos(g_hero.takeoff_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[0] += component * amount;
            component = FastSin(g_hero.takeoff_yaw);
            ((float *)(VecQuad *)g_hero.motion.velocity)[1] += component * amount;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
    } else if (state == HERO_STATE_WALL_JUMP) {
        g_hero.motion.move_yaw = ((float *)(VecQuad *)g_hero.wall_jump_plane)[3];
        qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 9) hero_steer_heading(-1, 0.042f, 0.2f, PER_SEC(DEG(680)));
        if (g_hero.state_timer > 8) {
            if (g_hero.magnet_mode == 0) {
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] = FastCos(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[0] *= PER_SEC(4.9f);
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] = FastSin(g_hero.motion.move_yaw);
                ((float *)(VecQuad *)g_hero.motion.velocity)[1] *= PER_SEC(4.9f);
            } else {
                cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&local, (VecQuad *)g_hero.motion.move_dir, PER_SEC(4.9f));
                FastVecAdd((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, &local);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == HERO_STATE_BOUNCE_JUMP && g_spherical_world_l07 == 0) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            float angle = g_hero.motion.rot[2];
            float delta;
            g_hero.motion.yaw_error = math_approach_with_velocity(&angle, g_hero.motion.move_yaw, &g_hero.motion.yaw_rate, 0.018f, 0.2f, PER_SEC(DEG(420)), 0);
            delta = fast_subtract_rotations(angle, g_hero.motion.rot[2]);
            hero_start_pose_offset(0.0f, 0.0f, delta);
        } else {
            oldHeading = g_hero.motion.move_yaw;
            qcopy(&local, (VecQuad *)g_hero.motion.move_dir);
            if (g_hero.locked_on != 0) {
                g_hero.motion.move_yaw = g_camera_l07.rot[2];
                qcopy((VecQuad *)g_hero.motion.move_dir, g_camera_l07.matrix[0]);
            }
            hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
            if (g_hero.locked_on != 0) {
                g_hero.lock_yaw = oldHeading;
                qcopy((VecQuad *)g_hero.lock_dir, &local);
                g_hero.motion.move_yaw = oldHeading;
                qcopy((VecQuad *)g_hero.motion.move_dir, (VecQuad *)g_hero.lock_dir);
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((VecQuad *)g_hero.motion.momentum, (VecQuad *)g_hero.move_impulse);
        {
            float damping = PER_SEC_SQ(20);
            if (g_hero.target_speed < g_hero_speed_scale * 0.0033333336f) {
                if (g_hero.state.control_mode == HERO_MODE_FALL) {
                    float rate = g_hero.stickless_decel;
                    smoothed = cam_get_view_space_vector_length((char *)(VecQuad *)g_hero.motion.velocity);
                    ApproachValue(&smoothed, 0.0f, rate);
                    cam_set_view_space_vector_length((VecQuad *)g_hero.motion.velocity, (VecQuad *)g_hero.motion.velocity, smoothed);
                    return;
                }
                if (g_hero.on_no_walk_moby != 0) damping = PER_SEC_SQ(11);
                else if (g_hero.jump_blocked_ahead != 0) damping = PER_SEC_SQ(2);
                else damping = PER_SEC_SQ(8);
            }
            hero_approach_velocity(damping);
        }
    }
}

/* hero_set_control_motion_and_step is in its qualified quadword-copy unit. */

/* Looks up an entry by index and runs its handler. Returns -1 when the index is missing. */
int table_run_entry_by_index(int index)
{
    char *entry;

    if (index == -1)
        return -1;
    entry = *(char **)(g_paths_l07 + index * 4);
    if (entry == 0)
        return -1;
    path_sample_position(entry);
    return 0;
}

/* Moves a bouncing projectile one step. On a hit it splashes or bounces, and when it ends it sets off its explosion. */
void bouncing_l07_projectile_update(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    BouncingProjectileVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->unk_1C, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, PER_SEC_SQ(11));
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l00[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->unk_08 < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l00, g_ripple_surface_count_l00, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->unk_14 = 1;
            vec_clear_128(ctx);
            ctx->unk_08 = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l00.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, PER_SEC(3));
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l00 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l00.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer <= 0x121) {
                    model = g_collision_hit_l00.moby;
                    if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l00.point);
                        reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l00.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l00.point);
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* Moves a bouncing projectile one step, like the other one, but counts steps and picks between two explosions. */
void bouncing_projectile_update_counted(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    BouncingProjectileVars *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l00[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->unk_14++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l00.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer < 0x122) {
                model = g_collision_hit_l00.moby;
                if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        void *source = &g_collision_hit_l00.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l00.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l00.point);
                reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}

extern unsigned short *g_moby_group_lists_l07[];

extern Moby *g_moby_pool_start_l07[] __attribute__((sda));

extern int g_moby_group_count_l07[] __attribute__((sda));

/* Returns the first entity of the group's id list whose state byte is 1, or 0. */
unsigned char *moby_find_active_in_group(int group) {
    unsigned short *p;
    Moby *e;

    for (p = g_moby_group_lists_l07[group];
         (unsigned char)group != 0xFF && group <= g_moby_group_count_l07[0] && p != 0 &&
         ((short)p[-1] >= 0 || p == g_moby_group_lists_l07[group]);
         p++) {
        e = &g_moby_pool_start_l07[0][*p & 0x7FFF];
        if (e == 0)
            break;
        if (e->state == 1)
            return e;
    }
    return 0;
}
