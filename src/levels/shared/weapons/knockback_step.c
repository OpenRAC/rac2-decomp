#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern float moby_get_anim_value(struct Moby *moby);
extern int moby_is_in_special_class_range(struct Moby *moby);
extern void *moby_spawn_scaled_effect(void *data, float scale);
extern void part_spawn_sparks_around_moby(void *, void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float coll_get_ground_height_under_object(void *);
extern float MobySpringTurn(void *, float, void *, float, float, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern void moby_queue_hit(void *, int, int, void *, void *, float);
extern int CollLine(void *, void *, int, void *, int);
extern int coll_test_point(void *, int, void *, float);
extern int *g_candidate_list[];
extern Vec4 g_trace_start_pos, g_trace_hit_info;
/* Adapted from OpenRAC/rac1-decomp (GPL-3.0),
 * src/overlays/shared/moby_ground_collision.c, knockback_step. */
/* Drops a falling object under gravity, lands it on the ground and slides it along walls. Returns flags that say what it touched. */
int knockback_step(Moby *moby, Knockback *knock) {
    float start_pos[4];
    float probe_pos[4];
    float end_pos[4];
    float sweep_end[4];
    float hit_normal[4];
    float slide_vec[4];
    float speed, root0, root1, clamped_speed;

    Vec4 *hit;
    char *hit_record;
    int flags = 0;

    float unit_scale, ground_height, time_to_land, tmp, rate, one;
    int count, i;

    knock->velocity[2] = knock->velocity[2] - knock->gravity;
    if (knock->burns == 1) {
        if (knock->burn_particles != 0) {
            part_spawn_sparks_around_moby(moby, knock->velocity, (void *)(int)knock->burn_particles);
        }
    }

    speed = vec_length_xy(knock->velocity);
    tmp = (knock->phase == 2) ? 0.0f : knock->end_speed;
    ApproachValue(&speed, tmp, knock->drag);
    vec_set_length_xy(knock->velocity, knock->velocity, speed);
    if (knock->rise_speed < knock->velocity[2]) {
        knock->velocity[2] = knock->rise_speed;
    }

    qcopy(probe_pos, moby->position);
    probe_pos[2] = probe_pos[2] + knock->height;
    ground_height = coll_probe_ground_height_below(probe_pos, 0, 0.5f);
    if (GetCollHitMaterial() == 0) {
        if (knock->splash == 0.0f && ground_height <= probe_pos[2] && probe_pos[2] + knock->velocity[2] < ground_height) {
            knock->splash = 1.0f;
            probe_pos[2] = ground_height;
            moby_spawn_scaled_effect(probe_pos, 3.0f);
        }
        ground_height = coll_get_ground_height_under_object(moby->position);
    } else {
        if ((knock->flags & 0x10) || knock->phase == 2) {
            FastVecAdd(end_pos, moby->position, knock->velocity);
            if (coll_get_ground_height_under_object(end_pos) < ground_height - 0.25f) {
                vec_set_length_xy(knock->velocity, knock->velocity, 0.0f);
            }
        }
    }

    if (knock->splash != 0.0f) {
        if (knock->splash < 4.0f) {
            FastVecScale(knock->velocity, knock->velocity, 0.7f);
        }
        if (knock->splash < 7.0f) {
            knock->splash = knock->splash + 1.0f;
            knock->gravity = knock->gravity * 0.75f;
        }
    }
    if (moby->position[0] < 2.0f || 1021.0f < moby->position[0]
        || moby->position[1] < 2.0f || 1021.0f < moby->position[1]
        || moby->position[2] < 2.0f || 1021.0f < moby->position[2]) {
        flags = 0x100;
    }

    if (knock->land_anim_time != -1.0f && knock->top_anim_time != -1.0f) {
        switch (knock->phase) {
        case 0: {
            float fall_rate;
            float numerator0;
            fall_rate = math_fabs(knock->velocity[2] / knock->gravity);
            if (2.0f < fall_rate) {
                tmp = moby_get_anim_value(moby);
                numerator0 = knock->top_anim_time - tmp;
                rate = numerator0 / fall_rate;
                if (0.0f < rate) {
                    ApproachValue(&moby->anim_speed, rate, 0.1f);
                }
            }
            break;
        }
        case 1:
            tmp = moby_get_anim_value(moby);
            if (knock->land_anim_time <= tmp) {
                moby->anim_speed = 0;
            } else {
                float numerator1;
                float half_drop = knock->gravity * -0.5f;
                time_to_land = 60.0f;
                count = math_solve_quadratic(&root0, &root1, half_drop, knock->velocity[2] - half_drop, moby->position[2] - ground_height);
                if (count > 0 && 0.0f < root0 && root0 < time_to_land) {
                    time_to_land = root0;
                }
                if (time_to_land < 0.0001f) {
                    time_to_land = 0.0001f;
                }
                tmp = moby_get_anim_value(moby);
                numerator1 = knock->land_anim_time - tmp;
                rate = numerator1 / time_to_land;
                if (2.0f < rate) {
                    rate = 2.0f;
                } else if (rate < 0.0f) {
                    rate = 0.0f;
                }
                ApproachValue(&moby->anim_speed, rate, 0.1f);
            }
            break;
        case 2:
            moby->anim_speed = 1.0f;
            break;
        }
    }

    if (moby->anim_flags & MOBY_ANIM_ENDED) {
        flags |= 0x40;
    }
    if (!(knock->flags & 4)) {
        MobySpringTurn(moby, knock->yaw, &knock->turn_velocity, 0.02f, 0.3f, knock->turn_max);
    }

    i = 0;
    qcopy(start_pos, moby->position);
    start_pos[2] = start_pos[2] + knock->height;
    FastVecAdd(moby->position, moby->position, knock->velocity);
    qcopy(end_pos, moby->position);
    end_pos[2] = end_pos[2] + knock->height;
    FastVecAdd(sweep_end, end_pos, knock->velocity);
    count = coll_process_hit(sweep_end, IntToFloat(knock->radius) * 0.0010742187732830644f, 16, moby, 0);
    if (i < count) {
        int **list_ptr = g_candidate_list;
        int remaining = count;
        do {
            if (moby_is_in_special_class_range(*list_ptr) != 0) {
                moby_queue_hit((char *)*list_ptr, (int)moby, 0x10000, moby->position, knock->velocity, 1.0f);
            }
            list_ptr++;
        } while (--remaining != 0);
    }

    unit_scale = 0.0009765625f;
    tmp = FastVecLength(knock->velocity);
    if ((float)knock->radius * unit_scale < tmp) {
        CollLine(start_pos, end_pos, 36, moby, 0);
        qcopy(end_pos, &g_trace_start_pos);
    }
    if (coll_test_point(end_pos, 36, moby, IntToFloat(knock->radius) * unit_scale) != 0) {
        flags |= 2;
        hit = &g_trace_hit_info;
        qcopy(moby->position, hit);
        one = 1.0f;
        moby->position[2] = moby->position[2] - knock->height;
        vec_scale_to_length(hit_normal, (char *)hit + 0x10, one);
        if (0.7070000171661377f <= hit_normal[2]) {
            float impact = FastVecDot(knock->velocity, hit_normal);
            if (impact < 0.0f) {
                hit_record = (char *)hit - 0x30;
                if (*(int *)(hit_record + 0x18) == 0 || *(int *)(hit_record + 0x1C) > 0) {
                    flags |= 1;
                    knock->phase = 2;
                }
                vec_scale_to_length(slide_vec, hit_normal, impact);
                FastVecSub(knock->velocity, knock->velocity, slide_vec);
                if (knock->phase == 2) {
                    clamped_speed = FastVecLength(knock->velocity);
                    ApproachValue(&clamped_speed, 0.0f, knock->gravity);
                    vec_scale_to_length(knock->velocity, knock->velocity, clamped_speed);
                }
            }
        } else {
            float dot = FastVecDot(knock->velocity, hit_normal);
            if (dot < 0.0f) {
                dot = dot * -(knock->bounce + one);
                vec_scale_to_length(slide_vec, hit_normal, dot);
                FastVecAdd(knock->velocity, knock->velocity, slide_vec);
            }
        }
    }
    if (knock->phase == 0) {
        if (knock->velocity[2] < 0.0f) {
            knock->phase = 1;
        }
    }
    return flags;
}
