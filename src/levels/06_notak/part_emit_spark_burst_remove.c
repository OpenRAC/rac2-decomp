#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "pvars/fragment_burst.h"
#include "pvars/moby4070.h"
#include "pvars/notak_linked_rotation.h"
#include "pvars/notak_linked_trigger.h"
#include "pvars/particle_emitter4075.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/impact.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"

extern void part_spawn_scaled_bolts(struct Moby *moby, int multiplier, float height);

/* The private data of the object, as far as this file uses it. */
typedef struct NotakProjectileDrawVars {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} NotakProjectileDrawVars;

extern u8 *g_moby_l06_table MACRO_ADDR;
extern short g_trail_active_timers[] __attribute__((sda));
extern short g_trail_alpha_timers[] __attribute__((sda));
extern char g_trail_vertex_buffer[];
extern void DrawNotakRibbonWithHalo(char *, int, int, float, float, float, int);
extern void gfx_l06_draw_facing_glow_sprite(char *);

extern void refresh_moby_spatial_bounds(char *);

extern void part_spawn_masked_debris(char *, int, void *, float, float, float, float, int);
/* Keep this absolute address as one assembler macro under -G0. */
extern char g_effect_vector[] __attribute__((sda));
extern void moby_set_byte_on_group(int, int);
extern void part_emit_facing(char *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

extern char g_hero_l06_position[];
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

extern char *g_camera_l06_state_ptr[];

extern char *cam_find_record(int);


extern void moby_set_state(char *, int, int);

extern void DeleteMoby(char *);

extern void SpawnExplosionEffects(void *, void *, int, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);


extern void flying_fragment_update(Moby *);

extern int GetFirstMobyInGroup(char **, int, int, int);

extern int GetNextMobyInGroup(char **, char *, int, int);


extern void *moby_get_hit(char *, int, int);

extern void part_spawn_debris_mask(char *, int, void *, int, float, float, float, float);


extern float g_spark_burst_threshold __attribute__((sda));

extern float g_level_float_param __attribute__((sda));


extern void part_l01_spawn_ring_of_sparks(char *, int, float, float, float, float);


extern double __extendsfdf2(float);
extern void STUB_printf(char *, ...);
extern char g_str_spark_burst_debug[];
extern void SpawnTintedEffects(char *, void *, float, int, int, void *, float, float, unsigned int, float, int);
/* Throws a burst of sparks out from the object, then removes it. */
void part_emit_spark_burst_remove(char *moby) {
    float pos[4], vel[4];
    int count = 13, i;
    if (g_spark_burst_threshold < 0.9f && g_level_float_param < 0.9f) count = 40;
    for (i = 0; i < count; i++) {
        pos[0] = math_random_float_range(-8.045f, 8.045f);
        pos[1] = math_fabs(pos[0] * 0.12430081f) * 1.745f;
        pos[2] = math_random_float_range(0.0f, 3.99f);
        vel[0] = pos[0] * 0.0041433605f;
        vel[1] = -PER_SEC(8);
        vel[2] = math_random_float_range(3.0f, 7.0f) * PER_SEC(1);
        matrix_mul_vec3(pos, pos, moby + 0xC0);
        FastVecAdd(pos, pos, moby + 0x10);
        matrix_mul_vec3(vel, vel, moby + 0xC0);
        STUB_printf(g_str_spark_burst_debug, __extendsfdf2(pos[0]), __extendsfdf2(pos[1]), __extendsfdf2(pos[2]), __extendsfdf2(vel[0]), __extendsfdf2(vel[1]), __extendsfdf2(vel[2]));
        SpawnTintedEffects(moby, pos, 0.0f, 1, 1, vel, 3.0f, 1.0f, 0x50808040, 5.5f, 0);
        PlayMobySound(0, 0, moby);
    }
    DeleteMoby(moby);
}

extern void refresh_moby_spatial_bounds(char *);

/* Spawns a chained segment from the record at +0x68 and recurses while length remains. */
char *chained_segment_spawn(Moby *moby)
{
    NotakLinkedRotationVars *vars = moby->pvars;
    Moby *segment = 0;
    NotakLinkedRotationVars *segment_vars;
    float angle;
    float dir_tag;
    float seg_length;

    if (vars->segment_length > 0.0f) {
        segment = CreateMoby(0xFE2 /* moby class 4066 */);
        if (segment != 0) {
            segment->in_view = 1;
            segment->update_dist = 0xFF;
            segment->draw_dist = 0xFF;
            segment->state = 1;
            segment_vars = segment->pvars;
            segment->scale = moby->scale;
            segment->light = moby->light;
            *(char **)&segment_vars->sound = moby;
            segment_vars->linked_moby = vars->linked_moby;
            seg_length = vars->seg_length;
            segment_vars->seg_length = seg_length;
            segment_vars->segment_length = vars->segment_length - seg_length;
            angle = FastAddRotations(moby->rot[2], PI);
            segment_vars->angle = angle;
            qcopy(segment->rot, moby->rot);
            segment->rot[2] = angle;
            dir_tag = vars->dir_tag;
            if (dir_tag == 0.0001f)
                segment_vars->dir_tag = 1.0f;
            else if (dir_tag == -0.0001f)
                segment_vars->dir_tag = -1.0f;
            else if (dir_tag == 1.0f)
                segment_vars->dir_tag = -0.0001f;
            else if (dir_tag == -1.0f)
                segment_vars->dir_tag = 0.0001f;
            moby_transform_joint_to_world((char *)segment_vars->sound, 0, segment->position);
            refresh_moby_spatial_bounds(segment);
            if (segment_vars->segment_length > 0.0f)
                chained_segment_spawn(segment);
        }
    }
    return segment;
}

/* Draws every active ribbon trail of the projectile, then its glowing sprite. */
void projectile_draw_trails(Moby *moby)
{
    NotakProjectileDrawVars *vars = moby->pvars;
    char *trail = g_trail_vertex_buffer;
    short *alpha_timers = g_trail_alpha_timers;
    short *active_timers = g_trail_active_timers;
    int i;

    for (i = 5; i >= 0; i--) {
        if (*active_timers != 0) {
            float alpha_float = IntToFloat(*alpha_timers);
            int alpha = FloatToInt(alpha_float);

            DrawNotakRibbonWithHalo(trail + vars->unk_48 * 0x180, alpha, alpha, 0.025f, 0.5f, 0.2f, 4);
        }
        trail += 0x40;
        alpha_timers++;
        active_timers++;
    }
    gfx_l06_draw_facing_glow_sprite(moby);
}

/* Emits paired particles with opposite spin and randomized velocities. */
void part_emit_paired_spin(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    Particle *particle;
    FastVecSub(direction, (float *)g_hero_l06_position, pos);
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
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, math_random_float_range(0.05f, 3.0f) * PER_SEC(1));
        velocity[2] = math_random_float_range(1.0f, 5.0f) * PER_SEC(1);
        FastVecAdd(origin, pos, offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 60, size * 0.1f, size, 0x7F801010, 0, sign, velocity, 0.002f, 0);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 60, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0.002f, 0);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}


