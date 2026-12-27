#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/hero.h"
/* LaunchSpawnerMobyUpdate_pal, the PAL copy of LaunchSpawnerMobyUpdate: the same C, where the literals 5,
 * 0.01, -0.00272222 and 60 become 4, 0.012, -0.00392 and 50, and p->delay is scaled to 50 Hz. The
 * timer's store moves ahead of p->fired++ so that the division guard precedes that store. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"

typedef float L04_EE090Vec[4] __attribute__((aligned(16)));
extern int g_level_frame_count_l04 MACRO_ADDR;
extern CameraSystem g_camera_l04;
extern Vec4 g_zero_vector_l04 MACRO_ADDR;
/* Table of 0x80-byte target records; targets[] below holds indices into it. */
extern Cuboid *g_cuboids_l04 __attribute__((sda));
extern LevelPath *g_paths_l04[];
extern void moby_start_timed_effect(unsigned char *, unsigned char *);
extern int moby_count_slot_objects_find_free(unsigned char *, unsigned char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern unsigned char *SpawnChildMoby(void *, void *);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void SetDeathBits_pal(void *, int, int);

typedef struct {
    char pad0[0x20];
    float speed;
    char pad24[5];
    unsigned char active;
    char pad2a[0x46];
    float range;
    int idList;
    int pathIndex;
    short delay;
    short timer;
    unsigned char limit;
    unsigned char fired;
    unsigned char nearest;
    char pad83;
    int group;
    char pad88[8];
    int targets[4]; /* indices into g_cuboids_l04, -1 for an empty slot */
    char padA0[0x50];
    VecQuad goal;
    char pad100[0x30];
    unsigned char *link;
    int linkState;
    char pad138[8];
    int shots;
} L04_EE090Vars;

/* Launcher: pick a target point near a record (nearest to the player, or a
 * random one), fire a child towards it, and retire after enough shots. */
void LaunchSpawnerMobyUpdate_pal(Moby *moby)
{
    float target[4], delta[4], rotation[4], axis[4], position[4], velocity[4];
    L04_EE090Vars *vars = moby->pvars;
    unsigned char *cursor_moby;
    Cuboid *chosen_target;
    Moby *shot;
    int found_count, slot;
    float speed_scale, ground_z;

    moby_start_timed_effect(moby, (unsigned char *)vars);
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l04.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    switch (moby->state) {
    case 0:
        vars->active = 1;
        vars->speed = 1.0f;
        vars->shots = 0;
        if (g_level_frame_count_l04) {
            cursor_moby = 0;
            found_count = 0;
            while (!GetFirstMobyInGroup(&cursor_moby, vars->group, 0, 0)) {
                DeleteMoby(cursor_moby);
                found_count++;
            }
            if (found_count < vars->limit)
                vars->limit = found_count;
            moby->state = 1;
        }
        break;
    case 1: {
        float best, distance;

        moby_start_timed_effect(moby, (unsigned char *)vars);
        if (moby->next_seq == 1 && (moby->anim_flags & MOBY_ANIM_ENDED))
            anim_start_blended_pal(moby, 0, 0, 4);
        if (!FastDecTimer(&vars->timer))
            break;
        if (!math_random_int_below(7)) {
            void *ids, *path;
            int n, pathCount;
            ids = 0;
            n = 0;
            path = 0;
            pathCount = 0;
            if (vars->idList != -1) {
                ids = &vars->idList;
                n = 1;
            }
            if (vars->pathIndex != -1) {
                LevelPath *d = g_paths_l04[vars->pathIndex];
                path = d->points;
                pathCount = d->count;
            }
            FindHeroOrMobyTarget(moby, &vars->goal, ids, n, path, pathCount, vars->range);
        } else {
            unsigned char *q = vars->link;
            if (q && q[0x20] != 0xFE && q[0x20] != 0xFD) {
                qcopy_nc(&vars->goal, (u8 *)q + 0x10);
            } else {
                vars->link = 0;
                vars->linkState = 2;
            }
        }
        if (vars->linkState == 2)
            break;
        slot = moby_count_slot_objects_find_free(moby, (unsigned char *)vars);
        if (vars->fired >= vars->limit || slot == -1)
            break;
        chosen_target = 0;
        if (vars->nearest) {
            int i;
            best = 100000.0f;
            /* Read through an int-pointer view, as in SpawnerMobyUpdate;
             * vars->targets[i] here gives different registers and stack slots. */
            for (i = 0; i < 4; i++) {
                int id = ((int *)vars->targets)[i];
                if (id != -1) {
                    Cuboid *q = &g_cuboids_l04[id];
                    distance = fast_vec_dist((*(L04_EE090Vec *)g_hero.motion.pos), q->position);
                    if (distance < best) {
                        chosen_target = q;
                        best = distance;
                    }
                }
            }
            if (!chosen_target) {
                FastVecSub(target, &vars->goal, moby->position);
                FastVecScale(target, target, 0.5f);
                if (vars->range > 1.0f)
                    clamp_vector_length(target, target, 1.0f);
                if (FastVecLength(target) < 1.0f)
                    vec_scale_to_length(target, target, 1.0f);
                FastVecAdd(target, target, moby->position);
            } else {
                qcopy_nc(target, chosen_target->position);
            }
        } else {
            int i;
            int start = math_random_int_range(0, 3);
            /* targets[k] is read twice (cse merges the loads), keeping the
             * exit test short enough that jump1 does not peel an iteration. */
            for (i = 0; i < 4; i++) {
                int k = (i + start) % 4;
                if (vars->targets[k] != -1) {
                    chosen_target = &g_cuboids_l04[vars->targets[k]];
                    break;
                }
            }
            if (!chosen_target) {
                float radius = vars->range;
                if (radius < 1.0f)
                    radius = 1.0f;
                math_random_planar_offset(target, radius);
                FastVecAdd(target, target, moby->position);
            } else {
                qcopy_nc(target, chosen_target->position);
            }
        }
        if (chosen_target) {
            FastVecScale(delta, chosen_target, math_random_float_range(-0.5f, 0.5f));
            FastVecAdd(target, target, delta);
            FastVecScale(delta, chosen_target->axes[1], math_random_float_range(-0.5f, 0.5f));
            FastVecAdd(target, target, delta);
        }
        ground_z = coll_probe_ground_height_below(target, 0, 3.0f);
        if (ground_z != 0)
            target[2] = ground_z;
        FastVecSub(delta, target, moby->position);
        speed_scale = FastVecLength(delta) * PAL_SPEED(PER_SEC(0.6f));
        vec_scale_to_length(delta, delta, speed_scale);
        moby_transform_joint_to_world(moby, 0, rotation);
        vec_scale_to_length(axis, delta, 0.05f);
        vec_add_random_offset(axis, 0.025f);
        delta[2] = weapon_compute_shot_launch_speed(rotation, target, 0, speed_scale, -0.00392f);
        vec_copy(position, moby->position);
        shot = SpawnChildMoby(moby, position);
        shot->scale = shot->pclass->scale;
        vec_random_direction(position, 2.0f, 3.0f);
        position[2] = 0;
        FastVecAdd(position, position, target);
        rotation[2] += 1.0f;
        *(VecQuad *)velocity = 0;
        velocity[2] = 3.0f;
        level_build_spawn_record(shot, rotation, velocity, position, velocity, &g_zero_vector_l04, 50, 0, 0);
        vars->timer = PAL_FRAMES(vars->delay);
        vars->fired++;
        if (++vars->shots >= 19)
            moby_set_state(moby, 2, -1);
        PlayMobySound(0, 0, moby);
        if (moby->next_seq != 1)
            anim_start_blended_pal(moby, 1, 0, 4);
        break;
    }
    case 2:
        SpawnExplosion_pal(moby->position, 0, 25, 20, 20, 20, 20, 0, 1, 0, 0, 0, 0.75f, 20.0f);
        vars->speed = 0;
        PlayMobySound(1, 0, moby);
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
        break;
    }
}
