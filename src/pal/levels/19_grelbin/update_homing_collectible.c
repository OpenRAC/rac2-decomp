#include "names.h"
/* func_PAL_L19_00428CC0, the PAL copy of func_L19_00423548: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_L19_00423270 becomes func_PAL_L19_004289C0; rename func_002B0A18 becomes func_PAL_002B1588; wrap *(float *)(*(u8 **)(object + 0x24) + 0x24) (({e}) * 1.2. */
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
extern void anim_start_blended_pal(void *, int, int, int);
extern void EmitGrelbinGlowSprites_pal(void *);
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
extern void value_set_entry_by_index_pal(int, int);

/* A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives. (PAL version) */
void UpdateHomingCollectible_pal(Moby *moby)
{
    float direction[4] __attribute__((aligned(16)));
    HomingCollectibleVars *vars = moby->pvars;
    float distance, movement, threshold;
    switch (moby->state) {
    case 0:
        moby->alpha = 0x80;
        moby->glow_color = 0xFFAAAAAA;
        moby->flags |= 0x800;
        moby->state = 1;
        if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 0);
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < g_warp_trigger_radius &&
            math_fabs(moby->position[2] - g_hero.motion.pos[2]) < g_warp_trigger_height_range) {
            vars->anim_speed = g_warp_trigger_reset_value;
            if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 20);
            moby->anim_speed = vars->anim_speed + vars->anim_speed;
            moby->state = 2;
        }
        if (moby->in_view) EmitGrelbinGlowSprites_pal(moby);
        break;
    case 2:
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 20);
        vars->anim_speed += (1.0f - vars->anim_speed) * g_warp_trigger_blend_rate;
        moby->anim_speed = vars->anim_speed + vars->anim_speed;
        FastVecSub(direction, g_hero.motion.pos, moby->position);
        direction[2] += 0.6f;
        distance = vec_length_xy(direction);
        threshold = 0.12f;
        if (g_hero.state.current != HERO_STATE_RIDE)
            movement = g_warp_trigger_speed_in * (vars->anim_speed * 0.020000001f);
        else {
            movement = g_warp_trigger_speed_out * (vars->anim_speed * 0.020000001f);
            threshold = 0.8f;
        }
        clamp_vector_length(direction, direction, movement);
        FastVecAdd(moby->position, moby->position, direction);
        if (moby->scale > 0.1f || distance < threshold || distance < movement)
            moby->scale -= g_warp_trigger_lift_rate * ((moby->pclass->scale) * 1.2f);
        if ((distance < movement &&
             moby->scale < moby->pclass->scale * 0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->linked) {
                u8 *linked = vars->linked;
                int uid = *(unsigned short *)(linked + 0xB2);
                if (uid & 1) {
                    unsigned char *nibble_ptr = &g_moby_nibble_table[((short)uid >> 1) + (g_current_map_index[0] << 10)];
                    if (((*nibble_ptr >> 4) & 7) != 7) {
                        *nibble_ptr += 0x10;
                    }
                } else {
                    unsigned char *nibble_ptr = &g_moby_nibble_table[((short)uid >> 1) + (g_current_map_index[0] << 10)];
                    if ((*nibble_ptr & 7) != 7) {
                        *nibble_ptr += 1;
                    }
                }
                DeleteMoby(vars->linked);
            }
            g_player_stats.pending_bolts++;
            snd_play_from_class_bank(3, 0, moby, 0x11C7);
            DeleteMoby(moby);
            if (!text_sum_subtitle_lengths() && !g_item_enabled_flags[ITEM_COMMANDO_SUIT]) {
                g_item_enabled_flags[ITEM_COMMANDO_SUIT] = 1;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index_pal(0x1233, -1);
                g_warp_triggered_flags[0] = 1;
            }
            DeleteMoby(moby);
        } else EmitGrelbinGlowSprites_pal(moby);
        break;
    }
}
