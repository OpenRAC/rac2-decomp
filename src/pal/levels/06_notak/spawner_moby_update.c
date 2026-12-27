#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/moby.h"

/* spawner_moby_update_pal, the PAL copy of SpawnerMobyUpdate: the same C, where the launch timer is
 * scaled for 50 Hz and the launch speed and gravity constants change.  slot is declared at its first
 * use: its later pseudo number gives the gcse buckets, and so the spill slots, retail's order. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/spawner1885.h"

/* The private data of the object, as far as this file uses it. */

typedef float Vector[4] __attribute__((aligned(16)));
extern void spawner_update_damage_timer_pal(char *, char *);
extern int flock_count_members_find_free(void *, void *);
extern LevelPath *g_paths_l06[];
extern Cuboid *g_cuboids_l06 __attribute__((sda));
extern int g_level_frame_count_l06 __attribute__((sda));
extern CameraSystem g_camera_l06;
extern Vec4 g_zero_vector_l06 MACRO_ADDR;
extern char *flock_create_member_pal(void *, void *, void *, int, int);
extern void *part_spawn_flying_fragment(void *, int, void *, void *, int, int, float, void *, void *, void *);

/* regions[] holds indices into the 0x80-byte region table at g_cuboids_l06,
 * -1 for an empty slot. */
typedef struct {
    char pad[0x90];
    int regions[4];
    char *children[20];
} SpawnerSlots;

/* Select a spawn point, launch a child and retire the spawner when destroyed. */
void spawner_moby_update_pal(Moby *moby)
{
    Vector point, delta, origin, step;
    Cuboid *region;
    void *anchor;
    int has_anchor;
    char *path_points;
    int path_count;
    LevelPath *path;
    Moby *target;
    int first;
    Spawner1885Vars *state = moby->pvars;

    spawner_update_damage_timer_pal(moby, state);
    switch (moby->state) {
    case 0: {
        char *child;
        if (g_level_frame_count_l06) {
            child = 0;
            while (!GetFirstMobyInGroup(&child, state->group, 0, 0))
                DeleteMoby(child);
            moby->state = 1;
        }
        break;
    }
    case 1: {
        spawner_update_damage_timer_pal(moby, state);
        if (!FastDecTimer(&state->timer))
            break;
        if (!math_random_int_below(7)) {
            anchor = 0;
            has_anchor = 0;
            path_points = 0;
            path_count = 0;
            if (state->anchor != -1) {
                anchor = &state->anchor;
                has_anchor = 1;
            }
            if (state->path != -1) {
                path = g_paths_l06[state->path];
                path_points = path->points;
                path_count = path->count;
            }
            FindHeroOrMobyTarget(moby, state->target_position, anchor, has_anchor,
                             path_points, path_count,
                             state->radius);
        } else {
            target = state->target;
            if (target && target->state != MOBY_FREE &&
                target->state != MOBY_DELETED) {
                qcopy(state->target_position, target->position);
            } else {
                state->target = 0;
                state->target_kind = 2;
            }
        }
        if (state->target_kind == 2)
            break;
        {
            int slot = flock_count_members_find_free(moby, state);
            if (state->alive_count >= state->max_alive || slot == -1)
                break;
            region = 0;
            if (state->opens_first) {
                int i;
                float nearest = 100000.0f;
                for (i = 0; i < 4; i++) {
                    int index = ((int *)((char *)state + 0x90))[i];
                    if (index != -1) {
                        Cuboid *candidate = &g_cuboids_l06[index];
                        float current = fast_vec_dist((*(Vector *)g_hero.motion.pos), candidate->position);
                        if (current < nearest) {
                            region = candidate;
                            nearest = current;
                        }
                    }
                }
                if (!region) {
                    FastVecSub(point, state->target_position, moby->position);
                    FastVecScale(point, point, 0.5f);
                    if (state->radius > 3.0f)
                        clamp_vector_length(point, point, 3.0f);
                    if (FastVecLength(point) < 3.0f)
                        vec_scale_to_length(point, point, 3.0f);
                    FastVecAdd(point, point, moby->position);
                } else {
                    qcopy(point, region->position);
                }
            } else {
                int i;
                first = math_random_int_range(0, 3);
                /* regions[k] is read twice (cse merges the loads): that keeps the
                 * search at 30 insns at expand time, so jump1 does not copy the
                 * loop's exit test in front of the loop. */
                for (i = 0; i < 4; i++) {
                    int k = (i + first) % 4;
                    if (((SpawnerSlots *)state)->regions[k] != -1) {
                        region = &g_cuboids_l06[((SpawnerSlots *)state)->regions[k]];
                        break;
                    }
                }
                if (!region) {
                    float radius = state->radius;
                    if (radius < 3.0f)
                        radius = 3.0f;
                    math_random_planar_offset(point, radius);
                    FastVecAdd(point, point, moby->position);
                } else {
                    qcopy(point, region->position);
                }
            }
            if (region) {
                FastVecScale(delta, region, math_random_float_range(-1.0f, 1.0f));
                FastVecAdd(point, point, delta);
                FastVecScale(delta, region->axes[1], math_random_float_range(-1.0f, 1.0f));
                FastVecAdd(point, point, delta);
            }
            {
                float height = coll_probe_ground_height_below(point, 0, 0.5f);
                if (height != 0.0f)
                    point[2] = height;
            }
            FastVecSub(delta, point, moby->position);
            {
                float distance = FastVecLength(delta) * 0.012000001f;
                vec_scale_to_length(delta, delta, distance);
                moby_transform_joint_to_world(moby, 0, origin);
                vec_scale_to_length(step, delta, 0.05f);
                vec_add_random_offset(step, 0.025f);
                FastVecAdd(origin, origin, step);
                delta[2] = weapon_compute_shot_launch_speed(origin, point, 0, distance, -0.00392f);
            }
            ((SpawnerSlots *)state)->children[slot] = flock_create_member_pal(moby, origin, delta,
                                               state->child_state, (unsigned char)slot);
            PlayMobySound(0, 0, moby);
            state->timer = PAL_FRAMES(state->start_delay);
            state->alive_count++;
        }
        break;
    }
    case 2:
        SpawnExplosionEffects(moby, (char *)state + 0x60, 0, 0.0f, 0.0f, 30, 8, 20, 8.0f, 4.0f, 18.0f, 1.0f, 1, 15.0f, 1, 1, -1, 0,
                      0x810001);
        snd_play_from_class_bank(1, 0, moby, 0x75D);
        part_spawn_flying_fragment(moby, 0x6C5, moby->position, moby->rot, 0, 0, 0.0f,
                          &g_zero_vector_l06, &g_zero_vector_l06, &g_zero_vector_l06);
        part_spawn_flying_fragment(moby, 0x6C6, moby->position, moby->rot, 0, 0, 0.0f,
                          &g_zero_vector_l06, &g_zero_vector_l06, &g_zero_vector_l06);
        part_spawn_flying_fragment(moby, 0x6C7, moby->position, moby->rot, 0, 0, 0.0f,
                          &g_zero_vector_l06, &g_zero_vector_l06, &g_zero_vector_l06);
        DeleteMoby(moby);
        return;
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l06.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 0x16;
    }
}
