#include "common.h"
#include "include_asm.h"

extern int g_route_l05_flag __attribute__((sda));

/* Resets the object's counters and a global flag to zero. */
void moby_reset_counters_and_flag(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);

    g_route_l05_flag = 0;
    *(int *)(pvars + 0x1BC) = 0;
    *(int *)(pvars + 0x1B8) = 0;
}

extern void vec_clear_128(void *target);

extern void matrix_mul_vec3(void *a, void *b, void *c);

extern void FastVecAdd(void *a, void *b, void *c);

extern int part_l00_alloc_effect_slot_2(void *p, float, float, float, float, float);

extern int g_wobbling_light_slot __attribute__((sda));

/* Starts a light effect a few units in front of the object. */
void moby_start_forward_light(char *moby)
{
    float position[4];
    float one = 1.0f;

    vec_clear_128(position);
    position[0] = 4.0f;
    position[2] = one;
    matrix_mul_vec3(position, position, moby + 0xC0);
    FastVecAdd(position, position, moby + 0x10);
    g_wobbling_light_slot = part_l00_alloc_effect_slot_2(position, 0.0f, 0.0f, 0.0f, one, 0.0f);
}

typedef int TI128 __attribute__((mode(TI)));

extern char *func_328508(int);

extern void func_3065F8(int);

extern float func_332C18(void);

extern int g_level_int_flag __attribute__((sda));

extern int g_glow_effect_target_moby __attribute__((sda));

extern int g_glow_ring_draw_target_moby __attribute__((sda));

extern int g_moby_l05_list_head __attribute__((nosda));

extern void func_41D728(int);

extern void func_426270(int);

extern void func_426D98(int);

extern int g_current_map_index;

extern float fast_vec_dist(void *, void *);

extern float vec_spring_to_target(void *, void *, void *, float, float, float);

extern float FastAddRotations(float, float);

extern void slot_add_value_clamped(int, int);

extern void resident_msg_box_init_localized(int, int, int);

extern int snd_play_from_class_bank(int, int, char *, int);

extern void moby_mark_spawned(void *);

extern void glow_ring_draw_sprites(char *);

/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_a(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    float distance;

    if (g_glow_effect_target_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_effect_target_moby + 0x10), moby + 0x10);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_effect_target_moby + 0x10), pvars + 0x40,
                         0.008888889104127884f, 0.0033333334140479565f, 1.0666667222976685f);
            goto check_scale;
        }
        if (distance < 60.0f) {
            float *class_data = *(float **)(moby + 0x24);
            float size = class_data[9] * 0.02222222276031971f * distance;

            *(float *)(moby + 0x2C) = size;
            {
                float min_size = class_data[9] * 0.30000001192092896f;

                if (size < min_size)
                    *(float *)(moby + 0x2C) = min_size;
            }
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_effect_target_moby + 0x10), pvars + 0x40,
                         0.0055555556900799274f, 0.0016666667070239782f, 0.5f);
        }
check_scale:
        if (distance < 0.5f) {
            slot_add_value_clamped(2, 10);
            resident_msg_box_init_localized(0x1288, 10, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            moby_mark_spawned(moby);
            return;
        }
    }
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8), 0.04f);
    glow_ring_draw_sprites(moby);
}

extern int g_glow_ring_follow_moby __attribute__((sda));

extern void glow_l05_ring_draw(char *);

extern int g_glow_ring_target_moby __attribute__((sda));

extern void glow_l05_ring_draw_3(char *);

/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_b(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    float distance;

    if (g_glow_ring_target_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_ring_target_moby + 0x10), moby + 0x10);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_ring_target_moby + 0x10), pvars + 0x40,
                         0.008888889104127884f, 0.0033333334140479565f, 1.0666667222976685f);
            goto check_scale;
        }
        if (distance < 60.0f) {
            float *class_data = *(float **)(moby + 0x24);
            float size = class_data[9] * 0.02222222276031971f * distance;

            *(float *)(moby + 0x2C) = size;
            {
                float min_size = class_data[9] * 0.30000001192092896f;

                if (size < min_size)
                    *(float *)(moby + 0x2C) = min_size;
            }
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_ring_target_moby + 0x10), pvars + 0x40,
                         0.0055555556900799274f, 0.0016666667070239782f, 0.5f);
        }
    check_scale:
        if (distance < 0.5f) {
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            slot_add_value_clamped(1, 10);
            resident_msg_box_init_localized(0x1286, 10, -1);
            moby_mark_spawned(moby);
            return;
        }
    }
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8), 0.04f);
    glow_l05_ring_draw_3(moby);
}

