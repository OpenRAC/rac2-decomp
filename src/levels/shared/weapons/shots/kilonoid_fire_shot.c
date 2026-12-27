#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/hero.h"
#include "game/audio.h"

/* kilonoid_fire_shot has a unit of its own: -g keeps retail's padding before its final div.s
 * (config/cflags.txt). */
extern int g_level_frame_count_l00 __attribute__((sda));
extern float g_kilonoid_shot_float_param __attribute__((sda));
extern float g_kilonoid_aim_yaw_degrees __attribute__((sda));
extern float g_kilonoid_aim_pitch_degrees __attribute__((sda));
extern float g_kilonoid_shot_velocity_scale __attribute__((sda));
extern float g_kilonoid_target_height_offset __attribute__((sda));
extern int g_kilonoid_shot_sound_id __attribute__((sda));
extern float g_kilonoid_shot_speed __attribute__((sda));
extern float g_kilonoid_projectile_speed __attribute__((sda));
extern float g_kilonoid_projectile_param __attribute__((sda));
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern int g_current_game_mode_l00 MACRO_ADDR;
extern unsigned char g_kilonoid_weapon_index __attribute__((nosda)); /* weapon index of slot 0x1F */
extern unsigned char *g_part_tex_ground_effect_l00 __attribute__((nosda));
extern char *moby_get_or_find_target(float *,char *,int,float,float,float,float,float);
extern char *moby_get_target_info(char *);
extern char *bouncing_explosive_spawn(char *,float *,float *,int,float);
extern void *homing_shot_spawn_l00(float *,char *,char *);
/* The state record of the moby kilonoid_spawn spawns (its slot is at 0x38). */
typedef struct {
    char reserved[0x24];
    unsigned char alternate, shots;
    char reserved26[2];
    char *target;
    char reserved2c[0xc];
    int frame;
    float cooldown;
    int reserved40;
    short charges;
} EffectLauncherState;
/* Per-frame fire step: on its cooldown and frame slot, looks for a target (skipping some
 * classes), aims, spawns two particles, fires one of two shot kinds (the first while charges
 * remain) and restarts the cooldown from the weapon table's rate at +0x54. */
void kilonoid_fire_shot(Moby *moby, EffectLauncherState *state)
{
    float pos[4], delta[4], target[4], step[4], velocity[4];
    Moby *obj;
    int hue;
    float angle;

    if (!fast_dec_float_timer(&state->cooldown))
        return;
    if (g_level_frame_count_l00 % 4 != state->frame)
        return;
    moby_transform_joint_to_world(moby, 1, pos);
    state->alternate ^= 1;
    obj = moby_get_or_find_target(pos, (char *)g_camera_l00.matrix[0], 0,
                              g_kilonoid_aim_yaw_degrees * DEG(1), g_kilonoid_aim_pitch_degrees * DEG(1),
                              g_kilonoid_shot_float_param,
                              g_kilonoid_aim_yaw_degrees * DEG(1), g_kilonoid_aim_pitch_degrees * DEG(1));
    if (obj) {
        if ((obj->oclass == MOBY_CLASS_RECEIVER_BOT || obj->oclass == MOBY_CLASS_RECEIVER_BOT_2
             || obj->oclass == 0xed4 /* moby class 3796 */)
            && *(unsigned char *)(obj->pvars + 0x3b1) == 255) {
            state->target = 0;
            return;
        }
        if (obj->oclass == MOBY_CLASS_ROBOT_2) {
            state->target = 0;
            return;
        }
        state->target = obj;
        if ((unsigned char)moby->next_seq != 2)
            anim_start_blended(moby, 2, 0, 5);
        FastVecSub(delta, moby->position, g_hero.motion.pos);
        angle = FastVecDot(delta, moby->rot_rows[2]);
        if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE || moby->seq != moby->next_seq || (unsigned char)moby->seq != 2
            || !(angle > 1.1f))
            return;
        qcopy(target, obj->position);
        {
            char *v = moby_get_target_info(obj);

            if (v)
                target[2] += *(float *)(v + 0x10);
            else
                target[2] += g_kilonoid_target_height_offset;
        }
        hue = math_random_int_below(255);
        {
            char *result = part_spawn_gravity_fade(pos, &g_zero_vector_l00, 3, 0x202080, hue, 127, 16,
                                               420000.0f, 420000.0f, 0.0f, 0);

            if (result)
                result[2] = *g_part_tex_ground_effect_l00;
        }
        {
            char *result = part_spawn_gravity_fade(pos, &g_zero_vector_l00, 3, 0x601080, (hue + 128) % 255,
                                               127, 16, 420000.0f, 420000.0f, 0.0f, 0);

            if (result)
                result[2] = *g_part_tex_ground_effect_l00;
        }
        FastVecSub(step, target, pos);
        vec_scale_to_length(step, step, g_kilonoid_shot_velocity_scale);
        FastVecAdd(pos, pos, step);
        if (state->charges && !math_random_int_below(g_kilonoid_shot_sound_id)) {
            float f;
            char *result;

            if (--state->charges < 0)
                state->charges = 0;
            f = weapon_compute_shot_launch_speed(pos, target, 0, g_kilonoid_shot_speed * PER_SEC(1),
                                    -(g_kilonoid_projectile_speed * PER_SEC_SQ(1)));
            FastVecSub(velocity, target, pos);
            velocity[2] = 0;
            vec_scale_to_length(velocity, velocity, g_kilonoid_shot_speed * PER_SEC(1));
            velocity[2] = f;
            result = bouncing_explosive_spawn(moby, pos, velocity, 180, g_kilonoid_projectile_speed * PER_SEC_SQ(1));
            PlayMobySound(3, 0, moby);
            *(float *)(result + 0x2c) = g_kilonoid_projectile_param;
        } else {
            homing_shot_spawn_l00(pos, moby, obj);
            PlayMobySound(0, 0, moby);
        }
        {
            char *v = (char *)&g_weapon_table_l00[g_kilonoid_weapon_index].is_weapon;
            float f = math_random_float_range(0.0f, 0.17f);
            float delay = 1.0f / *(float *)(v + 0x54);

            ++state->shots;
            state->cooldown = delay + f;
        }
        return;
    }
    state->target = 0;
}
