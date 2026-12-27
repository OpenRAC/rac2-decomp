#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/animation.h"
/* crawler_update_hits_aim_pal, the PAL copy of crawler_update_hits_aim: the same C, where 240 becomes 200;
   0.0017453295f becomes 0.0025132746f; 0.10471977f becomes 0.12566373f; 0.02f
   becomes 0.028800001f; 0.4f becomes 0.57600003f. */
#include "pvars/crawler.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern CameraSystem g_camera_l08;

extern s32 moby_apply_damage_to_object_pal(Moby *, void *, s32);

extern LevelChunks g_level_chunks_l08;
extern CollisionHit g_collision_hit_l08;
extern void moby_store_ground_height(void *);
extern float math_approach_target_with_direction_mode(void *, void *, float, float, float, float, int);

extern void crawler_release_sounds(Moby *a0);
/* Handles hits on the Spitting Dune Crawler and turns its body and three joints to face the hero (PAL: 50 Hz timings). */
void crawler_update_hits_aim_pal(Moby *object)
{
    float point[4], angles[4], matrix[16], inverse[16], other[16];
    CrawlerVars *state = object->pvars;
    float yaw, pitch, target;
    float pointX, pointY;
    float *pitch_angle, *rollAngle;
    int hit;

    if (g_level_chunks_l08.count) {
        if (object->position[2] < g_level_chunks_l08.plane_points[0][2] && g_level_chunks_l08.current == 1) return;
        if (g_level_chunks_l08.plane_points[0][2] < object->position[2] && g_level_chunks_l08.current == 0) return;
        if (g_level_chunks_l08.count == 2) {
            if (g_level_chunks_l08.plane_points[1][2] < object->position[2] && g_level_chunks_l08.current == 1) return;
            if (object->position[2] < g_level_chunks_l08.plane_points[1][2] && g_level_chunks_l08.current == 2) return;
        }
    }
    if (object->in_view && fast_vec_dist(object->position, g_camera_l08.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    moby_store_ground_height(object);
    if (object->position[2] < state->ground_z + 0.12f) {
        if (GetCollHitMaterial() == 1 || GetCollHitMaterial() == 11) {
            state->info.health = 0;
            object->state = CRAWLER_DIES;
            return;
        }
    }
    object->scale +=
        (object->pclass->scale * 1.7f - object->scale) * 0.05f;
    hit = moby_apply_damage_to_object_pal((Moby *)object, &state->reaction.fade.timer, 0);
    if (hit) {
        if (hit == 5) *(s32 *)state->reaction.spin = 0;
        state->alert_frames = 200;
        crawler_release_sounds((Moby *)object);
    }
    if (object->state < CRAWLER_IS_HIT && object->state != CRAWLER_LEAPS) {
        pitch_angle = &object->rot[1];
        rollAngle = object->rot;
        *(VecQuad *)angles = 0;
        angles[2] = object->rot[2];
        vec_copy(point, angles);
        euler_to_matrix(matrix, point);
        matrix_from_basis_rows(inverse, matrix);
        matrix_from_basis_rows(other, object->rot_rows);
        coll_probe_ground_height_below(object->position, 0, 0.5f);
        vec_scale_to_length(angles, g_collision_hit_l08.normal.i, 1.0f);
        matrix_mul_vec3(angles, angles, inverse);
        target = fast_arc_tan(angles[2], angles[0]);
        math_approach_target_with_direction_mode(pitch_angle, (char *)state + 0x460, target, PAL_ACCEL(DEG_PER_SEC(6)),
                      PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        target = -fast_arc_tan(angles[2], angles[1]);
        math_approach_target_with_direction_mode(rollAngle, (char *)state + 0x464, target, PAL_ACCEL(DEG_PER_SEC(6)),
                      PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), 0);
    }
    if (object->state == CRAWLER_ATTACKS && !object->behavior) {
        moby_transform_joint_to_world(object, 1, point);
        if (state->hit == (int)g_hero.moby) {
            qcopy(state->search_center, g_hero.motion.pos);
            qcopy(state->goal, g_hero.motion.near_ground_point);
        }
        pointY = point[1];
        pointX = point[0];
        yaw = fast_arc_tan(state->goal[0] - pointX, state->goal[1] - pointY);
        pitch = fast_arc_tan(vec_distance_xy(point, state->goal), state->goal[2] - point[2]);
        yaw = fast_subtract_rotations(yaw, object->rot[2]) * 0.5f;
        pitch = fast_subtract_rotations(-pitch, object->rot[1]) * PER_SEC(20);
        {
            int i;
            for (i = 0; i < 3; i++) {
                *(float *)((char *)state + 0x2C8 + i * 0x80) = yaw;
                if (yaw > DEG(30)) *(float *)((char *)state + 0x2C8 + i * 0x80) = DEG(30);
                else if (yaw < -DEG(30)) *(float *)((char *)state + 0x2C8 + i * 0x80) = -DEG(30);
                *(float *)((char *)state + 0x2C4 + i * 0x80) = pitch;
            }
        }
    } else {
        int i;
        for (i = 0; i < 3; i++) {
            *(float *)((char *)state + 0x2C0 + i * 0x80) = 0;
            *(float *)((char *)state + 0x2C4 + i * 0x80) = 0;
        }
    }
    {
        int i;
        for (i = 0; i < 3; i++) joint_turn_update(object, (char *)state + 0x260 + i * 0x80, 3, PAL_ACCEL(0.02f), PAL_ACCEL(0.4f));
    }
}