/* A path of the level: points joined by straight pieces. */
typedef struct LevelPath {
    s32 count;
    s32 pad04[3];
    /* 0x10 count of them. w is the length of the piece that starts here; until the camera starts it can be a field of
       view in degrees (0 for none). In a path that is a wall it is not 0 where the wall stands: a floor button sets it
       to 0 (FloorButtonVars.wall_mark). On Rilgar also: how far a scenery ship leans at the point, -1 in the first one
       until that is worked out; on the way round of the hoverboard race the number of the branch that starts there, 0
       for none; and on such a branch 1 where the jump starts and 2 where it lands. Some mobys of Hoven, Gaspar and
       Pokitaru read other marks from it. */
    Vec4A points[1];
} LevelPath;

/* Fills in the length of each segment of a closed path of points. */
/* rac1-decomp src/overlays/l07_umbris/taxi_platform.c: cache_path_segment_lengths() */
void path_l06_compute_segment_lengths(LevelPath *path) {
    int i;
    if (path != 0) {
        for (i = 0; i < path->count; i++) {
            path->points[i].w = fast_vec_dist(&path->points[i], &path->points[(i + 1) % path->count]);
        }
    }
}

/* Works out how much room there is above the object and returns a size class (0, 1 or 2). */
int actor_classify_headroom(Moby *moby, Moby4070Vars *vars)
{
    float height = coll_get_ground_height_under_object(moby->position);
    float gap;

    vars->height = height;
    gap = *(float *)vars->ceiling - height;
    vars->hover_z = height + gap * 0.5f;
    if (gap < 0.41f) {
        return 2;
    }
    if (0.68f < gap) {
        return 0;
    }
    return 1;
}