/* Same shape as func_L05_004260B8, on its own data slot and with its own tail. */
/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_c(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    float distance;

    if (g_glow_ring_follow_moby != 0) {
        distance = fast_vec_dist((void *)(g_glow_ring_follow_moby + 0x10), moby + 0x10);

        if (g_current_map_index == 0x14) {
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_ring_follow_moby + 0x10), pvars + 0x40,
                         0.008888889104127884f, 0.0033333334140479565f, 1.0666667222976685f);
            goto check_scale;
        }
        if (distance < 60.0f) {
            float *class_data = *(float **)(moby + 0x24);
            float size = class_data[9] * 0.02222222276031971f * distance;

            *(float *)(moby + 0x2C) = size;
            {
                float min_size = class_data[9] * 0.30000001192092896f;

                if (size < min_size)
                    *(float *)(moby + 0x2C) = min_size;
            }
            vec_spring_to_target(moby + 0x10, (void *)(g_glow_ring_follow_moby + 0x10), pvars + 0x40,
                         0.0055555556900799274f, 0.0016666667070239782f, 0.5f);
        }
check_scale:
        if (distance < 0.5f) {
            slot_add_value_clamped(3, 10);
            resident_msg_box_init_localized(0x1287, 10, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            moby_mark_spawned(moby);
            return;
        }
    }
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8), 0.04f);
    glow_l05_ring_draw(moby);
}

extern void glow_l05_ring_draw_4(void *);

/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
/* Flies the pickup toward the player and gives a reward when it arrives. */
void space_pickup_home_and_reward_d(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    float distance;

    if (g_glow_ring_draw_target_moby != 0) {
        char *position = moby + 0x10;
        char *class_data;
        float size;
        float min_size;

        distance = fast_vec_dist((char *)g_glow_ring_draw_target_moby + 0x10, position);
        if (g_current_map_index == 0x14) {
            vec_spring_to_target(position, (char *)g_glow_ring_draw_target_moby + 0x10, pvars + 0x40,
                          0.008888889f, 0.0033333333f, 1.0666667f);
        } else {
            if (distance < 60.0f) {
                class_data = *(char **)(moby + 0x24);
                size = *(float *)(class_data + 0x24) * 0.022222222f * distance;
                *(float *)(moby + 0x2C) = size;
                min_size = *(float *)(class_data + 0x24) * 0.3f;
                if (min_size > size)
                    *(float *)(moby + 0x2C) = min_size;
                vec_spring_to_target(position, (char *)g_glow_ring_draw_target_moby + 0x10, pvars + 0x40,
                              0.0055555556f, 0.0016666667f, 0.5f);
            }
        }
        if (distance < 0.5f) {
            slot_add_value_clamped(4, 1);
            resident_msg_box_init_localized(0x1285, 1, -1);
            snd_play_from_class_bank(0xC, 0, moby, 0xFBF);
            moby_mark_spawned(moby);
            return;
        }
    }
    *(float *)(moby + 0xF8) = FastAddRotations(*(float *)(moby + 0xF8), 0.04f);
    glow_l05_ring_draw_4(moby);
}

