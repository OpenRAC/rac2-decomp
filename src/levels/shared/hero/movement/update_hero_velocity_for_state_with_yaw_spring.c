#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BouncingProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} BouncingProjectileVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern unsigned char g_bouncing_weapon_index;
extern void FastVecScale(void *, void *, float);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_spawn_random_bubble(void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);
extern unsigned char g_item_slot_to_record[];
/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_object __attribute__((sda)), g_ripple_param __attribute__((sda));
extern Collision g_collision_result;
extern Material g_weapon_l00_table[];
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(void *, void *);
extern void vec_add_object_direction_scaled(void *, void *, float);
extern void part_emit_sparkle(void *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern void vec_clear_128(void *);
extern char *moby_spawn_scaled_effect(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_range(int, int);
extern int math_random_int_below(int);
extern void *part_spawn_water_drop(void *, void *, int, int);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(char *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion(void *, void *, void *);

extern char g_path_l07_table[];
extern void func_338D68();

typedef int DriveVector __attribute__((mode(TI)));
typedef struct PlayerDriveView {
    unsigned char pad0[0x20]; float basis[16];
    unsigned char pad60[0x98 - 0x60]; float rotation;
    unsigned char pad9C[0xF0 - 0x9C]; DriveVector velocity;
    unsigned char pad100[0x160 - 0x100]; DriveVector pendingResult;
    float distance, planarDistance;
    unsigned char pad178[0x190 - 0x178]; DriveVector direction; float heading;
    float yawRate, yawError;
    unsigned char pad1AC[4]; float speed, targetSpeed; int frame;
    unsigned char pad1BC[0x348 - 0x1BC]; short request, contact;
    unsigned char pad34C[0x454 - 0x34C]; float recoverySpeed;
    unsigned char pad458[0x470 - 0x458]; DriveVector localDirection, targetDirection;
    float pad490, acceleration;
    unsigned char pad498[6]; unsigned char allowAction;
    unsigned char pad49F[0x4AE - 0x49F]; short actionFrame;
    unsigned char pad4B0[12]; float lateralSpeed, inputHeading, targetHeading;
    unsigned char pad4C8[12]; int transition; float inputSpeed, strafeSpeed;
    unsigned char pad4E0[16]; DriveVector jumpDirection;
    unsigned char pad500[0x20]; float recoveryRate; short special;
    unsigned char pad526[7]; unsigned char useCurrentSpeed;
    unsigned char pad52E[0xA60 - 0x52E]; DriveVector pending;
    unsigned char padA70[0x14]; float pendingDamping;
    unsigned char padA88[0xC38 - 0xA88]; float plane;
    unsigned char padC3C[0x1440 - 0xC3C]; DriveVector savedDirection;
    unsigned char pad1450[4]; short overrideDirection;
    unsigned char pad1456[2]; float savedHeading;
    unsigned char pad145C[0x2294 - 0x145C]; int state;
    unsigned char pad2298[4]; int mode;
    unsigned char pad22A0[0x22C3 - 0x22A0]; unsigned char axisMode;
    unsigned char pad22C4[0x24B8 - 0x22C4]; float animationSpeed;
} PlayerDriveView;
extern int g_hero_l07_lock_flag MACRO_ADDR;
extern float g_hero_speed_scale MACRO_ADDR;
/* The settings prefix ends at the observed direction vector. */
typedef struct DriveSettings {
    unsigned char pad0[0x158]; float heading;
    unsigned char pad15C[0x370 - 0x15C]; DriveVector direction;
} DriveSettings;
extern DriveSettings g_hero_l07_state_block;
extern void hero_build_move_impulse(float, float);
extern void hero_approach_speed(float, float);
extern void hero_steer_heading(int, float, float, float);
extern void hero_approach_velocity(float);
extern void cam_offset_point_by_side_direction(DriveVector *, DriveVector *, float);
extern void cam_set_view_space_height(DriveVector *, DriveVector *, float);
extern void cam_set_view_space_vector_length(void *, const void *, float);
extern float cam_get_view_space_vector_length(char *);
extern float ApproachValue(float *, float, float);
extern float math_approach_with_velocity(float *, float *, int, float, float, float, float);
extern float fast_subtract_rotations(float, float);
extern void hero_start_pose_offset(float, float, float);
extern float FastVecDot(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastDiffRots(float, float);
extern void FastVecAdd(void *, void *, void *);


/* Update directional movement, including the state-44 yaw spring.
 * Shares the resident views and locomotion arms with func_L01_002B7360. */
void UpdateHeroVelocityForStateWithYawSpring(void)
{
    union { DriveVector q; float f[4]; } local;
    float smoothed;
    float oldHeading;
    int state = g_hero.state.current;

    if (state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 16) {
        float speed;
        Hero *hero = &g_hero;
        if (g_hero.state_timer > 54) {
            ApproachValue((float *)(&g_hero.jump_gravity), 0.0069444445f, 0.0019444445f);
        }
        if (g_hero.state_timer <= 54) speed = g_hero.long_jump_speed;
        else speed = 0.058333337f;
        hero->target_speed = speed;
        hero_approach_speed(0.012222223f, 0.0125f);
        cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction((DriveVector *)((DriveVector *)g_hero.motion.velocity), (DriveVector *)((DriveVector *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (state == 27) {
        if (g_hero.state_timer > 40) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.250163913f);
            hero_approach_velocity(0.0055555557f);
        }
        if (13.0f <= g_hero.anim_frame && g_hero.anim_frame <= 30.0f) {
            if (27.0f < g_hero.anim_frame)
                ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.033333335f, 0.0022222223f);
        }
        local.f[0] = g_hero.ledge_jump_speed;
        local.f[1] = 0.0f;
        local.f[2] = FastVecDot((DriveVector *)g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3((DriveVector *)g_hero.motion.velocity, &local, ((PlayerDriveView *)&g_hero));
    } else if (state == 11) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.takeoff_forward);
        hero_steer_heading(0, 0.04f, 0.2f, 0.11635530f);
        if (g_hero.high_jump_dir != 3) g_hero.ground_speed = g_hero.air_target_speed;
        else g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes != 0) {
            float rate = g_hero.stick_magnitude * 0.083333336f;
            if (rate < 0.033333335f) rate = 0.033333335f;
            ApproachValue((float *)(&g_hero.high_jump_drift_speed), rate, 0.010277778f);
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex != 0 && g_hero.past_apex_frames <= 11)
                ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.07f, 0.0022222223f);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] = FastCos(g_hero.high_jump_drift_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] *= g_hero.high_jump_drift_speed;
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] = FastSin(g_hero.high_jump_drift_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(&local, (DriveVector *)g_hero.high_jump_dir_vec, g_hero.high_jump_drift_speed);
            cam_set_view_space_height(&local.q, &local.q, 0.0f);
            cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
            FastVecAdd((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, &local);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN && g_hero.high_jump_strafes == 0) {
            float angle = FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw);
            float cosine = FastSin(angle);
            float amount = g_hero.air_target_speed * cosine;
            float component = FastCos(g_hero.takeoff_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] += component * amount;
            component = FastSin(g_hero.takeoff_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] += component * amount;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
    } else if (state == 17) {
        g_hero.motion.move_yaw = ((float *)(DriveVector *)g_hero.wall_jump_plane)[3];
        qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 9) hero_steer_heading(-1, 0.042f, 0.2f, 0.19780402f);
        if (g_hero.state_timer > 8) {
            if (g_hero.magnet_mode == 0) {
                ((float *)(DriveVector *)g_hero.motion.velocity)[0] = FastCos(g_hero.motion.move_yaw);
                ((float *)(DriveVector *)g_hero.motion.velocity)[0] *= 0.08166667f;
                ((float *)(DriveVector *)g_hero.motion.velocity)[1] = FastSin(g_hero.motion.move_yaw);
                ((float *)(DriveVector *)g_hero.motion.velocity)[1] *= 0.08166667f;
            } else {
                cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&local, (DriveVector *)g_hero.motion.move_dir, 0.08166667f);
                FastVecAdd((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, &local);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 129 && g_hero_l07_lock_flag == 0) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            float angle = g_hero.motion.rot[2];
            float delta;
            g_hero.motion.yaw_error = math_approach_with_velocity(&angle, &g_hero.motion.yaw_rate, 0,
                g_hero.motion.move_yaw, 0.017999999225139618f, 0.2f, 0.12217307090759277f);
            delta = fast_subtract_rotations(angle, g_hero.motion.rot[2]);
            hero_start_pose_offset(0.0f, 0.0f, delta);
        } else {
            oldHeading = g_hero.motion.move_yaw;
            qcopy(&local, (DriveVector *)g_hero.motion.move_dir);
            if (g_hero.locked_on != 0) {
                g_hero.motion.move_yaw = g_hero_l07_state_block.heading;
                qcopy((DriveVector *)g_hero.motion.move_dir, &g_hero_l07_state_block.direction);
            }
            hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
            if (g_hero.locked_on != 0) {
                g_hero.lock_yaw = oldHeading;
                qcopy((DriveVector *)g_hero.items[6].lock_dir, &local);
                g_hero.motion.move_yaw = oldHeading;
                qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.items[6].lock_dir);
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
        {
            float damping = 0.0055555557f;
            if (g_hero.target_speed < g_hero_speed_scale * 0.00333333365f) {
                if (g_hero.state.control_mode == HERO_MODE_FALL) {
                    float rate = g_hero.stickless_decel;
                    smoothed = cam_get_view_space_vector_length((char *)(DriveVector *)g_hero.motion.velocity);
                    ApproachValue(&smoothed, 0.0f, rate);
                    cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, smoothed);
                    return;
                }
                if (g_hero.on_no_walk_moby != 0) damping = 0.00305555575f;
                else if (g_hero.jump_blocked_ahead != 0) damping = 0.00055555557f;
                else damping = 0.0022222223f;
            }
            hero_approach_velocity(damping);
        }
    }
}