/* Starts the animation and state that match the object's size class. */
void actor_start_size_anim(Moby *moby)
{
    switch (moby->command) {
    case 0:
        if (moby->next_seq != 0) {
            anim_start_blended((char *)moby, 0, 0, 0xA);
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->next_seq != 3) {
            anim_start_blended((char *)moby, 3, 0, 0xA);
        }
        moby->state = 7;
        break;
    case 2:
        if (moby->next_seq != 9) {
            anim_start_blended((char *)moby, 9, 0, 0xA);
        }
        moby->state = 0xF;
        break;
    }
}


/* Sweeps for a free heading when a sweep is pending, else (or when none is free) faces the
   target. The found block before the sweep is what puts the flag test's fallback on its own
   branch: its store goes into the sweep's branch-likely slot, leaving that branch behind. */
void actor_choose_free_heading(Moby *moby, Moby4070Vars *vars)
{
    float probe_point[3];
    char *path;
    float heading;
    float step_size;
    float swept_angle;

    if (vars->timer != 0)
        goto search;
    goto fallback;
found:
    vars->target_heading = heading;
    return;
search:
    probe_point[0] = FastCos(moby->rot[2]) * 5.2f;
    probe_point[1] = FastSin(moby->rot[2]) * 5.2f;
    probe_point[2] = 0.0f;
    FastVecAdd(probe_point, probe_point, moby->position);
    path = vars->path;
    if (point_in_path_xy(probe_point, path + 0x10, *(int *)path) != 0 &&
        CollLine(moby->position, probe_point, 0x24, moby, 0) == 0 &&
        coll_test_point(probe_point, 0x24, moby, 1.5f) == 0)
        return;
    step_size = math_fabs(vars->turn_step);
    heading = moby->rot[2];
    swept_angle = 0.0f;
    do {
        heading = FastAddRotations(heading, vars->turn_step);
        probe_point[0] = FastCos(heading) * 5.2f;
        probe_point[1] = FastSin(heading) * 5.2f;
        probe_point[2] = 0.0f;
        FastVecAdd(probe_point, probe_point, moby->position);
        path = vars->path;
        if (point_in_path_xy(probe_point, path + 0x10, *(int *)path) == 0 ||
            CollLine(moby->position, probe_point, 0x24, moby, 0) != 0 ||
            coll_test_point(probe_point, 0x24, moby, 1.5f) != 0) {
            swept_angle += step_size;
            continue;
        }
        goto found;
    } while (swept_angle < DEG(360));
fallback:
    vars->target_heading = fast_arc_tan(vars->goal[0] - moby->position[0],
                                         vars->goal[1] - moby->position[1]);
}

/* Eases the object's height toward the stored target height using the vertical velocity, adding
   a downward pull when it is near the ceiling value, and halves the horizontal velocity after a
   collision. The three floats are probably acceleration, deceleration and maximum speed. */
