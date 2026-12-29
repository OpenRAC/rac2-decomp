#include "common.h"
#include "structs/space_mission.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/ship_item.h"
#include "structs/particle.h"
#include "pvars/homing_projectile4467.h"
#include "structs/explosion.h"
#include "pvars/space_enemy.h"
#include "pvars/space_enemy_and.h"
#include "pvars/space_pickup_home_and_heal.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "structs/moby_blocks.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/effect_entry.h"
#include "structs/camera.h"
#include "game/particles.h"

extern char *part_spawn_fading_particle(void *, void *, int, int, int, int, int, int, float, float, float);
extern char *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
extern CameraSystem g_camera_l05;
extern unsigned char *g_particle_texture_table_l05[];
typedef struct {
    int v[2];
} __attribute__((packed)) ParticleColors99268;
extern ParticleColors99268 g_record_particle_colors;

extern int g_player_view_mode;
extern CollisionHit g_collision_hit_l05;

extern char *moby_get_flight_motion(char *);

extern void follower_set_state(char *, int);

extern SpaceMissionState g_space_mission_state_l05;

extern int g_group_release_limit;

extern /* Clears all the link fields of an object so it is free again. */
void moby_clear_links(char *);

extern void group_swap_with_free_member(char *);

extern void group_free_members_and_self(char *);

extern void group_layout_members_in_grid(char *);

extern void SpawnSpaceProjectile(char *, int, int, float, int, float, float, float, int, int, int);

extern EffectEntry g_effect_records[24];

extern char *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);

/* Marks the moby's motion data as started and counts it in the challenge state, switches its
   follower state to 4 (or 7 if its state value is 5) and arms a random timer of 120 to 500. When
   the word at +0x11C of the motion data is set it also picks two random signs. */
void moby_start_movement_state(char *moby)
{
    FlightMotion *motion;

    motion = moby_get_flight_motion(moby);
    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (motion->wants_side_offset != 0) {
        SpaceMissionState *challenge_state = &g_space_mission_state_l05;
        int one = 1;

        motion->is_attacking = one;
        challenge_state->attackers += one;
        if (moby_get_state_value(moby) != 5) {
            follower_set_state(moby, 4);
            motion->side_offset[2] = (rand() & 1) ? -1.0f : 1.0f;
            if (rand() & 1)
                motion->side_offset[1] = -1.0f;
            else
                motion->side_offset[1] = 1.0f;
            motion->has_side_offset = one;
            *(int *)(motion->side_offset) = 0;
            *(int *)(&motion->side_offset[3]) = 0;
        } else {
            follower_set_state(moby, 7);
        }
        motion->state_timer = math_random_int_range(120, 500);
    } else {
        SpaceMissionState *challenge_state = &g_space_mission_state_l05;

        motion->is_attacking = 1;
        challenge_state->attackers += 1;
        if (moby_get_state_value(moby) != 5)
            follower_set_state(moby, 4);
        else
            follower_set_state(moby, 7);
        motion->state_timer = math_random_int_range(120, 500);
        motion->has_side_offset = 0;
    }
}

/* Checks if the player is close enough, in front of the object and visible, and sets two flags for it. */
void moby_check_player_in_view_and_range(Moby *moby, int require_on_screen, float max_distance)
{
    float angles[4];
    float matrix[16];
    float bounds[4];
    FlightMotion *motion = moby_get_flight_motion(moby);
    float yaw_difference;
    float pitch_difference;
    float view_half_angle;
    if (!motion)
        return;
    if (!(char *)motion->target)
        return;
    *(int *)((u8 *)motion + 0x104) = 0;
    *(int *)((u8 *)motion + 0x108) = 0;
    view_half_angle = 0.7068583f;
    if (g_player_view_mode == 1)
        return;
    if (fast_vec_dist(motion->target->position, moby->position) > max_distance)
        return;
    if (CollLine(moby->position, motion->target->position, 0, moby, 0)) {
        if (!(char *)g_collision_hit_l05.moby)
            return;
        if (g_collision_hit_l05.moby->oclass != motion->target->oclass)
            return;
    }
    copy_matrix_rotation(matrix, moby->rot_rows);
    mat_get_euler_angles(matrix, angles);
    yaw_difference = FastDiffRots(fast_arc_tan(
        motion->target->position[0] - moby->position[0],
        motion->target->position[1] - moby->position[1]), angles[2]);
    pitch_difference = vec_distance_xy(motion->target->position, moby->position);
    pitch_difference = FastDiffRots(fast_arc_tan(pitch_difference,
        motion->target->position[2] - moby->position[2]), 0.0f);
    if (yaw_difference <= view_half_angle && pitch_difference <= view_half_angle)
        motion->sees_target = 1;
    if (require_on_screen) {
        qcopy(bounds, moby->position);
        bounds[3] = 0.1f;
        if (fast_bsphere_check(bounds, 256.0f) == -1)
            return;
    }
    motion->is_on_screen = 1;
}

