#include "names.h"
/* func_PAL_L08_003DD458, the PAL copy of func_L08_003D92D8: the same C, where 240 becomes 200;
   0.0017453294713050127f becomes 0.0025132746f; 0.10471977293491364f becomes 0.12566373f; 0.02f
   becomes 0.028800001f; 0.4f becomes 0.57600003f. */
#include "common.h"
#include "pvars/crawler.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 g_hero_position_vec[];
extern f32 fast_vec_dist(void *, void *);

extern s32 func_3357E8(Moby *, void *, s32);
extern void func_2FA0B8(void *, void *, f32);

extern float vec_distance_xy(void *, void *);

typedef struct {
    int mode;
    char pad4[8];
    int active;
    char pad10[0x18];
    float lower;
    char pad2C[12];
    float upper;
} HeightGate;
extern HeightGate g_init_context;
extern char g_collision_aim_vector[];
extern int GetCollHitMaterial(void);
extern void moby_update_ground_check(void *);
extern void moby_store_ground_height(void *);
extern void euler_to_matrix(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float fast_arc_tan(float, float);
extern float math_approach_target_with_direction_mode(void *, void *, float, float, float, float, int);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void matrix_mul_vec3(void *, void *, void *);

extern void crawler_release_sounds(Moby *a0);
/* Handles hits on the Spitting Dune Crawler and turns its body and three joints to face the hero (PAL: 50 Hz timings). */
void crawler_update_hits_aim_pal(Moby *object)
{
    float point[4], angles[4], matrix[16], inverse[16], other[16];
    CrawlerVars *state = object->pvars;
    float yaw, pitch, target;
    float point_x, point_y;
    float *pitch_angle, *roll_angle;
    int hit;

    if (g_init_context.active) {
        if (object->position[2] < g_init_context.lower && g_init_context.mode == 1) return;
        if (g_init_context.lower < object->position[2] && g_init_context.mode == 0) return;
        if (g_init_context.active == 2) {
            if (g_init_context.upper < object->position[2] && g_init_context.mode == 1) return;
            if (object->position[2] < g_init_context.upper && g_init_context.mode == 2) return;
        }
    }
    if (object->in_view && fast_vec_dist(object->position, g_hero_position_vec) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    moby_store_ground_height(object);
    if (object->position[2] < state->unk_434 + 0.12f) {
        if (GetCollHitMaterial() == 1 || GetCollHitMaterial() == 11) {
            *(s32 *)&state->info.health = 0;
            object->state = 11;
            return;
        }
    }
    object->scale +=
        (object->pclass->scale * 1.7f - object->scale) * 0.05f;
    hit = func_3357E8((Moby *)object, &state->reaction.fade.timer, 0);
    if (hit) {
        if (hit == 5) *(s32 *)state->reaction.spin = 0;
        state->unk_48C = 200;
        crawler_release_sounds((Moby *)object);
    }
    if (object->state < 9 && object->state != 4) {
        pitch_angle = &object->rot[1];
        roll_angle = object->rot;
        *(VecQuad *)angles = 0;
        angles[2] = object->rot[2];
        *(VecQuad *)point = *(VecQuad *)angles;
        euler_to_matrix(matrix, point);
        matrix_from_basis_rows(inverse, matrix);
        matrix_from_basis_rows(other, object->rot_rows);
        coll_probe_ground_height_below(object->position, 0, 0.5f);
        func_2FA0B8(angles, g_collision_aim_vector, 1.0f);
        matrix_mul_vec3(angles, angles, inverse);
        target = fast_arc_tan(angles[2], angles[0]);
        math_approach_target_with_direction_mode(pitch_angle, (char *)state + 0x460, target, 0.0025132746f,
                      0.0025132746f, 0.12566373f, 0);
        target = -fast_arc_tan(angles[2], angles[1]);
        math_approach_target_with_direction_mode(roll_angle, (char *)state + 0x464, target, 0.0025132746f,
                      0.0025132746f, 0.12566373f, 0);
    }
    if (object->state == 8 && !object->behavior) {
        moby_transform_joint_to_world(object, 1, point);
        if (state->unk_250 == (int)g_hero.moby) {
            qcopy(state->unk_210, (VecQuad *)g_hero.motion.pos);
            qcopy(state->unk_230, (VecQuad *)g_hero.motion.near_ground_point);
        }
        point_y = point[1];
        point_x = point[0];
        yaw = fast_arc_tan(state->unk_230[0] - point_x, state->unk_230[1] - point_y);
        pitch = fast_arc_tan(vec_distance_xy(point, state->unk_230), state->unk_230[2] - point[2]);
        yaw = fast_subtract_rotations(yaw, object->rot[2]) * 0.5f;
        pitch = fast_subtract_rotations(-pitch, object->rot[1]) * 0.3333333432674408f;
        {
            int i;
            for (i = 0; i < 3; i++) {
                *(float *)((char *)state + 0x2C8 + i * 0x80) = yaw;
                if (yaw > 0.523598849773407f) *(float *)((char *)state + 0x2C8 + i * 0x80) = 0.523598849773407f;
                else if (yaw < -0.523598849773407f) *(float *)((char *)state + 0x2C8 + i * 0x80) = -0.523598849773407f;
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
        for (i = 0; i < 3; i++) moby_update_eased_node(object, (char *)state + 0x260 + i * 0x80, 3, 0.028800001f, 0.57600003f);
    }
}
