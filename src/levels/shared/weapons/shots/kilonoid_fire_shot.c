#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* kilonoid_fire_shot has a unit of its own: -g keeps retail's padding before its final div.s
 * (config/cflags.txt). */
extern int ref_L00_003D40D8_00(float *);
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
extern void ref_L00_003D40D8_01(char *,int,float *);
extern char *ref_L00_003D40D8_02(float *,char *,int,float,float,float,float,float);
extern void ref_L00_003D40D8_03(char *,int,int,int);
extern void ref_L00_003D40D8_04(float *,void *,void *);
extern float ref_L00_003D40D8_05(float *,void *);
extern char *ref_L00_003D40D8_06(char *);
extern int ref_L00_003D40D8_07(int);
extern char *ref_L00_003D40D8_08(float *,char *,int,int,int,int,int,float,float,float,int);
extern void ref_L00_003D40D8_09(float *,float *,float);
extern void ref_L00_003D40D8_10(float *,float *,float *);
extern float ref_L00_003D40D8_11(float *,float *,int,float,float);
extern char *ref_L00_003D40D8_12(char *,float *,float *,int,float);
extern int ref_L00_003D40D8_13(int,int,char *);
extern void ref_L00_003D40D8_14(float *,char *,char *);
extern float ref_L00_003D40D8_15(float,float);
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

    if (!ref_L00_003D40D8_00(&state->cooldown))
        return;
    if (g_level_frame_count_l00 % 4 != state->frame)
        return;
    ref_L00_003D40D8_01(moby, 1, pos);
    state->alternate ^= 1;
    obj = ref_L00_003D40D8_02(pos, (char *)g_camera_l00.matrix[0], 0,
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
            ref_L00_003D40D8_03(moby, 2, 0, 5);
        ref_L00_003D40D8_04(delta, moby->position, g_hero.motion.pos);
        angle = ref_L00_003D40D8_05(delta, moby->rot_rows[2]);
        if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE || moby->seq != moby->next_seq || (unsigned char)moby->seq != 2
            || !(angle > 1.1f))
            return;
        qcopy(target, obj->position);
        {
            char *v = ref_L00_003D40D8_06(obj);

            if (v)
                target[2] += *(float *)(v + 0x10);
            else
                target[2] += g_kilonoid_target_height_offset;
        }
        hue = ref_L00_003D40D8_07(255);
        {
            char *result = ref_L00_003D40D8_08(pos, &g_zero_vector_l00, 3, 0x202080, hue, 127, 16,
                                               420000.0f, 420000.0f, 0.0f, 0);

            if (result)
                result[2] = *g_part_tex_ground_effect_l00;
        }
        {
            char *result = ref_L00_003D40D8_08(pos, &g_zero_vector_l00, 3, 0x601080, (hue + 128) % 255,
                                               127, 16, 420000.0f, 420000.0f, 0.0f, 0);

            if (result)
                result[2] = *g_part_tex_ground_effect_l00;
        }
        ref_L00_003D40D8_04(step, target, pos);
        ref_L00_003D40D8_09(step, step, g_kilonoid_shot_velocity_scale);
        ref_L00_003D40D8_10(pos, pos, step);
        if (state->charges && !ref_L00_003D40D8_07(g_kilonoid_shot_sound_id)) {
            float f;
            char *result;

            if (--state->charges < 0)
                state->charges = 0;
            f = ref_L00_003D40D8_11(pos, target, 0, g_kilonoid_shot_speed * PER_SEC(1),
                                    -(g_kilonoid_projectile_speed * PER_SEC_SQ(1)));
            ref_L00_003D40D8_04(velocity, target, pos);
            velocity[2] = 0;
            ref_L00_003D40D8_09(velocity, velocity, g_kilonoid_shot_speed * PER_SEC(1));
            velocity[2] = f;
            result = ref_L00_003D40D8_12(moby, pos, velocity, 180, g_kilonoid_projectile_speed * PER_SEC_SQ(1));
            ref_L00_003D40D8_13(3, 0, moby);
            *(float *)(result + 0x2c) = g_kilonoid_projectile_param;
        } else {
            ref_L00_003D40D8_14(pos, moby, obj);
            ref_L00_003D40D8_13(0, 0, moby);
        }
        {
            char *v = (char *)&g_weapon_table_l00[g_kilonoid_weapon_index].is_weapon;
            float f = ref_L00_003D40D8_15(0.0f, 0.17f);
            float delay = 1.0f / *(float *)(v + 0x54);

            ++state->shots;
            state->cooldown = delay + f;
        }
        return;
    }
    state->target = 0;
}