void actor_apply_fall_move(Moby *moby, Moby4070Vars *vars, float accel, float decel, float max_speed)
{
    char position[16];
    Moby4070Vars *vars_copy = vars;

    if (*(float *)vars->ceiling - 0.3f < moby->position[2]) {
        vars->drift[2] -= PER_SEC(9.8f);
    }
    qcopy(position, moby->position);
    math_step_value_toward_target(position + 8, &vars_copy->drift[2], vars_copy->hover_z, accel, decel, max_speed);
    if (math_blend_scaled_count(moby, vars_copy->drift, 0x400, 0x10, 1.0f, 0.0f) != 0) {
        FastVecScale(vars_copy->drift, vars_copy->drift, 0.5f);
    }
}

/* Speeds up when the object faces within the first angle of the wanted heading, slows down when
   it is off by more than the second, clamps the speed, and writes the velocity along the current
   heading. Returns 1 when speeding up. */
int actor_adjust_speed_facing(Moby *moby, Moby4070Vars *vars, float target_heading, float speed_up_angle, float accel, float slow_down_angle, float decel,
                      float max_speed, float min_speed)
{
    float speed = vec_length_xy(vars->drift);
    float heading_error = FastDiffRots(moby->rot[2], target_heading);
    int speeding_up = 0;

    if (heading_error < speed_up_angle) {
        speed += accel;
        speeding_up = 1;
    } else if (slow_down_angle < heading_error) {
        speed -= decel;
    }
    if (max_speed < speed) {
        speed = max_speed;
    } else if (speed < min_speed) {
        speed = min_speed;
    }
    vars->drift[0] = FastCos(moby->rot[2]) * speed;
    vars->drift[1] = FastSin(moby->rot[2]) * speed;
    return speeding_up;
}

extern float moby_get_anim_value(char *);
extern void make_hit_descriptor(void *, char *, int, void *, float);
extern int coll_process_hit(void *, float, int, char *, void *);
extern void *g_hit_l06_result;

/* If the object is in the given state and animation and its animation value lies between the two
   bounds, tests a hit ahead of it. When the hit is the expected target, reverses the stored
   velocity, gives it a small downward speed, starts the follow-up animation and enters the next
   state. */
void actor_try_pickup_transition(Moby *moby, float anim_min, char *vars, float anim_max, int state, int anim_id, float hit_speed, float hit_power, float hit_radius,
                       int next_anim, int anim_arg, int next_state, void *target)
{
    float impulse[4] __attribute__((aligned(16)));
    char hit_desc[0x30] __attribute__((aligned(16)));
    float hit_point[4] __attribute__((aligned(16)));
    float anim_value = moby_get_anim_value(moby);
    char *velocity;

    if (moby->state == state && moby->seq == anim_id && anim_min < anim_value && anim_value < anim_max) {
        velocity = vars + 0xC0;
        vec_scale_to_length((char *)impulse, velocity, hit_speed);
        impulse[2] = 1.0f;
        make_hit_descriptor(hit_desc, moby, 1, impulse, hit_power);
        moby_transform_joint_to_world(moby, 0, hit_point);
        if (coll_process_hit(hit_point, hit_radius, 0x21, moby, hit_desc) != 0 && g_hit_l06_result == target) {
            FastVecScale(velocity, velocity, -1.0f);
            *(float *)(vars + 0xC8) = -0.05f;
            if (moby->next_seq != next_anim)
                anim_start_blended(moby, next_anim, anim_arg, 5);
            moby->state = next_state;
        }
    }
}


extern int func_0031EBF8(f32, void *, int, void *);

extern void *g_hit_l06_result;

/* Checks whether a short probe from the object hits the given thing; returns 1 if it does. */
int actor_probe_hits_target(void *moby, void *expected, f32 reach) {
    char probe[16];
    int hit_result;

    moby_transform_joint_to_world(moby, 0, probe);
    hit_result = func_0031EBF8(reach, probe, 0x21, moby);
    if (hit_result != 0) {
        if (g_hit_l06_result == expected) {
            return 1;
        }
    }
    return 0;
}