/* func_L07_00321D68 is in its qualified quadword-copy unit. */


/* Looks up an entry by index and runs its handler. Returns -1 when the index is missing. */
int table_run_entry_by_index(int index)
{
    char *entry;

    if (index == -1)
        return -1;
    entry = *(char **)(g_path_l07_table + index * 4);
    if (entry == 0)
        return -1;
    func_338D68(entry);
    return 0;
}



/* Moves a bouncing projectile one step. On a hit it splashes or bounces, and when it ends it sets off its explosion. */
void bouncing_l07_projectile_update(Moby *obj) {
    struct {
        Vec old, velocity, normal;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
        Vec position, spread;
    } frame;
    BouncingProjectileVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->unk_1C, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, 0.0030555557f);
    part_emit_sparkle(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material =
        ((Material *)((u32)g_weapon_l00_table + g_item_slot_to_record[12] * sizeof(Material)))->material;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.kind = 2;
    frame.packet.class_id = (u16)obj->oclass;
    frame.packet.active = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->unk_08 < 0.0f) {
            char *effect;
            Vec *spread;
            RippleDisturb(g_ripple_object, g_ripple_param, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->unk_14 = 1;
            vec_clear_128(ctx);
            ctx->unk_08 = -0.025000002f;
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_result.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, 0.050000004f);
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(0.050000004f, 0.10833334f);
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the collision record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Collision *collision = &g_collision_result;
            char *hit, *model;
            hit = collision->hit;
            if (hit) {
                Collision *reread;
                if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && ctx->timer > 0x121)
                    goto finish;
                reread = &g_collision_result;
                model = reread->hit;
                if (*(int *)(model + 0x64) == g_projectile_model_ref && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
                    goto finish;
                obj->unk_BC = 1;
                qcopy(obj->position, &reread->point);
                reflect_vector(&frame.velocity, ctx, &reread->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
            } else {
                if (collision->count < 1)
                    goto finish;
                obj->unk_BC = 1;
                qcopy(obj->position, &collision->point);
                reflect_vector(&frame.velocity, ctx, &collision->normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
                vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
finish:
    if (obj->unk_BC) {
        table_clear_entry_flag(ctx->unk_1C);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}


/* Moves a bouncing projectile one step, like the other one, but counts steps and picks between two explosions. */
void bouncing_projectile_update_counted(Moby *obj) {
    struct {
        Vec velocity, normal, old, surface;
        struct {
            Vec vector;
            char *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    BouncingProjectileVars *ctx = obj->pvars;
    char *position = obj->position;
    char *hit;
    Collision *collision;

    frame.velocity.q = 0;
    frame.velocity.f[2] = 0.033333335f;
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (g_bouncing_weapon_index + g_weapon_l00_table)->material;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = (u16)obj->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        collision = &g_collision_result;
        hit = collision->hit;
        if (hit) {
            Collision *reread;
            char *model;
            if ((hit == g_hero.moby || *(short *)(hit + 0xAA) == MOBY_CLASS_BOMB_GLOVE) && ctx->timer >= 0x122)
                goto finish;
            reread = &g_collision_result;
            model = reread->hit;
            if (*(int *)(model + 0x64) == g_projectile_model_ref && *(short *)(model + 0xAA) != 0x336 /* moby class 822 */)
                goto finish;
            obj->unk_BC = 1;
            {
                void *source = &reread->point;
                void *dest = obj->position;
                qcopy(dest, source);
            }
            reflect_vector(&frame.velocity, ctx, &reread->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &reread->normal, 1.0f);
        } else {
            collision = &g_collision_result;
            if (collision->count <= 0)
                goto finish;
            obj->unk_BC = 1;
            qcopy(position, &collision->point);
            reflect_vector(&frame.velocity, ctx, &collision->normal);
            vec_scale_to_length(&frame.velocity, &frame.velocity, 0.033333335f);
            vec_scale_to_length(&frame.normal, &collision->normal, 1.0f);
        }
    } else if (fast_dec_word_timer(&ctx->timer)) {
        obj->unk_BC = 1;
        FastVecAdd((char *)&frame.velocity, (char *)&frame.velocity, ctx);
    }
finish:
    if (obj->unk_BC) {
        table_clear_entry_flag(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_l00_spawn_impact_burst(obj, &frame.velocity, &frame.normal);
    }
}



extern unsigned short *g_moby_l07_group_lists[];

extern unsigned char *g_moby_l07_array[] __attribute__((sda));

extern int g_entity_group_count[] __attribute__((sda));

/* Returns the first entity of the group's id list whose state byte is 1, or 0. */
unsigned char *moby_find_active_in_group(int group) {
    unsigned short *p;
    unsigned char *e;

    for (p = g_moby_l07_group_lists[group];
         (unsigned char)group != 0xFF && group <= g_entity_group_count[0] && p != 0 &&
         ((short)p[-1] >= 0 || p == g_moby_l07_group_lists[group]);
         p++) {
        e = g_moby_l07_array[0] + ((*p & 0x7FFF) << 8);
        if (e == 0)
            break;
        if (e[0x20] == 1)
            return e;
    }
    return 0;
}

/* func_L07_003F6F00 is defined in L07_002B3580-g8.c (it reads five tuning words through $gp). */



/* func_L07_00416510 is defined in L07_00416510-g8.c. */
