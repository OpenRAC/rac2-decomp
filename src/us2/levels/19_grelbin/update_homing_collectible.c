#include "names.h"
/* func_US2_L19_00424878, the USA v2.00 copy of func_L19_00423548: the same C, where rename func_002B0A18 becomes func_US2_002B1880. */
#include "common.h"
#include "pvars/homing_collectible.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern int g_current_map_index[] __attribute__((sda));
extern float g_warp_trigger_radius __attribute__((sda)), g_warp_trigger_speed_in __attribute__((sda));
extern float g_warp_trigger_speed_out __attribute__((sda)), g_warp_trigger_blend_rate __attribute__((sda));
extern float g_warp_trigger_height_range __attribute__((sda)), g_warp_trigger_reset_value __attribute__((sda));
extern float g_warp_trigger_lift_rate __attribute__((sda));
extern u8 g_moby_nibble_table[];
/* Player stats: the pending bolt credit at +0x1C. */
typedef struct { u8 pad0[0x1C]; int pending_bolts; } PlayerStats;
extern PlayerStats g_player_stats MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_warp_triggered_flags[] MACRO_ADDR;
extern void anim_start_blended(void *, int, int, int);
extern void EmitGrelbinGlowSprites(void *);
extern float vec_distance_xy(void *, void *);
extern float math_fabs(float);
extern float vec_length_xy(void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void clamp_vector_length(void *, void *, float);
extern void DeleteMoby(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int snd_play_from_global_bank(int, int, void *);
extern int text_sum_subtitle_lengths(void);
extern void value_set_entry_by_index_us2(int, int);

/* A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives (USA v2.00 copy). */
void UpdateHomingCollectible_us2(Moby *object)
{
    float direction[4] __attribute__((aligned(16)));
    HomingCollectibleVars *state = object->pvars;
    float distance, movement, threshold;
    switch (object->state) {
    case 0:
        object->alpha = 0x80;
        object->glow_color = 0xFFAAAAAA;
        object->flags |= 0x800;
        object->state = 1;
        if (object->next_seq) anim_start_blended(object, 0, 0, 0);
        break;
    case 1:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < g_warp_trigger_radius &&
            math_fabs(object->position[2] - g_hero.motion.pos[2]) < g_warp_trigger_height_range) {
            state->anim_speed = g_warp_trigger_reset_value;
            if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
            object->anim_speed = state->anim_speed + state->anim_speed;
            object->state = 2;
        }
        if (object->in_view) EmitGrelbinGlowSprites(object);
        break;
    case 2:
        if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
        state->anim_speed += (1.0f - state->anim_speed) * g_warp_trigger_blend_rate;
        object->anim_speed = state->anim_speed + state->anim_speed;
        FastVecSub(direction, g_hero.motion.pos, object->position);
        direction[2] += 0.6f;
        distance = vec_length_xy(direction);
        threshold = 0.12f;
        if (g_hero.state.current != HERO_STATE_RIDE)
            movement = g_warp_trigger_speed_in * (state->anim_speed * 0.016666668f);
        else {
            movement = g_warp_trigger_speed_out * (state->anim_speed * 0.016666668f);
            threshold = 0.8f;
        }
        clamp_vector_length(direction, direction, movement);
        FastVecAdd(object->position, object->position, direction);
        if (object->scale > 0.1f || distance < threshold || distance < movement)
            object->scale -= g_warp_trigger_lift_rate * object->pclass->scale;
        if ((distance < movement &&
             object->scale < object->pclass->scale * 0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (state->linked) {
                u8 *linked = state->linked;
                int h = *(unsigned short *)(linked + 0xB2);
                if (h & 1) {
                    unsigned char *e = &g_moby_nibble_table[((short)h >> 1) + (g_current_map_index[0] << 10)];
                    if (((*e >> 4) & 7) != 7) {
                        *e += 0x10;
                    }
                } else {
                    unsigned char *e = &g_moby_nibble_table[((short)h >> 1) + (g_current_map_index[0] << 10)];
                    if ((*e & 7) != 7) {
                        *e += 1;
                    }
                }
                DeleteMoby(state->linked);
            }
            g_player_stats.pending_bolts++;
            snd_play_from_class_bank(3, 0, object, 0x11C7);
            DeleteMoby(object);
            if (!text_sum_subtitle_lengths() && !g_item_enabled_flags[ITEM_COMMANDO_SUIT]) {
                g_item_enabled_flags[ITEM_COMMANDO_SUIT] = 1;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index_us2(0x1233, -1);
                g_warp_triggered_flags[0] = 1;
            }
            DeleteMoby(object);
        } else EmitGrelbinGlowSprites(object);
        break;
    }
}