/* Returns 1 if another object of the same group is in a state between the two given values. */
/* rac1-decomp src/overlays/l07_umbris/taxi_platform.c: test_other_group_moby_state_range() */
int group_is_member_in_state_range(Moby *moby, int first_state, int last_state) {
    Moby *other = 0;
    if (!GetFirstMobyInGroup(&other, moby->group, 0, 0)) {
        if (other) {
            do {
                if (other != moby) {
                    int state = other->state;
                    if (state >= first_state) {
                        if (state <= last_state) {
                            goto found;
                        }
                    }
                }
                if (GetNextMobyInGroup(&other, (void *)other, 0, 0))
                    break;
            } while (other);
        }
    }
    return 0;
found:
    return 1;
}

/* When hit, bursts into a spray of pieces and removes itself. */
void burst_on_hit_update(Moby *moby)
{
    Impact *hit;
    int count;

    if (moby->state == 0) {
        moby->state = 1;
        moby->flags |= 0x800;
    }

    hit = moby_get_hit(moby, 0x4010000, 0);
    if (hit != 0 && *(short *)(*(char **)(&hit->source) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        count = 3;
        if (g_spark_burst_threshold < 0.9f && g_level_float_param < 0.9f)
            count = 0xE;

        part_l01_spawn_ring_of_sparks(moby, count, 0.0f, 3.263f, 1.974f,
                          PER_SEC(7));
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
    } else {
        moby->hit_slot = 0xFF;
    }
}

/* Waits until hit, then bursts into fragments and removes itself. */
void fragment_burst_update(Moby *moby)
{
    FragmentBurstVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (vars->has_burst == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = 0xFF;
        break;
    case 2: {
        char offset[16];

        FastVecScale(offset, (char *)moby->rot_rows[1], -PER_SEC(2));
        part_spawn_debris_mask((char *)moby, 3, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}

/* Looks up the object bound to the given flags; unless the hit object's own field says
   0xFE5, it starts a smoke emitter, spawns one particle with the level's own callback
   and six more in a loop, then clears the object's byte at 0xA8. */
void debris_burst_on_hit(Moby *moby)
{
    Impact *hit;
    char *piece;
    float velocity[3];
    int i;

    hit = moby_get_hit(moby, 0x4010001, 0);
    if (hit != 0 && *(short *)(*(char **)(&hit->source) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        PlayMobySound(0, 0, moby);
        SpawnExplosionEffects(moby, moby->position, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 0.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        vec_random_direction(velocity, PER_SEC(2), PER_SEC(4));
        velocity[2] = math_fabs(velocity[2]);
        piece = cam_moby_create(moby, 1, moby->oclass, 6, moby->position, moby->rot,
                          velocity, 1, math_random_signed_float_range(20.0f, 45.0f), 15.0f);
        if (piece != 0) {
            *(void (**)(void))(piece + 0x64) = (void (*)(void))flying_fragment_update;
        }
        for (i = 0; i < 6; i++) {
            vec_random_direction(velocity, PER_SEC(6), PER_SEC(12));
            velocity[2] = math_fabs(velocity[2]);
            cam_moby_create(moby, 2, moby->oclass, i, moby->position, moby->rot,
                          velocity, 0xFF, math_random_signed_float_range(20.0f, 45.0f),
                          math_random_float_range(15.0f, 25.0f));
        }
        PlayMobySound(1, 0, moby);
        part_spawn_scaled_bolts(moby, 1, 0.0f);
        DeleteMoby(moby);
    }
    moby->hit_slot = 0xFF;
}

/* Updates a flying fragment: it flies until it lands, then fades out and disappears. */
void flying_fragment_update(Moby *moby)
{
    switch (moby->state) {
    case 0:
        if (cam_moby_update((char *)moby) != 0) {
            moby_set_state((char *)moby, 1, -1);
            moby->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update((char *)moby);
        if (moby->alpha < 2) {
            DeleteMoby((char *)moby);
        } else {
            moby->alpha -= 2;
        }
        break;
    }
}

/* Updates an emitter that rests, then spits particles while the hero is near, and bursts when hit. */
void particle_l06_emitter_update(Moby *moby)
{
    ParticleEmitter4075Vars *vars = moby->pvars;
    char *hit;
    float pos[4];
    moby->alpha = 0x80;
    if (!vars) {
        return;
    }
    hit = (char *)moby_get_hit(moby, 0x4010000, 0);
    if (hit && *(short *)(*(char **)(hit + 0x20) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        if (moby->state == 1) {
            moby_set_byte_on_group(moby->group, 0);
        }
        PlayMobySound(1, 0, moby);
        *(VecQuad *)pos = 0;
        pos[2] = 1.0f;
        FastVecAdd(pos, pos, moby->position);
        SpawnExplosion(pos, 1.25f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
        part_spawn_masked_debris(moby, 0x7F, g_effect_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        part_spawn_scaled_bolts(moby, 1, 0.0f);
        DeleteMoby(moby);
    }
    switch (moby->state) {
    case 0:
        moby->alpha = 0x80;
        vars->burst_delay = math_random_int_range(40, 250);
        moby->state = 2;
        vars->voice_index = -1;
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 32.0f) {
            part_emit_facing(moby);
        }
        if (fast_dec_word_timer(&vars->spark_delay)) {
            vars->burst_delay = math_random_int_range(200, 250);
            if (vars->voice_index != -1) {
                VoicePoolRow *sound = VOICE_ROW(vars->voice_index);
                if ((char *)sound->voice.moby == moby && sound->voice.state) {
                    snd_stop_voice(vars->voice_index);
                }
            }
            vars->voice_index = -1;
            moby->state = 2;
            moby_set_byte_on_group(moby->group, 0);
        }
        break;
    case 2:
        if (fast_dec_word_timer(vars) && moby->command == 0) {
            VoicePoolRow *sound;
            vars->spark_delay = math_random_int_range(200, 250);
            sound = VOICE_ROW(vars->voice_index);
            if ((char *)sound->voice.moby != moby || !sound->voice.state) {
                vars->voice_index = PlayMobySound(0, 4, moby);
            }
            moby->state = 1;
            moby_set_byte_on_group(moby->group, 1);
        }
        break;
    }
    moby->hit_slot = 0xFF;
}

/* Waits for the first linked object to reach state 2 while the second one still exists, then
   fires the camera trigger and copies state 2. It re-arms when the first object leaves that
   state. */
void linked_trigger_update(Moby *moby)
{
    NotakLinkedTriggerVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        break;
    case 1: {
        int first_index = vars->first_index;
        char *moby_table = (char *)g_moby_l06_table;
        char *first_moby = (char *)(moby_table + (first_index << 8));
        int first_state = ((Moby *)first_moby)->state;
        int second_index;
        Moby *second_moby;

        if (first_state != 2) {
            break;
        }
        second_index = vars->second_index;
        second_moby = (char *)(moby_table + (second_index << 8));
        if (second_moby == 0) {
            break;
        }
        if (second_moby->state == MOBY_FREE) {
            break;
        }
        if (second_moby->state == MOBY_DELETED) {
            break;
        }
        cam_lock_entry(vars->camera);
        moby->state = first_state;
        break;
    }
    case 2: {
        int first_index = vars->first_index;
        char *first_moby = (char *)(g_moby_l06_table + (first_index << 8));

        if (((Moby *)first_moby)->state != 2) {
            moby->state = 1;
        }
        break;
    }
    }
}

/* Stores two values in the settings block of the object of kind 5, finding that object first if needed. */
void object_set_kind_five_settings(float value_a, float value_b)
{
    char *first = g_camera_l06_state_ptr[0];
    char *target;
    char *settings;

    if (*(short *)(first + 0x86) != 5) {
        target = cam_find_record(5);
    } else {
        target = first;
    }
    settings = *(char **)(target + 0x70) + 0xE0;
    *(float *)(settings + 0x44) = value_a;
    *(float *)(settings + 0x48) = value_b;
}