typedef struct MobyLinkRecord {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
} MobyLinkRecord;

/* Releases the link record moby_get_flight_motion returns for the moby and resets its link fields, so that
   it is free again. */
void moby_clear_links(char *moby)
{
    FlightMotion *links = moby_get_flight_motion(moby);

    if (links == 0)
        return;
    vec_clear_128(links);
    links->formation_place = -1;
    links->group_id = -1;
    links->is_leader = 0;
    links->member_count = -1;
    links->leader = 0;
}

/* Tells whether a space moby leads its group. */
int moby_is_flight_leader(char *moby)
{
    FlightMotion *motion = moby_get_flight_motion(moby);

    if (motion == 0)
        return 0;
    return motion->is_leader;
}

/* Returns 1 if the object is in use, else 0. */
int moby_is_in_use(char *moby)
{
    FlightMotion *motion = moby_get_flight_motion(moby);

    if (motion == 0)
        return 0;
    if (motion->is_leader == 0 && motion->leader == 0)
        return 0;
    return 1;
}

/* Frees an object from its parent and rearranges the remaining group members. */
void moby_release_from_group(char *moby)
{
    FlightMotion *motion = moby_get_flight_motion(moby);
    Moby *group_moby;
    FlightMotion *group_motion;

    if (motion == 0)
        return;
    if (moby_is_flight_leader(moby) != 0)
        group_swap_with_free_member(moby);
    group_moby = motion->leader;
    group_motion = moby_get_flight_motion(group_moby);
    group_motion->member_count = group_motion->member_count - 1;
    moby_clear_links(moby);
    if (group_motion->member_count < g_group_release_limit)
        group_free_members_and_self(group_moby);
    else
        group_layout_members_in_grid(group_moby);
}

/* Stores a value on the object. */
void moby_set_state_value_l05(char *moby, int value)
{
    FlightMotion *motion = moby_get_flight_motion(moby);

    if (motion != 0)
        motion->kind = value;
}

/* Returns the value stored on the object, or zero. */
int moby_get_state_value(char *moby)
{
    FlightMotion *motion = moby_get_flight_motion(moby);

    if (motion == 0)
        return 0;
    return motion->kind;
}

extern ShipItem g_ship_items_l05[];

/* Copies the default values into the working values of 15 table entries and picks one entry from a lookup. */
void table_reset_working_values(void)
{
    int i;

    for (i = 0; i < 15; i++)
        g_ship_items_l05[i].ammo = g_ship_items_l05[i].start_ammo;
    g_ship_items_l05[SHIP_ITEM_BOOST].ammo = g_ship_items_l05[SHIP_ITEM_BOOST].start_ammo;
    g_ship_items_l05[SHIP_ITEM_BOOST_2].ammo = g_ship_items_l05[SHIP_ITEM_BOOST_2].start_ammo;
    i = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    g_ship_items_l05[i].ammo = g_ship_items_l05[i].max_ammo;
}

/* Emits count pairs of particles at position, jittering it each time; each pair drifts at a random
   angle around the flattened direction from position to the camera, and rises at a random speed. */
