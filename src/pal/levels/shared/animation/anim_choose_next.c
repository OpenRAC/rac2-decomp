#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "globals/music_stream_state_data.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship.h"

/* The private data of the object, as far as this file uses it. */

extern MusicStreamStateData g_music_stream_state;
extern int g_anim_choose_next_disabled __attribute__((sda));
extern int g_frame_counter_l22;
extern void anim_start_free_slot_in_range_pal(void *,int,int), anim_start_slot_pal(void *,int);

/* Chooses which animation the object should play next, based on its health, the player's state and a few level flags. (PAL: 50 Hz timings) */
void anim_choose_next_pal(Moby *obj) {
    SpaceShipVars *ctl = obj->pvars;
    float health_ratio = ctl->info.health / ctl->info.max_health;
    float seconds = g_hero.vehicle_hud_time * PER_SEC_SQ(3);
    if (g_anim_choose_next_disabled) return;
    if (g_frame_counter_l22 && !(ctl->anim_slots_used & 0x1000000)) {
        ctl->anim_slots_used |= 0x1000000;
        anim_start_free_slot_in_range_pal(obj,0,2);
    }
    if (ctl->has_new_goal && !(ctl->anim_slots_used & 0x800000))
        anim_start_slot_pal(obj,23);
    if (g_hero.vehicle_hud_time == 0)
        anim_start_free_slot_in_range_pal(obj,20,22);
    if (health_ratio < 0.25f && !(ctl->anim_slots_used & 0x80))
        anim_start_slot_pal(obj,7);
    if (health_ratio > 0.02f && seconds > 0.04f) {
        if (fast_dec_word_timer(&ctl->anim_slot_timer) && obj->in_view &&
            vec_dist_squared(obj->position, g_hero.motion.pos) < 1600.0f)
            anim_start_free_slot_in_range_pal(obj,3,6);
        if (g_hero.state.control_mode == HERO_MODE_HURT &&
            !g_hero.state_timer && math_random_int_below(2) == 0)
            anim_start_free_slot_in_range_pal(obj,8,12);
    }
    if (g_music_stream_state.mode == 3 && g_music_stream_state.time < 6000)
        snd_resume_music_stream();
}
