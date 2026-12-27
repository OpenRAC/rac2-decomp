#include "common.h"
#include "enums/text_id_pal.h"
#include "pal_units.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "vector_math.h"

#include "pvars/spinning_collectible.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "structs/hero.h"
#include "structs/gameplay/spinning_collectible_update.h"

extern int g_current_map_index MACRO_ADDR;
extern int g_current_map_index_gp SDATA(D_001A79F0);
extern u8 g_platinum_bolts[];
extern float g_collectible_height_scale_l05 __attribute__((sda));
extern float g_bob_base_height_l05 __attribute__((sda));
extern float g_bob_amplitude_l05 __attribute__((sda));
extern float g_collectible_spin_x __attribute__((sda));
extern float g_collectible_spin_y __attribute__((sda));
extern float g_collectible_spin_z __attribute__((sda));
extern float g_bolt_bob_spin_speed_l05 __attribute__((sda));
extern int g_sparkle_chance_l05 __attribute__((sda));
extern int g_collectible_update_count __attribute__((sda));
extern Moby *g_pickup_first_moby __attribute__((sda));
extern int g_collectible_spin_timer __attribute__((sda));
extern int g_cutscene_active_flag_l05 __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l05[] __attribute__((sda));
extern void moby_init_randomized_vars_pal(void *);
extern void gold_bolt_glow_rings_update_pal(void *);
extern void part_spawn_sparkle_drift_pal(void *);
extern void msg_box_show_short_text_id_pal(int, int);
extern void cam_blend_moby_update(void *);
extern void gold_bolt_update_pal(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void set_hero_animation_pal(int, int, float);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

/* Updates a spinning collectible: bobs and spins in place, sparkles, and when the hero touches it, records it as taken and saves (PAL). */
void spinning_collectible_update_pal(Moby *actor)
{
    SpinningCollectibleVars *state = actor->pvars;
    int i;
    switch (actor->state) {
    case 0:
        if (state->flag_index == -1 || g_platinum_bolts[state->flag_index + (g_current_map_index_gp << 2)] != 0) {
            DeleteMoby(actor);
            return;
        }
        qcopy(state->base_position, actor->position);
        state->base_position[3] = ((Fields *)actor)->f[0xF8 / 4];
        ((Fields *)actor)->f[0xF0 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xF4 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xF8 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xFC / 4] = math_random_angle();
        state->spin_x = g_collectible_spin_x * PAL_SPEED(DEG_PER_SEC(1));
        state->spin_y = g_collectible_spin_y * PAL_SPEED(DEG_PER_SEC(1));
        state->spin_z = g_collectible_spin_z * PAL_SPEED(DEG_PER_SEC(1));
        if (((Fields *)actor)->h[0x32 / 2] < 64)
            ((Fields *)actor)->h[0x32 / 2] = 64;
        actor->state = 1;
        moby_init_randomized_vars_pal(actor);
        return;
    case 1:
        ((Fields *)actor)->f[0x2C / 4] = actor->pclass->scale * g_collectible_height_scale_l05;
        ((Fields *)actor)->f[0x18 / 4] = state->base_position[2] + g_bob_base_height_l05 +
                                  g_bob_amplitude_l05 * FastSin(((Fields *)actor)->f[0xFC / 4]);
        ((Fields *)actor)->f[0xF0 / 4] = FastAddRotations(((Fields *)actor)->f[0xF0 / 4], g_collectible_spin_x * PAL_SPEED(DEG_PER_SEC(1)));
        ((Fields *)actor)->f[0xF4 / 4] = FastAddRotations(((Fields *)actor)->f[0xF4 / 4], g_collectible_spin_y * PAL_SPEED(DEG_PER_SEC(1)));
        ((Fields *)actor)->f[0xF8 / 4] = FastAddRotations(((Fields *)actor)->f[0xF8 / 4], g_collectible_spin_z * PAL_SPEED(DEG_PER_SEC(1)));
        ((Fields *)actor)->f[0xFC / 4] = FastAddRotations(((Fields *)actor)->f[0xFC / 4], g_bolt_bob_spin_speed_l05 * PAL_SPEED(DEG_PER_SEC(1)));
        gold_bolt_glow_rings_update_pal(actor);
        if (math_random_int_below(g_sparkle_chance_l05) == 0)
            part_spawn_sparkle_drift_pal(actor);
        if (fast_vec_dist(g_pickup_first_moby->position, actor->position) < 1.5f) {
            g_collectible_spin_timer = 150;
            msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_PLATINUM_BOLT, -1);
            g_platinum_bolts[state->flag_index + (g_current_map_index << 2)] = 1;
            g_collectible_update_count++;
            MemcardSave(0, -1);
            PlayMobySound(1, 0, actor);
            DeleteMoby(actor);
        }
        return;
    case 2:
        g_weapon_wheel_slot_seven_l05[1] = 1;
        cam_blend_moby_update(actor);
        qcopy(actor->position, g_hero.motion.pos);
        qcopy(actor->rot, g_hero.motion.rot);
        if (actor->seq == 1) {
            gold_bolt_update_pal(actor);
            if (math_random_int_below(10) == 0)
                part_spawn_sparkle_drift_pal(actor);
            if (actor->anim_flags & MOBY_ANIM_ENDED) {
                if (actor->next_seq != 0)
                    anim_start_blended_pal(actor, 0, 0, 0);
                actor->in_view = 0;
                ((Fields *)actor)->uh[0x34 / 2] |= 1;
                for (i = 3; i >= 0; i--)
                    part_spawn_sparkle_drift_pal(actor);
            }
        }
        if (g_hero.anim_flags & MOBY_ANIM_ENDED)
            set_hero_animation_pal(HERO_ANIM_IDLE, 0, 25.0f);
        if (actor->seq == 0 && fast_dec_word_timer(&state->idle_frames) != 0) {
            g_collectible_spin_timer = 150;
            msg_box_show_short_text_id_pal(TEXT_GOT_A_GOLD_BOLT, -1);
            g_platinum_bolts[state->flag_index + (g_current_map_index << 2)] = 1;
            g_collectible_update_count++;
            g_cutscene_active_flag_l05 = 0;
            hero_reset_position_and_direction_pal(&g_hero.motion, g_hero.motion.rot, 0, 0);
            cam_set_mode_state(0);
            MemcardSave(0, -1);
            DeleteMoby(actor);
        }
        break;
    }
}