void EmitParticlePairBurst(float *position, int count, int color, int duration)
{
    float velocity[4], point[4], direction[4], axis[4], half[4];
    float size, angle;
    int sign, i;
    Particle *particle;
    *(VecQuad *)axis = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    FastVecSub(direction, g_camera_l05.pos, position);
    vec_scale_to_length(half, direction, 0.5f);
    direction[2] = 0;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) --sign;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.05f, 3.0f) * (1.0f/60.0f));
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (1.0f/60.0f);
        FastVecAdd(point, position, half);
        position[0] += math_random_signed_float_range(0, 0.15f);
        position[1] += math_random_signed_float_range(0, 0.15f);
        position[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(position, duration, size * 0.1f, size, color, 0, sign, velocity, 0.002f, 0);
        if (particle) {
            particle->texture = g_particle_texture_table_l05[0x61][6];
            particle->draw_range = FloatToInt(4.0f) + 0x70;
        }
        particle = part_spawn_ground_effect(position, duration, size * 0.07f, size * 0.7f, 0x7f7f7f7f, 1, -sign, velocity, 0.002f, 0);
        if (particle) {
            particle->texture = g_particle_texture_table_l05[0x61][6];
            particle->draw_range = FloatToInt(4.0f) + 0x70;
        }
    }
}

/* Walks the twenty-four records, and for each one the object owns updates it and, while it is
   not active, lays the three colours over its vector. */
