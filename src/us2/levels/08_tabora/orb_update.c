/* func_US2_L08_003CDBA0, the USA v2.00 copy of func_L08_003CC750: the same C, where rename func_002B0A18 becomes func_US2_002B1880. */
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
extern void DeleteMoby(void *), value_set_entry_by_index_us2(int, int);
extern int level_get_saved_count(void);
void orb_update_us2(Moby *object) {
    OrbVars *state;
    float vector[4] __attribute__((aligned(16)));
    float distance, speed, threshold;
    (object->state_time)++;
    state = (object->pvars);
    switch ((object->state)) {
    case 0:
        (object->alpha) = 0x50;
        (object->flags) |= 0x800;
        moby_set_state(object,1,-1);
        if ((object->next_seq)) anim_start_blended(object,0,0,0);
        break;
    case 1:
        if (vec_distance_xy(object->position,g_hero.motion.pos) < g_orb_pickup_distance) {
            (state->base_speed) = g_orb_reset_value;
            if ((object->next_seq) != 1) anim_start_blended(object,1,0,0x14);
            (object->anim_speed) = (state->base_speed) + (state->base_speed);
            moby_set_state(object,2,-1);
        }
        if ((object->in_view)) gfx_draw_glowing_spark_rings(object);
        break;
    case 2:
        (state->base_speed) += (1.0f - (state->base_speed)) * g_orb_ease_rate;
        (object->anim_speed) = (state->base_speed) + (state->base_speed);
        FastVecSub(vector,g_hero.motion.pos,object->position);
        vector[2] += 0.6f;
        distance = vec_length_xy(vector);
        threshold = 0.12f;
        if ((object->state_time) < 180) {
            if ((*(int *)((char *)(&g_hero.motion)+0x2214)) != 0x31)
                speed = g_orb_fly_speed_near * ((state->base_speed) * 0.016666668f);
            else {
                speed = g_orb_fly_speed_far * ((state->base_speed) * 0.016666668f);
                threshold = 0.8f;
            }
        } else speed = (state->base_speed) + (state->base_speed);
        clamp_vector_length(vector,vector,speed);
        FastVecAdd(object->position,object->position,vector);
        if (object->scale > 0.1f || distance < threshold || distance < speed)
            object->scale -= g_orb_shrink_rate * (object->pclass->scale);
        if ((distance < speed && object->scale < (object->pclass->scale)*0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            snd_play_from_class_bank(3,0,object,0x96A);
            g_orb_counter++;
            if ((*(char * *)((char *)(((char *)state))+4))) {
                g_moby_spawn_state_flags_a.flags[(*(short *)((char *)((state->flag_owner))+0xB2))] = (*(u8 *)((char *)((state->flag_owner))+0xB0))+2;
                if ((*(u8 *)((char *)((state->flag_owner))+0xB0)) == 0xFF ||
                    (!(g_moby_state_flags[(*(u8 *)((char *)((state->flag_owner))+0xB0))] & 0x80) &&
                     ((*(u8 *)((char *)(g_moby_group_flags)+((*(u8 *)((char *)((state->flag_owner))+0xB0))+(g_current_map_index<<4)))) & 0x80)))
                    g_moby_spawn_state_flags_b.flags[(*(short *)((char *)((state->flag_owner))+0xB2))] = (*(u8 *)((char *)((state->flag_owner))+0xB0))+2;
                {
                    u16 index = (*(u16 *)((char *)((state->flag_owner))+0xB2));
                    if (index & 1) {
                        u8 *bits = (u8 *)g_moby_nibble_table + (((short)index >> 1) + (g_current_map_index << 10));
                        if (((*bits >> 4) & 7) != 7) *bits += 0x10;
                    } else {
                        u8 *bits = (u8 *)g_moby_nibble_table + (((short)index >> 1) + (g_current_map_index << 10));
                        if ((*bits & 7) != 7) ++*bits;
                    }
                }
            }
            DeleteMoby(object);
            if (!level_get_saved_count() && !g_item_enabled_flags[ITEM_MAPPER]) {
                g_item_enabled_flags[ITEM_MAPPER] = 1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index_us2(0x1233,-1);
                g_orb_update_flag = 1;
            }
        } else gfx_draw_glowing_spark_rings(object);
        break;
    }
}
