#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/particle.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

/* UpdateAutoTargetFire has a unit of its own for -g (the nop pair before div.s, config/cflags.txt)
 * and its small-data tuning values (-G8). */
extern int g_level_frame_count_l00 __attribute__((sda));
extern float g_homing_param __attribute__((sda));
extern float g_homing_yaw_degrees __attribute__((sda));
extern float g_homing_pitch_degrees __attribute__((sda));
extern float g_homing_speed __attribute__((sda));
extern float g_homing_target_height_offset __attribute__((sda));
/* The unsized macro-address view keeps the absolute load tied to its address register. */
extern int g_current_game_mode_l00[] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern unsigned char *g_part_tex_ground_effect_l00 NOT_SDA;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char *moby_get_or_find_target(void *, void *, float, float, float, float, float, int);
extern TargetInfo *moby_get_target_info(char *);
extern char *homing_l00_shot_spawn(void *, char *, char *);

typedef struct {
    char pad[0x24];
    unsigned char phase;
    unsigned char shots;
    char pad26[2];
    char *target;
    char pad2C[12];
    int slot;
    float cooldown;
} State;

/* Fires the Synthenoid's homing shot. When its cooldown has run out and the frame matches its
   slot (one frame in four), it looks for a target and remembers it in the state (0 if none or
   rejected). It shoots only in animation 2, more than 1.1 units above the hero along its own up
   axis and outside game mode 2: two sparks, a homing shot, a sound, then a new cooldown from the
   weapon's rate plus a random delay of up to 0.17. */
void UpdateAutoTargetFire(Moby *moby, State *state)
{
    float muzzle_position[4], to_player[4], target[4], shot_offset[4];
    Moby *found;
    TargetInfo *target_info;
    Particle *spark;
    int spark_rotation;
    float dot;
    char *entry;

    if (!fast_dec_float_timer(&state->cooldown) || g_level_frame_count_l00 % 4 != state->slot)
        return;
    moby_transform_joint_to_world(moby, 1, muzzle_position);
    state->phase ^= 1;
    found = moby_get_or_find_target(muzzle_position, g_camera_l00.matrix[0], g_homing_yaw_degrees * DEG(1), g_homing_pitch_degrees * DEG(1), g_homing_param, g_homing_yaw_degrees * DEG(1), g_homing_pitch_degrees * DEG(1), 0);
    if (found) {
        if ((found->oclass == MOBY_CLASS_RECEIVER_BOT || found->oclass == MOBY_CLASS_RECEIVER_BOT_2 || found->oclass == 0xED4 /* moby class 3796 */) &&
            *(unsigned char *)(found->pvars + 0x3B1) == 255) {
            state->target = 0;
            return;
        }
        if (found->oclass == MOBY_CLASS_ROBOT_2) {
            state->target = 0;
            return;
        }
        state->target = found;
        if (moby->next_seq != 2)
            anim_start_blended(moby, 2, 0, 5);
        FastVecSub(to_player, moby->position, g_hero.motion.pos);
        dot = FastVecDot(to_player, moby->rot_rows[2]);
        if (g_current_game_mode_l00[0] != GAME_MODE_CUTSCENE && moby->seq == moby->next_seq &&
            moby->seq == 2 && dot > 1.1f) {
            qcopy_nc(target, found->position);
            target_info = moby_get_target_info(found);
            if (target_info)
                target[2] += target_info->aim_height;
            else
                target[2] += g_homing_target_height_offset;
            spark_rotation = math_random_int_below(255);
            spark = part_spawn_gravity_fade(muzzle_position, &g_zero_vector_l00, 3, 0x202080, spark_rotation, 127, 16, 420000.0f, 420000.0f, 0.0f, 0);
            if (spark)
                spark->texture = *g_part_tex_ground_effect_l00;
            spark = part_spawn_gravity_fade(muzzle_position, &g_zero_vector_l00, 3, 0x601080, (spark_rotation + 128) % 255, 127, 16,
                                 420000.0f, 420000.0f, 0.0f, 0);
            if (spark)
                spark->texture = *g_part_tex_ground_effect_l00;
            FastVecSub(shot_offset, target, muzzle_position);
            vec_scale_to_length(shot_offset, shot_offset, g_homing_speed);
            FastVecAdd(muzzle_position, muzzle_position, shot_offset);
            homing_l00_shot_spawn(muzzle_position, moby, found);
            PlayMobySound(0, 0, moby);
            {
                int selected = g_item_slot_to_record[ITEM_SYNTHENOID];
                entry = (char *)&g_weapon_table_l00[selected].is_weapon;
            }
            dot = math_random_float_range(0.0f, 0.17f);
            state->cooldown = 1.0f / *(float *)(entry + 0x54) + dot;
            state->shots++;
        }
    } else {
        state->target = 0;
    }
}