void record_update_owned_effects(char *owner)
{
    int i;
    for (i = 0; i < 24; i++) {
        EffectEntry *record = &g_effect_records[i];
        float *position = record->point;
        if (record->owner == owner) {
            gfx_draw_jittered_curve(owner, record);
            if (record->active == 0) {
                gfx_draw_billboard_quad(position, 0x31, 0x3F0000FF, 1, math_random_float_range(0.065f, 0.1f) * 5.0f, 1.25f, 0.0f);
                gfx_draw_billboard_quad(position, 0x31, 0x5F7F7F7F, 1, math_random_float_range(0.0325f, 0.06f) * 5.0f, 1.24f, 0.0f);
                gfx_draw_billboard_quad(position, 0xB, 0x1000003F, 1, math_random_float_range(0.07f, 0.15f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}

/* Walks the twenty-four records: for each one the object owns, jitters its position, moves it to
   the object carrying its offset along, steps its six angles (faster while active), rebuilds its two
   vectors and interpolates between position and end; both timers then retire the record. */
void record_animate_owned(Moby *moby)
{
    float delta[4] __attribute__((aligned(16)));
    int i;
    HomingProjectile4467Vars *pvars = moby->pvars;
    for (i = 0; i < 24; i++) {
        EffectEntry *record = &g_effect_records[i];
        if (record->owner == moby) {
            EffectEntry *p = record;
            float *end = p->end;
            float *pos = p->start;
            p->start[0] += math_random_float_range(-0.1f, 0.1f);
            p->start[1] += math_random_float_range(-0.1f, 0.1f);
            p->start[2] += math_random_float_range(-0.1f, 0.1f);
            FastVecSub(delta, end, pos);
            qcopy(pos, moby->position);
            FastVecAdd(end, pos, delta);
            if (p->active) {
                p->start_angle[0] = FastAddRotations(p->start_angle[0], p->start_turn[0] * 100.0f);
                p->start_angle[1] = FastAddRotations(p->start_angle[1], p->start_turn[1] * 100.0f);
                p->start_angle[2] = FastAddRotations(p->start_angle[2], p->start_turn[2] * 100.0f);
                p->end_angle[0] = FastAddRotations(p->end_angle[0], p->end_turn[0] * 100.0f);
                p->end_angle[1] = FastAddRotations(p->end_angle[1], p->end_turn[1] * 100.0f);
                p->end_angle[2] = FastAddRotations(p->end_angle[2], p->end_turn[2] * 100.0f);
            } else {
                p->start_angle[0] = FastAddRotations(p->start_angle[0], p->start_turn[0] * 50.0f);
                p->start_angle[1] = FastAddRotations(p->start_angle[1], p->start_turn[1] * 50.0f);
                p->start_angle[2] = FastAddRotations(p->start_angle[2], p->start_turn[2] * 50.0f);
                p->end_angle[0] = FastAddRotations(p->end_angle[0], p->end_turn[0] * 50.0f);
                p->end_angle[1] = FastAddRotations(p->end_angle[1], p->end_turn[1] * 50.0f);
                p->end_angle[2] = FastAddRotations(p->end_angle[2], p->end_turn[2] * 50.0f);
            }
            p->start_bend[0] = FastCos(p->start_angle[0]) * p->start_size[0];
            p->start_bend[1] = FastSin(p->start_angle[1]) * p->start_size[1];
            p->start_bend[2] = -FastSin(p->start_angle[2]) * p->start_size[2];
            p->end_bend[0] = FastCos(p->end_angle[0]) * p->end_size[0];
            p->end_bend[1] = FastSin(p->end_angle[1]) * p->end_size[1];
            p->end_bend[2] = -FastSin(p->end_angle[2]) * p->end_size[2];
            if (pvars->is_fast)
                lerp_vector(p->point, p->start, p->end, 0.55f);
            else
                lerp_vector(p->point, p->start, p->end, 0.4f);
            if (fast_dec_word_timer(&p->active)) {
                if (p->dying == 0) p->dying = 1;
                if (fast_dec_word_timer(&p->timer)) p->owner = 0;
            }
        }
    }
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} EmitScaledParticleBurstParticleData;

/* Spawns a burst of particles around the object: debris, smoke and sparks. */
void EmitScaledParticleBurst(Moby *moby)
{
    float pos[4];
    float vel[4];
    ParticleColors99268 colors;
    ExplosionVars *pvars = moby->pvars;
    int i, j, k, sign;
    float hero_yaw;
    EmitScaledParticleBurstParticleData *particle_data;
    Particle *particle;

    for (i = 0; i < pvars->moon_rocks; i++) {
        int type, lifetime;
        float scale;

        type = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        lifetime = math_random_int_range(30, 50);
        pos[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        pos[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        pos[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        scale = math_random_float_range(0.6f, 1.0f) * pvars->scale;
        part_spawn_random_direction_effect(vel, 0.06f, 0.1f);
        part_spawn_fading_particle(pos, vel, lifetime, 0x102FFF, type, 255, 0, 1, scale * 210000.0f, scale * 105000.0f, PER_SEC_SQ(7));
    }

    for (j = 0; j < pvars->silvers; j++) {
        int type, lifetime;
        float scale;

        type = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        lifetime = math_random_int_range(30, 50);
        pos[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        pos[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        pos[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * pvars->scale;
        scale = math_random_float_range(0.75f, 1.5f) * pvars->scale;
        part_spawn_random_direction_effect(vel, 0.5f, 0.8f);
        part_spawn_fading_particle(pos, vel, lifetime, 0x8FFF, type, 127, 127, 5, scale * 210000.0f, pvars->scale * 2100.0f, 0.004055556f);
    }

    hero_yaw = fast_arc_tan(g_camera_l05.pos[0] - moby->position[0], g_camera_l05.pos[1] - moby->position[1]);
    sign = 1;
    for (k = 0; (float)k < (float)pvars->clouds * 3.0f + (float)(pvars->owner_or_slot * 10); k++) {
        float scale, elevation, yaw_offset;

        pos[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.5f) * pvars->scale;
        sign = -sign;
        pos[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.5f) * pvars->scale;
        pos[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.5f) * pvars->scale;
        scale = math_random_float_range(PER_SEC(1), PER_SEC(1.5f)) * pvars->scale;
        elevation = math_random_signed_float_range(0.0f, DEG(80));
        yaw_offset = math_random_signed_float_range(0.0f, DEG(90));
        vec_build_spherical_offset(vel, scale, FastAddRotations(hero_yaw, yaw_offset), elevation);
        particle = SpawnSpinningSparkParticle(pos, 0.0f, 1.0f, 1.01f, sign, vel, pvars->scale * 31500.002f, pvars->owner_or_slot ? 0xD10572 : 0x5A182, 0);
        colors = g_record_particle_colors;
        if (particle) {
            particle_data = particle->data;
            {
                int index = rand() % 2;
                particle->blend = colors.v[index];
            }
            if (pvars->owner_or_slot)
                particle->timer = math_random_int_range(120, 150);
            else
                particle->timer = math_random_int_range(90, 120);
            particle->draw_range = FloatToInt(4.0f) + 64;
            particle_data->unk_04 = 3;
            particle_data->unk_1C = IntToFloat(math_random_int_range(1, 10));
            ((u8 *)particle_data)[0xA] = math_random_int_range(64, 128);
            ((u8 *)particle_data)[0xB] = (particle->timer);
            if (math_random_int_below(4) != 0)
                particle->texture = g_particle_texture_table_l05[34][0];
            else
                particle->texture = g_particle_texture_table_l05[105][0];
        }
    }
}

/* Sets up the pvars of the four pulsing glow sprites (drawn by space_pickup_draw_red_glow): a random
   phase, a phase rate, a staggered alpha timer and a size for each. */
void space_pickup_init_glow(Moby *moby)
{
    SpacePickupHomeAndHealVars *pvars = moby->pvars;
    float *phase = (float *)pvars;
    int *alpha_timer;
    int i;
    int j;
    int alpha;

    for (i = 3; i >= 0; i--)
        *phase++ = (float)math_random_int_below(0xFF);
    pvars->rate[0] = -1.0f;
    pvars->rate[1] = -2.25f;
    pvars->rate[2] = 1.25f;
    pvars->rate[3] = 2.5f;
    j = 3;
    alpha_timer = (int *)(&pvars->fade_timer);
    alpha = 0xFF;
    for (; j >= 0; j--) {
        *alpha_timer = alpha;
        alpha_timer = (int *)((char *)alpha_timer - 4);
        alpha -= 0x40;
    }
    pvars->size[0] = 2.8f;
    pvars->size[1] = 3.5f;
    pvars->size[3] = 2.8f;
    pvars->size[2] = 3.5f;
}

/* Converts an object id into a table index. */
int moby_class_id_to_table_index(int class_id)
{
    if (class_id == 0x971)
        return 4;
    return class_id - 0x953;
}

extern SpaceMissionState g_space_mission_state_l05;

extern Cuboid *g_spheres_l05 __attribute__((sda));

extern void space_enemy_spawn(char *, int);

/* Initializes a moby of the space challenge: sets its state to 1 and scale to 0.06, clears its
   pvars timers, and places it at a random point in a sphere around the center of the spawn
   cuboid that the challenge state selects. */
void moby_init_reach_and_position(Moby *moby)
{
    SpaceEnemyAndVars *pvars = moby->pvars;
    Cuboid *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | MOBY_OWN_MATRIX;
    *(int *)(moby_get_flight_motion(moby) + 0x148) = 1;
    space_enemy_spawn(moby, 1);
    spawn_cuboid = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    pvars->loop_sound = -1;
    pvars->near_sound = -1;
    pvars->info.health = 1.0f;
    pvars->fire_delay = 0;
    moby->scale = 0.06f;
    radius = math_random_float_range(0.0f, spawn_cuboid->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby->position, radius, angle_a, angle_b);
    FastVecAdd(moby->position, spawn_cuboid->position, moby->position);
}

/* Picks a random point inside a box and moves it by a matrix. */
void math_random_point_in_box_transformed(float *out, char *matrix)
{
    out[0] = math_random_float_range(-1.0f, 1.0f);
    out[1] = math_random_float_range(-1.0f, 1.0f);
    out[2] = math_random_float_range(-1.0f, 1.0f);
    out[3] = 1.0f;
    matrix_mul_vec3(out, out, matrix);
    FastVecAdd(out, out, matrix + 0x30);
}

extern float *moby_get_target_info(char *a0);

extern void moby_rotate_toward_vector(void *a0, void *a1, void *a2, void *a3,
                              float f0, float f1, float f2, void *a4);

/* Turns a direction vector at a position towards a target moby, aiming at a point offset from
   the target by a direction from gravity_get_up_direction scaled by a value of the target.
   Does nothing without a target or when the target's state is 0xFD or 0xFE. */
void moby_build_timer_vectors_from_matrix(char *position, char *direction, Moby *target, char *spring_state, float spring, float damping, float limit)
{
    float lead_direction[4];
    float lead_offset[4];
    float aim_point[4];
    TargetInfo *target_values;

    if (target == 0)
        return;
    if (target->state == MOBY_FREE)
        return;
    if (target->state == MOBY_DELETED)
        return;
    gravity_get_up_direction(position, lead_direction, 1);
    target_values = moby_get_target_info(target);
    FastVecScale(lead_offset, lead_direction, target_values->aim_height);
    FastVecAdd(aim_point, target->position, lead_offset);
    moby_rotate_toward_vector(position, direction, aim_point, spring_state, spring, damping, limit, lead_direction);
}

/* Rotates an object onto a vector: builds the axis vectors, then hands the object a
   quaternion-like value scaled by the angle it makes with the target. */
void moby_rotate_toward_vector(void *position, void *direction, void *aim_point, void *spring_state,
                      float spring, float damping, float limit, void *fallback_axis)
{
    float to_target[4];
    float axis[4];
    float side[4];
    float distance;
    float dot;
    float length_product;
    float angle_term;
    float angle_error;
    float half_angle;

    FastVecSub(to_target, aim_point, position);
    distance = FastVecLength(to_target);
    if (distance == 0.0f)
        return;
    if (distance < 1.5f) {
        mat_build_rotation_toward_vector(direction, direction, to_target, 0, 0.5f);
        return;
    }
    FastVecCross(axis, to_target, direction);
    dot = FastVecDot(direction, to_target);
    length_product = FastVecLength(direction) * FastVecLength(to_target);
    if (length_product == 0.0f)
        return;
    angle_term = FastArcSin(dot / length_product);
    angle_error = (PI / 2) - angle_term;
    if (math_fabs(angle_error) > DEG_PER_SEC(9900)) {
        FastVecCross(side, direction, fallback_axis);
        FastVecCross(axis, side, direction);
    }
    vec_scale_to_length(axis, axis, 1.0f);
    half_angle = math_step_spring_damper_stored(spring_state, 0.0f, angle_error * 0.5f, spring, damping, limit);
    FastVecScale(axis, axis, FastSin(half_angle));
    axis[3] = FastCos(half_angle);
    vec_rotate_by_quaternion(direction, direction, axis);
}

/* Like moby_init_reach_and_position for another kind of moby: sets its state to 1 and scale to
   0.04, resets its pvars and places it at a random point around the center of the selected spawn
   cuboid. */
void moby_init_state_and_position(Moby *moby)
{
    SpaceEnemyVars *pvars = moby->pvars;
    Cuboid *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | MOBY_OWN_MATRIX;
    *(int *)(moby_get_flight_motion(moby) + 0x148) = 5;
    space_enemy_spawn(moby, 1);
    spawn_cuboid = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    pvars->info.health = 5.0f;
    pvars->sound_2F0 = -1;
    pvars->sound_2F4 = -1;
    pvars->timer = 0;
    moby->scale = 0.04f;
    radius = math_random_float_range(0.0f, spawn_cuboid->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby->position, radius, angle_a, angle_b);
    FastVecAdd(moby->position, spawn_cuboid->position, moby->position);
    pvars->unk_26C = 0;
}

/* If the moby has motion data with a target and its cooldown in the pvars is zero, fires a space
   projectile, plays a sound one time in three and sets the cooldown to 60. */
void moby_spawn_effect_after_guards(Moby *moby)
{
    SpaceEnemyVars *pvars = moby->pvars;
    FlightMotion *motion;

    motion = moby_get_flight_motion(moby);
    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (pvars->timer != 0)
        return;
    SpawnSpaceProjectile(moby, 0x60000090, 1, 0.6f, 0, 2.0f, 1.0f, 1.3f, 0, -1, 0);
    if (math_random_int_below(3) == 0)
        snd_play_from_class_bank(0, 0, moby, 0x97C);
    pvars->timer = 0x3C;
}
