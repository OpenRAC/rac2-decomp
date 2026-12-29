#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"

/* mothership_fire_gun_at_target_pal, the PAL copy of mothership_fire_gun_at_target: the same surface_point, where both
 * arms of the timer store are scaled to 50 Hz; cross-jumping shares their tail.
 */
/* The quadword profile preserves the six aligned transfers. The effect-call
 * declaration interleaves typed integer/FP arguments while preserving each EE
 * register bank's order and the four stack words of ribbon_trail_create.
 */

extern float g_gun_direction_scale __attribute__((sda));

extern VecQuad g_gun_joint_position __attribute__((sda));

extern char g_gun_aim_offset[16] __attribute__((sda));

extern int g_gun_trail_effect_a;

extern Moby *g_mothership_crowd_mobys[];


extern int g_boss_part_index __attribute__((sda));

extern int g_gun_state_value_a __attribute__((sda));

extern int g_gun_state_value_b __attribute__((sda));

extern float g_gun_shot_param_float __attribute__((sda));

extern short g_gun_shot_param_short_a __attribute__((sda));

extern short g_gun_shot_param_short_b __attribute__((sda));

extern void mothership_project_point_onto_surface(char *, float);


extern void *ribbon_trail_create(char *, float, char *, float, char *, float, unsigned char, float,
                               unsigned char, short, short, int, int, int, int, int);

/* Fires a shot from the gun joint toward the next ring target part and starts its ribbon trail. (PAL: 50 Hz timings) */
void mothership_fire_gun_at_target_pal(Moby *moby) {
    MothershipVars *state = moby->pvars;
    Moby *obj = g_mothership_crowd_mobys[g_boss_part_index];
    char *ship_pos;
    float backOffset[4];
    float jointPos[4];
    float jointMatrix[16];
    float dirVec[4];
    float flatPos[4];
    int mode;

    mode = moby->state;
    if (mode == 0xC || mode == 0x10)
        state->timer_598 = PAL_FRAMES(g_gun_state_value_b);
    else
        state->timer_598 = PAL_FRAMES(g_gun_state_value_a);
    state->held_object = (int)obj;
    state->shots_left = state->shots_left - 1;
    moby_transform_joint_to_world(moby, state->joint_index + 0x1E, jointPos);
    g_gun_joint_position = *(VecQuad *)jointPos;
    moby_transform_joint_point(moby, state->joint_index + 0x1E, jointMatrix);
    FastVecScale(backOffset, (char *)(jointMatrix + 8), -16.0f);
    vec_copy(flatPos, jointPos);
    mothership_project_point_onto_surface((char *)flatPos, 0.0f);
    ship_pos = obj->position;
    FastVecSub(dirVec, flatPos, state->aim_start);
    FastVecScale(dirVec, dirVec, 2.2f);
    FastVecAdd(backOffset, backOffset, dirVec);
    FastVecAdd(jointPos, jointPos, backOffset);
    if (obj->state != 2) {
        vec_copy(obj->rot_rows, moby->rot_rows);
        vec_copy(obj->rot_rows[1], moby->rot_rows[1]);
        vec_copy(obj->rot_rows[2], moby->rot_rows[2]);
        vec_copy(ship_pos, jointPos);
    }
    FastVecScale(g_gun_aim_offset, moby->rot_rows[2], g_gun_direction_scale);
    FastVecAdd(g_gun_aim_offset, g_gun_aim_offset, ship_pos);
    if (g_gun_trail_effect_a == 0)
        g_gun_trail_effect_a = (int)ribbon_trail_create((char *)&g_gun_joint_position, 1.7f, moby, 1.9f, g_gun_aim_offset, 0.5f, 0x32,
                                                g_gun_shot_param_float, 0x46, g_gun_shot_param_short_a, g_gun_shot_param_short_b,
                                                0xF7F0F, 0x2F00, 1, -1, 1);
    moby_set_state(obj, 1, 0);
    PlayMobySound(4, 0, moby);
    g_boss_part_index = (g_boss_part_index + 1) % 25;
}
