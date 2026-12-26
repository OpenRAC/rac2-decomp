#include "common.h"
#include "structs/moby.h"
#include "pvars/orb.h"
#include "structs/hero.h"
#include "enums/item_id.h"
extern char g_moby_group_flags[];
extern char g_moby_nibble_table[];
extern u8 g_moby_state_flags[] MACRO_ADDR;
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_a, g_moby_spawn_state_flags_b;
extern int g_current_map_index;
extern u16 g_orb_counter;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_orb_update_flag __attribute__((sda));
extern float g_orb_pickup_distance __attribute__((sda)), g_orb_fly_speed_near __attribute__((sda)), g_orb_fly_speed_far __attribute__((sda));
extern float g_orb_ease_rate __attribute__((sda)), g_orb_reset_value __attribute__((sda)), g_orb_shrink_rate __attribute__((sda));
extern void moby_set_state(void *,int,int), anim_start_blended(void *,int,int,int);
extern void gfx_draw_glowing_spark_rings(void *);
extern float vec_distance_xy(void *,void *), vec_length_xy(void *);
extern void FastVecSub(void *,void *,void *), clamp_vector_length(void *,void *,float), FastVecAdd(void *,void *,void *);
extern int snd_play_from_class_bank(int,int,void *,int);
extern int snd_play_from_global_bank(int, int, void *);
extern void DeleteMoby(void *), value_set_entry_by_index(int, int);
extern int level_get_saved_count(void);
/* Collectible that waits until the hero is close, then flies to the hero, shrinks, and is collected with a sound and a saved flag. */
void orb_update(Moby *moby) {
    OrbVars *vars;
    float to_hero[4] __attribute__((aligned(16)));
    float hero_distance, fly_speed, arrive_distance;
    (moby->state_time)++;
    vars = (moby->pvars);
    switch ((moby->state)) {
    case 0:
        (moby->alpha) = 0x50;
        (moby->flags) |= 0x800;
        moby_set_state(moby,1,-1);
        if ((moby->next_seq)) anim_start_blended(moby,0,0,0);
        break;
    case 1:
        if (vec_distance_xy(moby->position,g_hero.motion.pos) < g_orb_pickup_distance) {
            (vars->base_speed) = g_orb_reset_value;
            if ((moby->next_seq) != 1) anim_start_blended(moby,1,0,0x14);
            (moby->anim_speed) = (vars->base_speed) + (vars->base_speed);
            moby_set_state(moby,2,-1);
        }
        if ((moby->in_view)) gfx_draw_glowing_spark_rings(moby);
        break;
    case 2:
        (vars->base_speed) += (1.0f - (vars->base_speed)) * g_orb_ease_rate;
        (moby->anim_speed) = (vars->base_speed) + (vars->base_speed);
        FastVecSub(to_hero,g_hero.motion.pos,moby->position);
        to_hero[2] += 0.6f;
        hero_distance = vec_length_xy(to_hero);
        arrive_distance = 0.12f;
        if ((moby->state_time) < 180) {
            if ((*(int *)((char *)(&g_hero.motion)+0x2214)) != 0x31)
                fly_speed = g_orb_fly_speed_near * ((vars->base_speed) * 0.016666668f);
            else {
                fly_speed = g_orb_fly_speed_far * ((vars->base_speed) * 0.016666668f);
                arrive_distance = 0.8f;
            }
        } else fly_speed = (vars->base_speed) + (vars->base_speed);
        clamp_vector_length(to_hero,to_hero,fly_speed);
        FastVecAdd(moby->position,moby->position,to_hero);
        if (moby->scale > 0.1f || hero_distance < arrive_distance || hero_distance < fly_speed)
            moby->scale -= g_orb_shrink_rate * (moby->pclass->scale);
        if ((hero_distance < fly_speed && moby->scale < (moby->pclass->scale)*0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            snd_play_from_class_bank(3,0,moby,0x96A);
            g_orb_counter++;
            if ((*(char * *)((char *)(((char *)vars))+4))) {
                g_moby_spawn_state_flags_a.flags[(*(short *)((char *)((vars->flag_owner))+0xB2))] = (*(u8 *)((char *)((vars->flag_owner))+0xB0))+2;
                if ((*(u8 *)((char *)((vars->flag_owner))+0xB0)) == 0xFF ||
                    (!(g_moby_state_flags[(*(u8 *)((char *)((vars->flag_owner))+0xB0))] & 0x80) &&
                     ((*(u8 *)((char *)(g_moby_group_flags)+((*(u8 *)((char *)((vars->flag_owner))+0xB0))+(g_current_map_index<<4)))) & 0x80)))
                    g_moby_spawn_state_flags_b.flags[(*(short *)((char *)((vars->flag_owner))+0xB2))] = (*(u8 *)((char *)((vars->flag_owner))+0xB0))+2;
                {
                    u16 flag_index = (*(u16 *)((char *)((vars->flag_owner))+0xB2));
                    if (flag_index & 1) {
                        u8 *flag_bits = (u8 *)g_moby_nibble_table + (((short)flag_index >> 1) + (g_current_map_index << 10));
                        if (((*flag_bits >> 4) & 7) != 7) *flag_bits += 0x10;
                    } else {
                        u8 *flag_bits = (u8 *)g_moby_nibble_table + (((short)flag_index >> 1) + (g_current_map_index << 10));
                        if ((*flag_bits & 7) != 7) ++*flag_bits;
                    }
                }
            }
            DeleteMoby(moby);
            if (!level_get_saved_count() && !g_item_enabled_flags[ITEM_MAPPER]) {
                g_item_enabled_flags[ITEM_MAPPER] = 1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index(0x1233,-1);
                g_orb_update_flag = 1;
            }
        } else gfx_draw_glowing_spark_rings(moby);
        break;
    }
}
