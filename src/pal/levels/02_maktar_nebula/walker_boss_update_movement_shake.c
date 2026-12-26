#include "common.h"
#include "structs/moby.h"
#include "pvars/brawler_legs.h"
#include "structs/camera_view.h"

extern int g_moby_l02_pool;
extern int g_brawler_target_position __attribute__((sda));
extern CameraShake g_camera_l02_state;
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float moby_get_anim_value(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int moby_step_at_own_position_factor_pal(char *, float);
extern float vec_step_toward_target_limited(void *, void *, float);
extern int arena_get_state_word(void *);
extern float *arena_get_camera_point(void *);
extern int coll_point_inside_record_volume(void *, void *);
extern int moby_l01_turn_toward_target_pal(char *, void *);
extern void euler_rotation_basis(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int moby_start_effect_from_entry(char *, float);
extern float FastNormalizeAngle(float);
extern void turret_spawn_beam_hits(char *);
extern float ApproachValue(float *, float, float);

/* Makes the walker move and shake the camera with its footsteps and impacts, based on its current walking mode. */
void walker_boss_update_movement_shake_pal(Moby *self) {
    float before[4];
    float after[4];
    float delta[4];
    BrawlerLegsVars *state = self->pvars;
    float *target = state->target_position;
    float distance = vec_distance_xy(self->position, target);
    float heading = fast_arc_tan(target[0] - self->position[0], target[1] - self->position[1]);
    float frame = moby_get_anim_value(self);
    char *part = (char *)((((BrawlerLegsVars *)self->pvars)->body << 8) + g_moby_l02_pool);
    int saved = *(int *)(part + 0x98);
    unsigned int mode;
    float speed;
    *(int *)(part + 0x98) = 0;
    moby_set_controller_speed_limits(self, 0.0024f, 0.062000003f, 0.005026549f, 0.12566373f);
    mode = self->seq;
    switch (mode) {
    case 0:
    if (self->state != 4)
        moby_step_at_own_position_factor_pal(self, self->rot[2]);
    else
        vec_step_toward_target_limited(self->position, &g_brawler_target_position, 0.20000002f);
    break;
    case 1:
    if (coll_point_inside_record_volume(self->position, arena_get_state_word(self->parent)))
        moby_l01_turn_toward_target_pal(self, target);
    else
        moby_l01_turn_toward_target_pal(self, arena_get_camera_point(self->parent));
    if ((frame > 0.0f && frame < 2.0f) || (frame > 15.0f && frame < 17.0f) ||
        (frame > 30.0f && frame < 32.0f) || (frame > 45.0f && frame < 47.0f)) {
        g_camera_l02_state.shake = 0.05f;
        g_camera_l02_state.shake_duration = 12;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 2:
    if (frame > 12.0f && frame < 25.0f) {
        moby_transform_joint_to_world(self, 4, before);
        moby_step_at_own_position_factor_pal(self, heading);
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_transform_joint_to_world(self, 4, after);
        FastVecSub(delta, before, after);
        FastVecAdd(self->position, self->position, delta);
    } else if (frame > 42.0f && frame < 55.0f) {
        moby_transform_joint_to_world(self, 8, before);
        moby_step_at_own_position_factor_pal(self, heading);
        euler_rotation_basis(self->rot_rows, self->rot);
        moby_transform_joint_to_world(self, 8, after);
        FastVecSub(delta, before, after);
        FastVecAdd(self->position, self->position, delta);
    }
    if ((frame > 0.0f && frame < 2.0f) || (frame > 29.0f && frame < 31.0f)) {
        g_camera_l02_state.shake = 0.1f;
        g_camera_l02_state.shake_duration = 12;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 3:
        if (frame < 23.0f)
            break;
    case 4:
    moby_start_effect_from_entry(self, fast_arc_tan(state->move.velocity[0], state->move.velocity[1]));
    state->move.velocity[2] -= state->move.gravity;
    FastVecAdd(self->position, self->position, state->move.velocity);
    break;
    case 5:
    if (frame > 3.0f && frame < 5.0f) {
        g_camera_l02_state.shake = 0.4f;
        g_camera_l02_state.shake_duration = 21;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 6:
    if (frame > 20.0f && frame < 22.0f) {
        g_camera_l02_state.shake = 0.2f;
        g_camera_l02_state.shake_duration = 21;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 7:
    if ((unsigned int)(self->state - 10) >= 2) {
        self->rot[2] += ((state->info.health / (float)state->info.max_health) * -90.0f + 160.0f) * 0.0003490659f;
        self->rot[2] = FastNormalizeAngle(self->rot[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        turret_spawn_beam_hits(self);
        if (distance > 12.0f && self->state != 10) {
            if (coll_point_inside_record_volume(self->position, arena_get_state_word(self->parent))) {
                speed = ((state->info.health / (float)state->info.max_health) * -2.2f + 3.0f) * 0.020000001f;
                ApproachValue(self->position, target[0], speed);
                ApproachValue(&self->position[1], target[1], speed);
            } else {
                ApproachValue(self->position, arena_get_camera_point(((void *)self->parent))[0], 0.40000004f);
                ApproachValue(&self->position[1], arena_get_camera_point(((void *)self->parent))[1], 0.40000004f);
            }
        }
    }
    break;
    case 8:
    if (frame > 30.0f && frame < 32.0f) {
        g_camera_l02_state.shake = 0.2f;
        g_camera_l02_state.shake_duration = 21;
        g_camera_l02_state.shake_timer = 0;
    }
    case 9:
        break;
    }
    if (self->position[2] < arena_get_camera_point(((void *)self->parent))[2])
        self->position[2] = arena_get_camera_point(((void *)self->parent))[2];
    *(int *)((((BrawlerLegsVars *)self->pvars)->body << 8) + g_moby_l02_pool + 0x98) = saved;
}
