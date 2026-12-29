#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
typedef struct {
    char pad000[0x1B0];
    int target;                  
    int hasCallback;             
    char block1B8[4];            
    int loopSound;               
    int nearSound;               
} ObjVars;
extern void moby_init_reach_and_position_pal(char *);
extern void moby_activate_link_list(void);
extern void follower_update_l05_pal(char *);
extern Moby *g_moby_pool_start_l05 __attribute__((sda));
extern void moby_spawn_effect_once_pal(char *);
extern void follower_start_wander_pal(char *);
extern void space_draw_tail_trails_pal(char *);

/* The object'vars three-state update. State 1 also aims at a target from the object table; states
   1 and 2 restart the looping sound when its slot no longer belongs to this object. */
void space_enemy_move_and_fire_pal(Moby *obj)
{
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    ObjVars *vars = obj->pvars;
    FlightMotion *common = moby_get_flight_motion(obj);
    switch (obj->state) {
    case 0:
        obj->update_dist = 255;
        if (!state_get_stored_pointer_value()) return;
        moby_init_reach_and_position_pal(obj);
        vec_clear_128(a);
        if (vars->hasCallback) space_add_enemy_kind(obj, moby_activate_link_list, 0, 0);
        return;
    case 1:
        follower_update_l05_pal(obj);
        if (moby_process_collision_hit(obj, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, obj, 0x957);
        moby_check_player_in_view_and_range(obj, 0, 176.0f);
        if (common->is_active == 1) {
            if (vars->target != -1) {
                Moby *target;
                common->wants_side_offset = 1;
                target = &g_moby_pool_start_l05[vars->target];
                common->target = target;
                if (fast_vec_dist(target->position, obj->position) < 10.0f) {
                    VoicePoolRow *sound = VOICE_ROW(vars->nearSound);
                    if (((char *)sound->voice.moby != obj || sound->voice.state == VOICE_FREE) && math_random_int_below(400) == 0)
                        vars->nearSound = snd_play_from_class_bank(14, 0, obj, 0xFBF);
                }
            }
            if (common->is_on_screen && common->sees_target) moby_spawn_effect_once_pal(obj);
            if (space_enemy_can_attack(obj)) follower_start_wander_pal(obj);
            fast_dec_word_timer(vars->block1B8);
            qcopy(b, obj->position);
            b[3] = obj->bsphere[3] * 0.00097656f;
            if (fast_bsphere_check(b, 100.0f) != -1) space_draw_tail_trails_pal(obj);
        }
        break;
    case 2:
        follower_update_l05_pal(obj);
        if (moby_process_collision_hit(obj, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, obj, 0x957);
        moby_check_player_in_view_and_range(obj, 0, 176.0f);
        if (common->is_active == 1) {
            if (common->sees_target) moby_spawn_effect_once_pal(obj);
            if (space_enemy_can_attack(obj)) follower_start_wander_pal(obj);
            fast_dec_word_timer(vars->block1B8);
            space_draw_tail_trails_pal(obj);
        }
        break;
    }
    {
        VoicePoolRow *sound = VOICE_ROW(vars->loopSound);
        if ((char *)sound->voice.moby != obj || sound->voice.state == VOICE_FREE)
            vars->loopSound = snd_play_from_class_bank(3, 6, obj, 0x957);
    }
}
