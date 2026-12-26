#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LeaderVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 target[4];
} LeaderVars;

extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void moby_scale_owner_words_by_angles(void *, void *, void *, float, float, float);
extern f32 ApproachValue(void *, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float math_approach_target_with_direction_mode(void *, void *, float, float, float, float, int);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void part_l18_spawn_exhaust(void *, void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_draw_beams_both_tables(void *);
extern u8 *g_moby_l18_table;
extern float g_leader_yaw_blend __attribute__((sda));
extern float g_leader_yaw_limit __attribute__((sda));
extern float g_leader_pitch_blend __attribute__((sda));
extern float g_leader_pitch_limit __attribute__((sda));
extern float g_leader_pitch_rate __attribute__((sda));
extern float g_leader_roll_blend __attribute__((sda));
extern float g_leader_roll_scale __attribute__((sda));
extern float g_leader_roll_limit __attribute__((sda));
extern float g_leader_roll_rate __attribute__((sda));
extern float g_leader_sway_limit __attribute__((sda));
extern float g_leader_spin_rate_x __attribute__((sda));
extern float g_leader_spin_rate_y __attribute__((sda));
extern float g_leader_exhaust_speed __attribute__((sda));
extern float g_leader_piece_rotation_table[6] __attribute__((sda));
extern u8 g_leader_exhaust_offset_left[16] __attribute__((sda));
extern u8 g_leader_exhaust_offset_right[] __attribute__((sda));
extern u8 g_leader_steer_offsets[];


/* Turns and tilts the leader toward its target spot, moves it there, places its
   attached pieces, and sprays exhaust particles. */
void leader_steer(Moby *moby, int turn, int tilt)
{
    LeaderVars *vars = moby->pvars;
    int i;

    if (turn) {
        if (moby->state == 2)
            math_update_wrapped_angle_offset(moby, (u8 *)vars + 0xC8, (u8 *)vars + 0xCC, g_leader_roll_blend,
                          g_leader_yaw_limit * 0.00029088824f, -1.0f);
        else
            math_update_wrapped_angle_offset(moby, (u8 *)vars + 0xC8, (u8 *)vars + 0xCC, g_leader_yaw_blend,
                          g_leader_yaw_limit * 0.00029088824f, -1.0f);
    }
    if (tilt) {
        if (moby->state == 2)
            moby_scale_owner_words_by_angles(moby, (u8 *)vars + 0xD0, (u8 *)vars + 0xD4, g_leader_roll_scale,
                          g_leader_pitch_limit * 0.00029088824f,
                          g_leader_pitch_rate * 0.00029088824f);
        else
            moby_scale_owner_words_by_angles(moby, (u8 *)vars + 0xD0, (u8 *)vars + 0xD4, g_leader_pitch_blend,
                          g_leader_pitch_limit * 0.00029088824f,
                          g_leader_pitch_rate * 0.00029088824f);
    } else {
        ApproachValue(moby->rot, 0.0f, 0.052359886f);
        ApproachValue(&moby->rot[1], 0.0f, 0.052359886f);
    }
    math_step_value_toward_target(moby->position, (u8 *)vars + 0x80, vars->target[0],
                  g_leader_spin_rate_x * 0.00027777778f,
                  g_leader_spin_rate_y * 0.00027777778f,
                  g_leader_exhaust_speed * 0.0166666675f);
    math_step_value_toward_target(&moby->position[1], (u8 *)vars + 0x84, vars->target[1],
                  g_leader_spin_rate_x * 0.00027777778f,
                  g_leader_spin_rate_y * 0.00027777778f,
                  g_leader_exhaust_speed * 0.0166666675f);
    math_step_value_toward_target(&moby->position[2], (u8 *)vars + 0x88, vars->target[2],
                  g_leader_spin_rate_x * 0.00027777778f,
                  g_leader_spin_rate_y * 0.00027777778f,
                  g_leader_exhaust_speed * 0.0166666675f);
    if (vec_distance_xy(moby->position, vars->target) > 1.0f) {
        u8 *heading = &moby->rot[2];
        float angle = fast_arc_tan(vars->target[0] - moby->position[0],
                                    vars->target[1] - moby->position[1]);
        math_approach_target_with_direction_mode(heading, (u8 *)vars + 0xD8, angle,
                      g_leader_roll_limit * 0.0000048481374f,
                      g_leader_roll_rate * 0.0000048481374f,
                      g_leader_sway_limit * 0.00029088824f, 0);
    }
    {
        int *ids = (int *)((u8 *)vars + 0x90);
        u8 *offset = g_leader_steer_offsets;

        for (i = 0; i < 6; i++, offset += 16, ids++) {
            if (*ids != -1) {
                Moby *piece = g_moby_l18_table + (*ids << 8);
                matrix_mul_vec3(piece->position, offset, moby->rot_rows);
                FastVecAdd(piece->position, piece->position, moby->position);
                if (i < 3) {
                    piece->rot[0] = moby->rot[1];
                    piece->rot[1] = -moby->rot[0];
                    piece->rot[2] = FastAddRotations(moby->rot[2], g_leader_piece_rotation_table[i]);
                } else {
                    piece->rot[0] = -moby->rot[1];
                    piece->rot[1] = moby->rot[0];
                    piece->rot[2] = FastAddRotations(moby->rot[2], g_leader_piece_rotation_table[i]);
                }
            }
        }
    }
    part_l18_spawn_exhaust(moby, g_leader_exhaust_offset_left);
    part_l18_spawn_exhaust(moby, g_leader_exhaust_offset_right);
    gfx_add_draw_callback_third(gfx_draw_beams_both_tables, moby);
}