typedef union { int q __attribute__((mode(TI))); float f[4]; } Vector;
typedef struct {
    float direction[4]; void *attacker; int flags; u8 kind, mode; u16 object_class;
    float damage; int enabled; float field24;
} Impact;
extern void stub_l05_empty(void *);
extern int math_fast_float_d(void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern void part_spawn_sprite_pair_burst(void *, int, u32, void *);
extern float coll_project_point_on_segment(void *, void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void QueueMobyImpact(void *, Impact *);
extern void light_spot_add_nearby_object(void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_draw_energy_blast(void *);
extern char g_projectile_target_pos[], g_hero_l05_state[];
extern u8 *g_nearby_l05_mobys[];
extern float g_equipment_trigger_radius __attribute__((sda));

/* Per-frame update of an enemy shot: moves it and removes it when its timer expires or it leaves
   the 2..1021 world box. Unless the word at pvars +0x38 is set, it damages what it flies into
   (the world, the hero within the trigger radius, or mobys along its path) and queues its energy
   blast for drawing. */
void UpdateFeltzinProjectile(u8 *moby)
{
    Vector previous_position;
    Impact impact __attribute__((aligned(16)));
    Vector point, delta, closest;
    u8 *pvars = *(u8 **)(moby + 0x68);
    int hit_count, i;

    qcopy(&previous_position, moby + 0x10);
    stub_l05_empty(moby);
    FastVecAdd(moby + 0x10, moby + 0x10, pvars + 0x10);
    if (math_fast_float_d(pvars) != 0) {
        moby_mark_spawned(moby);
        return;
    }
    if (*(float *)(moby + 0x10) < 2.0f || *(float *)(moby + 0x10) > 1021.0f ||
        *(float *)(moby + 0x14) < 2.0f || *(float *)(moby + 0x14) > 1021.0f ||
        *(float *)(moby + 0x18) < 2.0f || *(float *)(moby + 0x18) > 1021.0f) {
        if (*(int *)(pvars + 0x38) == 0) {
            moby_mark_spawned(moby);
            return;
        }
    }
    if (*(int *)(pvars + 0x38) != 0) {
        if (vec_distance_xy(moby + 0x10, g_hero_l05_state + 0x140) < 2.0f) {
            moby_mark_spawned(moby);
            return;
        }
    }
    if (*(int *)(pvars + 0x38) != 0)
        goto finish;
    impact.attacker = moby;
    impact.flags = 0x110000;
    if (*(int *)(pvars + 0x30) != 0)
        impact.damage = 3.0f;
    else
        impact.damage = 1.0f;
    impact.enabled = 1;
    qcopy(impact.direction, pvars + 0x10);
    vec_scale_to_length(impact.direction, impact.direction, 1.0f);
    impact.kind = 1;
    impact.mode = 1;
    impact.direction[3] = 5627.9248046875f;
    impact.object_class = *(u16 *)(moby + 0xAA);
    /* The last Impact word is read by the receiver but not initialized by retail. */
    *(float *)(pvars + 0x3C) += *(float *)(pvars + 0x40);
    if (CollLine(&previous_position, moby + 0x10, 0, *(void **)(pvars + 4), &impact) != 0 &&
        GetCollHitMaterial() != 6) {
        snd_play_from_class_bank(7, 0, (char *)moby, 0xFBF);
        part_spawn_sprite_pair_burst(g_projectile_target_pos, 20, *(u32 *)(pvars + 0x24), moby);
        moby_mark_spawned(moby);
        return;
    }
    if (*(s16 *)(*(u8 **)(pvars + 4) + 0xAA) != 0xFBF) {
        coll_project_point_on_segment(&point, &previous_position, moby + 0x10, g_hero_l05_state + 0x140);
        if (fast_vec_dist(&point, g_hero_l05_state + 0x140) < g_equipment_trigger_radius) {
            snd_play_from_class_bank(7, 0, (char *)moby, 0xFBF);
            {
                char *camera = g_hero_l05_state;
                *(int *)(camera + 0x16C) = 0;
                *(int *)(camera + 0x168) = 30;
                *(float *)(camera + 0x160) = 0.05f;
            }
            part_spawn_sprite_pair_burst(&point, 20, *(u32 *)(pvars + 0x24), moby);
            moby_mark_spawned(moby);
            return;
        }
        goto finish;
destroy:
        moby_mark_spawned(moby);
        return;
    }
    lerp_vector(&point, &previous_position, moby + 0x10, 0.5f);
    FastVecSub(&delta, moby + 0x10, &previous_position);
    hit_count = coll_process_hit(&point, 1, *(void **)(pvars + 4), 0, FastVecLength(&delta));
    if (hit_count != 0) {
        for (i = 0; i < hit_count; i++) {
            coll_project_point_on_segment(&closest, &previous_position, moby + 0x10, g_nearby_l05_mobys[i] + 0x10);
            FastVecSub(&delta, g_nearby_l05_mobys[i] + 0x10, &closest);
            if (FastVecLength(&delta) < *(float *)(pvars + 0x3C)) {
                snd_play_from_class_bank(7, 0, (char *)moby, 0xFBF);
                part_spawn_sprite_pair_burst(&closest, 20, *(u32 *)(pvars + 0x24), moby);
                QueueMobyImpact(g_nearby_l05_mobys[i], &impact);
                goto destroy;
            }
        }
    }
finish:
    light_spot_add_nearby_object(moby);
    gfx_add_draw_callback_third(gfx_draw_energy_blast, moby);
}

extern void FastVecScale(void *, void *, float);
extern int coll_test_point(void *, int, void *, float);
extern void projectile_apply_impact_sparks(void *, void *, void *);
extern void *part_spawn_shockwave_burst(void *, int, int, int, int, int, int, int, int, int, int, float);
extern unsigned char *space_explosion_allocate_slot(void *, int, int);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern char *part_spawn_trailing_spark(void *, void *, int, int, int, int, float);
extern float g_projectile_hit_radius_alt __attribute__((sda));
extern float g_projectile_hit_radius_normal __attribute__((sda));
extern char g_projectile_pos_scratch[], g_collision_l05_result[];
extern u8 *g_particle_params_table[] NOT_SDA;

typedef struct { char pad[0x18]; char *hit; int count; int point[4]; } Collision;

/* End of a shot's flight: the optional burst, then the object is removed. */
static __inline__ void ShotEndFlight(char *object, char *state)
{
    if (*(int *)(state + 0x2C)) {
        if (*(int *)(state + 0x24))
            part_spawn_shockwave_burst(object + 0x10, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
        space_explosion_allocate_slot(object + 0x10, 0, 0);
    }
    moby_mark_spawned(object);
}

/* Per-frame update of a shot: moves it, removes it when it leaves the 2..1021 world box or expires
 * (with a last collision test), and otherwise tests for a hit and leaves a three-step trail.
 * The end-of-flight code is expanded once per exit and jump2 cross-jumps the copies. The two
 * collision.point loads merge through their shared REG_EQUIV constant, which leaves a dead lui
 * before the impact code, so one shared label does not reproduce it.
 */
void UpdateProjectile(char *moby)
{
    float previous_position[4], trail_position[4], trail_step[4], trail_velocity[4];
    char *pvars = *(char **)(moby + 0x68);
    int hit;
    int i;
    char *particle;
    float value;
    float angle;
    float radius;
    float x;
    Collision *collision;

    qcopy(previous_position, moby + 0x10);
    FastVecAdd(moby + 0x10, moby + 0x10, pvars);
    *(float *)(moby + 0x2C) += 0.07f;
    if (*(float *)(moby + 0x2C) > *(float *)(*(char **)(moby + 0x24) + 0x24))
        *(float *)(moby + 0x2C) = *(float *)(*(char **)(moby + 0x24) + 0x24);
    if (math_fast_float_d(pvars + 0x18)) {
        moby_mark_spawned(moby);
        return;
    }
    x = *(float *)(moby + 0x10);
    value = 2.0f;
    if (x < value || x > 1021.0f
        || *(float *)(moby + 0x14) < value || *(float *)(moby + 0x14) > 1021.0f
        || *(float *)(moby + 0x18) < value || *(float *)(moby + 0x18) > 1021.0f) {
        moby_mark_spawned(moby);
        return;
    }
    if (math_fast_float_d(pvars + 0x28)) {
        hit = 0;
        radius = *(int *)(pvars + 0x24) ? g_projectile_hit_radius_alt : g_projectile_hit_radius_normal;
        if (coll_test_point(moby + 0x10, 16, *(void **)(pvars + 0x20), radius)) {
            hit = 1;
            qcopy(moby + 0x10, g_projectile_pos_scratch);
        }
        if (hit || CollLine(previous_position, moby + 0x10, 16, *(void **)(pvars + 0x20), 0)) {
            collision = (Collision *)g_collision_l05_result;
            if (collision->hit) {
                snd_play_from_class_bank(7, 0, moby, 0xFBF);
                qcopy(moby + 0x10, &collision->point);
                projectile_apply_impact_sparks(moby, pvars, moby + 0x10);
                ShotEndFlight(moby, pvars);
                return;
            }
        }
        ShotEndFlight(moby, pvars);
        return;
    }
    if (GetCollHitMaterial() != 6) {
        hit = 0;
        radius = 1.0f;
        if (*(int *)(pvars + 0x24))
            radius = 1.5f;
        if (coll_test_point(moby + 0x10, 16, *(void **)(pvars + 0x20), radius)) {
            hit = 1;
            qcopy(moby + 0x10, g_projectile_pos_scratch);
        }
        if (hit || CollLine(previous_position, moby + 0x10, 16, *(void **)(pvars + 0x20), 0)) {
            snd_play_from_class_bank(7, 0, moby, 0xFBF);
            qcopy(moby + 0x10, &((Collision *)g_collision_l05_result)->point);
            projectile_apply_impact_sparks(moby, pvars, moby + 0x10);
            ShotEndFlight(moby, pvars);
            return;
        }
    }
    qcopy(trail_position, previous_position);
    FastVecSub(trail_step, moby + 0x10, previous_position);
    FastVecScale(trail_step, trail_step, 0.333f);
    for (i = 2; i >= 0; i--) {
        FastVecAdd(trail_position, trail_position, trail_step);
        value = math_random_angle();
        angle = math_random_angle();
        vec_build_spherical_offset(trail_velocity, 0.012500001f, value, angle);
        if (*(int *)(pvars + 0x24)) {
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4FFF0040, 0x1FFF0040, 10, 1, 30000.0f);
            if (particle)
                particle[2] = g_particle_params_table[97][7];
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4FFF2040, 0x1FFF2040, 10, 1, 15000.0f);
        } else {
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4F00FF20, 0x1F00FF20, 10, 1, 30000.0f);
            if (particle)
                particle[2] = g_particle_params_table[97][7];
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4F20FF20, 0x1F20FF20, 10, 1, 15000.0f);
        }
        if (particle)
            particle[2] = g_particle_params_table[97][7];
    }
}
