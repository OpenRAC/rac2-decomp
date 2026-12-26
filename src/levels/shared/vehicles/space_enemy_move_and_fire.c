#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/flight_motion.h"

/* The fields this update uses in the object's own state and in the block moby_get_motion_data returns. */
typedef struct {
    char pad000[0x1B0];
    int target;                 /* 0x1B0: index of the object it aims at, or -1 */
    int hasCallback;            /* 0x1B4 */
    char block1B8[4];           /* 0x1B8 */
    int loopSound;              /* 0x1BC */
    int nearSound;              /* 0x1C0 */
} ObjVars;

typedef struct {
    char pad000[0x104];
    int target_in_view_cone;    /* 0x104 */
    int target_visible;         /* 0x108 */
    char pad10C[4];
    int state110;               /* 0x110 */
    char pad114[8];
    int hasTarget;              /* 0x11C */
    char *targetObject;         /* 0x120 */
} ObjCommon;


extern void moby_init_reach_and_position(char *);
extern void moby_activate_link_list(void);
extern int g_feltzin_target_mobys __attribute__((sda));
extern void moby_spawn_effect_once(char *);
extern void space_draw_tail_trails(char *);

/* Update of a space enemy. State 0 initializes it; states 1 and 2 move it, handle hits, fire at
   the target and keep its looping sound playing. State 1 also takes its target from the moby
   table and now and then plays a sound when that target is within 10 units. */
void space_enemy_move_and_fire(Moby *moby)
{
    float scratch[4] __attribute__((aligned(16)));
    float bounds[4] __attribute__((aligned(16)));
    ObjVars *pvars = moby->pvars;
    FlightMotion *motion = moby_get_motion_data(moby);
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        if (!state_get_stored_pointer_value()) return;
        moby_init_reach_and_position(moby);
        vec_clear_128(scratch);
        if (pvars->hasCallback) level_append_object(moby, moby_activate_link_list, 0, 0);
        return;
    case 1:
        moby_update_movement_state(moby);
        if (moby_process_collision_hit(moby, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, moby, 0x957);
        moby_check_player_in_view_and_range(moby, 0, 176.0f);
        if (motion->is_active == 1) {
            if (pvars->target != -1) {
                char *target;
                motion->wants_side_offset = 1;
                target = (char *)(g_feltzin_target_mobys + (pvars->target << 8));
                motion->target = target;
                if (fast_vec_dist(target + 0x10, moby->position) < 10.0f) {
                    VoicePoolRow *sound = VOICE_ROW(pvars->nearSound);
                    if (((char *)sound->voice.moby != moby || sound->voice.state == VOICE_FREE) && math_random_int_below(400) == 0)
                        pvars->nearSound = snd_play_from_class_bank(14, 0, moby, 0xFBF);
                }
            }
            if (motion->is_on_screen && motion->sees_target) moby_spawn_effect_once(moby);
            if (moby_can_take_next_step(moby)) moby_start_movement_state(moby);
            fast_dec_word_timer(pvars->block1B8);
            qcopy(bounds, moby->position);
            bounds[3] = moby->bsphere[3] * 0.0009765599970705807f;
            if (fast_bsphere_check(bounds, 100.0f) != -1) space_draw_tail_trails(moby);
        }
        break;
    case 2:
        moby_update_movement_state(moby);
        if (moby_process_collision_hit(moby, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, moby, 0x957);
        moby_check_player_in_view_and_range(moby, 0, 176.0f);
        if (motion->is_active == 1) {
            if (motion->sees_target) moby_spawn_effect_once(moby);
            if (moby_can_take_next_step(moby)) moby_start_movement_state(moby);
            fast_dec_word_timer(pvars->block1B8);
            space_draw_tail_trails(moby);
        }
        break;
    }
    {
        VoicePoolRow *sound = VOICE_ROW(pvars->loopSound);
        if ((char *)sound->voice.moby != moby || sound->voice.state == VOICE_FREE)
            pvars->loopSound = snd_play_from_class_bank(3, 6, moby, 0x957);
    }
}
