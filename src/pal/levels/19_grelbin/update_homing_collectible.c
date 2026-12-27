#include "common.h"
#include "enums/text_id_pal.h"
#include "kill_counts.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/player_stats.h"
/* UpdateHomingCollectible_pal, the PAL copy of UpdateHomingCollectible: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename EmitGrelbinGlowSprites becomes EmitGrelbinGlowSprites_pal; rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal; wrap *(float *)(*(u8 **)(object + 0x24) + 0x24) (({e}) * 1.2. */
#include "pvars/homing_collectible.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/skill_point.h"

extern int g_current_map_index[] __attribute__((sda));
extern float g_warp_trigger_radius __attribute__((sda)), g_warp_trigger_speed_in __attribute__((sda));
extern float g_warp_trigger_speed_out __attribute__((sda)), g_warp_trigger_blend_rate __attribute__((sda));
extern float g_warp_trigger_height_range __attribute__((sda)), g_warp_trigger_reset_value __attribute__((sda));
extern float g_warp_trigger_lift_rate __attribute__((sda));
extern u8 g_moby_kill_counts[];
extern PlayerStats g_player_stats MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l19[] MACRO_ADDR;
extern void anim_start_blended_pal(void *, int, int, int);
extern void EmitGrelbinGlowSprites_pal(void *);
extern void msg_box_show_short_text_id_pal(int, int);

/* A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives. (PAL version) */
void UpdateHomingCollectible_pal(Moby *object)
{
    float direction[4] __attribute__((aligned(16)));
    HomingCollectibleVars *vars = object->pvars;
    float distance, movement, threshold;
    switch (object->state) {
    case 0:
        object->alpha = 0x80;
        object->glow_color = 0xFFAAAAAA;
        object->flags |= 0x800;
        object->state = 1;
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 0);
        break;
    case 1:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < g_warp_trigger_radius &&
            math_fabs(object->position[2] - g_hero.motion.pos[2]) < g_warp_trigger_height_range) {
            vars->anim_speed = g_warp_trigger_reset_value;
            if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 20);
            object->anim_speed = vars->anim_speed + vars->anim_speed;
            object->state = 2;
        }
        if (object->in_view) EmitGrelbinGlowSprites_pal(object);
        break;
    case 2:
        if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 20);
        vars->anim_speed += (1.0f - vars->anim_speed) * g_warp_trigger_blend_rate;
        object->anim_speed = vars->anim_speed + vars->anim_speed;
        FastVecSub(direction, g_hero.motion.pos, object->position);
        direction[2] += 0.6f;
        distance = vec_length_xy(direction);
        threshold = 0.12f;
        if (g_hero.state.current != HERO_STATE_RIDE)
            movement = g_warp_trigger_speed_in * (vars->anim_speed * PAL_SPEED(PER_SEC(1)));
        else {
            movement = g_warp_trigger_speed_out * (vars->anim_speed * PAL_SPEED(PER_SEC(1)));
            threshold = 0.8f;
        }
        clamp_vector_length(direction, direction, movement);
        FastVecAdd(object->position, object->position, direction);
        if (object->scale > 0.1f || distance < threshold || distance < movement)
            object->scale -= g_warp_trigger_lift_rate * (object->pclass->scale * 1.2f);
        if ((distance < movement &&
             object->scale < object->pclass->scale * 0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->linked) {
                Moby *linked = vars->linked;
                int flag_index = (unsigned short)linked->uid;
                if (flag_index & 1) {
                    unsigned char *flag_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], flag_index);
                    if (((*flag_byte >> 4) & 7) != 7) {
                        *flag_byte += 0x10;
                    }
                } else {
                    unsigned char *flag_byte = &KILL_COUNT_BYTE_ON(g_current_map_index[0], flag_index);
                    if ((*flag_byte & 7) != 7) {
                        *flag_byte += 1;
                    }
                }
                DeleteMoby(vars->linked);
            }
            g_player_stats.moonstones++;
            snd_play_from_class_bank(3, 0, object, 0x11C7);
            DeleteMoby(object);
            if (!text_sum_subtitle_lengths() && !g_skill_points[SKILL_POINT_BE_A_MOON_CHILD]) {
                g_skill_points[SKILL_POINT_BE_A_MOON_CHILD] = 1;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                g_scene_trigger_flag_l19[0] = 1;
            }
            DeleteMoby(object);
        } else EmitGrelbinGlowSprites_pal(object);
        break;
    }
}
