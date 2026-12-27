#include "common.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"
#include "enums/item_id.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;
/* orb_update_pal, the PAL copy of orb_update: the same C, where 1/60 becomes 0.02, the 180-tick
   limit becomes 150, and the fall-through speed and the shrink rate gain their 6/5 scale. */
#include "pvars/orb.h"
extern char g_moby_group_flags[];
extern char g_moby_nibble_table[];
extern u8 g_mission_flags_l08[] MACRO_ADDR;
extern int g_current_map_index;
extern u16 g_orb_counter;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_scene_trigger_flag_l08 __attribute__((sda));
extern float g_orb_pickup_distance __attribute__((sda)), g_orb_fly_speed_near __attribute__((sda)), g_orb_fly_speed_far __attribute__((sda));
extern float g_orb_ease_rate __attribute__((sda)), g_orb_reset_value __attribute__((sda)), g_orb_shrink_rate __attribute__((sda));
extern void anim_start_blended_pal(void *,int,int,int);
extern void gfx_draw_glowing_spark_rings_pal(void *);
extern void value_set_entry_by_index_pal(int, int);
/* Collectible that waits until the hero is close, then flies to the hero, shrinks, and is collected with a sound and a saved flag (PAL: 50 Hz timings). */
void orb_update_pal(Moby *moby) {
    OrbVars *vars;
    float to_hero[4] __attribute__((aligned(16)));
    float hero_distance, fly_speed, arrive_distance;
    moby->state_time++;
    vars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby->alpha = 0x50;
        moby->flags |= 0x800;
        moby_set_state(moby,1,-1);
        if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        break;
    case 1:
        if (vec_distance_xy(moby->position,g_hero.motion.pos) < g_orb_pickup_distance) {
            vars->base_speed = g_orb_reset_value;
            if (moby->next_seq != 1) anim_start_blended_pal(moby,1,0,0x14);
            moby->anim_speed = vars->base_speed + vars->base_speed;
            moby_set_state(moby,2,-1);
        }
        if (moby->in_view) gfx_draw_glowing_spark_rings_pal(moby);
        break;
    case 2:
        vars->base_speed += (1.0f - vars->base_speed) * g_orb_ease_rate;
        moby->anim_speed = vars->base_speed + vars->base_speed;
        FastVecSub(to_hero,g_hero.motion.pos,moby->position);
        to_hero[2] += 0.6f;
        hero_distance = vec_length_xy(to_hero);
        arrive_distance = 0.12f;
        if (moby->state_time < 150) {
            if ((*(int *)((char *)g_hero.motion.pos+0x2214)) != 0x31)
                fly_speed = g_orb_fly_speed_near * (vars->base_speed * PAL_SPEED(PER_SEC(1)));
            else {
                fly_speed = g_orb_fly_speed_far * (vars->base_speed * PAL_SPEED(PER_SEC(1)));
                arrive_distance = 0.8f;
            }
        } else fly_speed = vars->base_speed * 2.4f;
        clamp_vector_length(to_hero,to_hero,fly_speed);
        FastVecAdd(moby->position,moby->position,to_hero);
        if (moby->scale > 0.1f || hero_distance < arrive_distance || hero_distance < fly_speed)
            moby->scale -= g_orb_shrink_rate * (moby->pclass->scale * 1.2f);
        if ((hero_distance < fly_speed && moby->scale < moby->pclass->scale*0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            snd_play_from_class_bank(3,0,moby,0x96A);
            g_orb_counter++;
            if ((*(char * *)((char *)((vars))+4))) {
                g_level_state_l08.mobys.gone[(*(short *)((char *)((vars->flag_owner))+0xB2))] = (*(u8 *)((char *)((vars->flag_owner))+0xB0))+2;
                if ((*(u8 *)((char *)((vars->flag_owner))+0xB0)) == 0xFF ||
                    (!(g_mission_flags_l08[(*(u8 *)((char *)((vars->flag_owner))+0xB0))] & 0x80) &&
                     ((*(u8 *)((char *)g_moby_group_flags+((*(u8 *)((char *)((vars->flag_owner))+0xB0))+(g_current_map_index<<4)))) & 0x80)))
                    g_level_checkpoint_l08.mobys.gone[(*(short *)((char *)((vars->flag_owner))+0xB2))] = (*(u8 *)((char *)((vars->flag_owner))+0xB0))+2;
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
                value_set_entry_by_index_pal(0x1233,-1);
                g_scene_trigger_flag_l08 = 1;
            }
        } else gfx_draw_glowing_spark_rings_pal(moby);
        break;
    }
}
