#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
extern int g_level_frame_count_l00 __attribute__((sda));
extern float g_homing_param __attribute__((sda));
extern float g_homing_yaw_degrees __attribute__((sda));
extern float g_homing_pitch_degrees __attribute__((sda));
extern float g_homing_speed __attribute__((sda));
extern float g_homing_target_height_offset __attribute__((sda));
extern int g_current_game_mode_l00[] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern unsigned char *g_part_tex_ground_effect_l00 NOT_SDA;
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char *moby_get_or_find_target(void *, void *, int, float, float, float, float, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern TargetInfo *moby_get_target_info(char *);
extern char *homing_l00_shot_spawn_pal(void *, char *, char *);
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

/* Lets a Synthenoid pick a target in front of it and, when ready, fire a homing shot at it (PAL: 50 Hz cooldown). */
void synthenoid_fire_homing_shot_pal(Moby *self, State *state)
{
    float pos[4], v[4], target[4], dir[4];
    Moby *obj;
    TargetInfo *bone;
    Particle *part;
    int angle;
    float dot;
    char *entry;

    if (!fast_dec_float_timer(&state->cooldown) || g_level_frame_count_l00 % 4 != state->slot)
        return;
    moby_transform_joint_to_world(self, 1, pos);
    state->phase ^= 1;
    obj = moby_get_or_find_target(pos, g_camera_l00.matrix[0], 0, g_homing_yaw_degrees * 0.017453294f,
                            g_homing_pitch_degrees * 0.017453294f, g_homing_param,
                            g_homing_yaw_degrees * 0.017453294f, g_homing_pitch_degrees * 0.017453294f);
    if (obj) {
        if ((obj->oclass == MOBY_CLASS_RECEIVER_BOT || obj->oclass == MOBY_CLASS_RECEIVER_BOT_2 || obj->oclass == 0xED4) &&
            *(unsigned char *)(obj->pvars + 0x3B1) == 255) {
            state->target = 0;
            return;
        }
        if (obj->oclass == MOBY_CLASS_ROBOT_2) {
            state->target = 0;
            return;
        }
        state->target = obj;
        if (self->next_seq != 2)
            anim_start_blended_pal(self, 2, 0, 4);
        FastVecSub(v, self->position, g_hero.motion.pos);
        dot = FastVecDot(v, self->rot_rows[2]);
        if (g_current_game_mode_l00[0] != GAME_MODE_CUTSCENE && self->seq == self->next_seq &&
            self->seq == 2 && dot > 1.1f) {
            qcopy_nc(target, obj->position);
            bone = moby_get_target_info(obj);
            if (bone)
                target[2] += bone->aim_height;
            else
                target[2] += g_homing_target_height_offset;
            angle = math_random_int_below(255);
            part = part_spawn_gravity_fade(pos, &g_zero_vector_l00, 2, 0x202080, angle, 127, 16, 420000.0f, 420000.0f, 0.0f, 0);
            if (part)
                part->texture = *g_part_tex_ground_effect_l00;
            part = part_spawn_gravity_fade(pos, &g_zero_vector_l00, 2, 0x601080, (angle + 128) % 255, 127, 16,
                                 420000.0f, 420000.0f, 0.0f, 0);
            if (part)
                part->texture = *g_part_tex_ground_effect_l00;
            FastVecSub(dir, target, pos);
            vec_scale_to_length(dir, dir, g_homing_speed);
            FastVecAdd(pos, pos, dir);
            homing_l00_shot_spawn_pal(pos, self, obj);
            PlayMobySound(0, 0, self);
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
