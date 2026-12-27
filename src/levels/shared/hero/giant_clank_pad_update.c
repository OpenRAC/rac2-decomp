#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "pvars/giant_clank_pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"

/* The spawn ranges of the dust puffs, read through $gp. */
extern int g_dust_life_min __attribute__((sda));
extern int g_dust_life_max __attribute__((sda));
extern float g_dust_radius_min __attribute__((sda));
extern float g_dust_radius_max __attribute__((sda));
extern float g_dust_rise_speed_min __attribute__((sda));
extern float g_dust_rise_speed_max __attribute__((sda));
extern float g_dust_drag_min __attribute__((sda));
extern float g_dust_drag_max __attribute__((sda));
extern float g_dust_spin_min __attribute__((sda));
extern float g_dust_spin_max __attribute__((sda));
extern float g_dust_size_min __attribute__((sda));
extern float g_dust_size_max __attribute__((sda));
extern int g_dust_color_start __attribute__((sda));
extern int g_dust_color_end __attribute__((sda));
extern int g_dust_count_min __attribute__((sda));
extern int g_dust_count_max __attribute__((sda));
extern float g_dust_height_offset __attribute__((sda));
extern int g_notice_owner_l00 __attribute__((sda));
extern int g_current_map_index __attribute__((section(".sdata")));
/* Volatile: retail keeps its store out of the branch delay slot. */
extern volatile int g_cinematic_phase_flag_l09 __attribute__((section(".sdata")));

extern u8 g_game_flag_table[];
extern RequestQueue g_request_queue_l09;

extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);

/* Throws one dust puff at a random point around the object, then runs its state: 0 arms it,
   1 keeps its sound slot and, while the player stands on it, shows a message on levels 9 and
   18 and moves on when bit 0x10 of g_pad_state.pressed is set and g_notice_owner_l00 is 4; 2 waits for
   req_push_queue on g_request_queue_l09; 3 and 4 finish it. The frame counter at +0x96 saturates.
   The vector clear is qzero_nc: retail clears through a register address. */
/* Update for the Giant Clank Pad (moby class 3712). It throws dust puffs while it waits and works as a pad you step on. */
void giant_clank_pad_update(Moby *obj)
{
    float pos[4];
    float vel[4];
    float tmp[4];
    GiantClankPadVars *vars = obj->pvars;
    float r;
    float spin;
    float size;
    int life;
    int tex;
    int n;
    int dir;
    VoicePoolRow *sound_slot;

    r = math_random_float_range(g_dust_radius_min, g_dust_radius_max);
    pos[0] = FastCos(math_random_angle()) * r;
    pos[1] = FastSin(math_random_angle()) * r;
    pos[2] = 0.0f;
    add_vectors(tmp, pos, obj->position);
    pos[2] -= g_dust_height_offset;
    qzero_nc(vel);
    vel[2] = math_random_float_range(g_dust_rise_speed_min, g_dust_rise_speed_max) * (1.0f / 60.0f);
    life = math_random_int_range(g_dust_life_min, g_dust_life_max);
    spin = math_random_float_range(g_dust_spin_min, g_dust_spin_max);
    size = math_random_float_range(g_dust_size_min, g_dust_size_max);
    tex = FastTweenColor(g_dust_color_start, g_dust_color_end, math_random_float_range(0.0f, 1.0f));
    n = math_random_int_range(g_dust_count_min, g_dust_count_max);
    dir = (rand() & 1) ? -n : n;
    part_spawn_ground_effect(pos, life, spin, size, tex, 2, dir, vel, -(math_random_float_range(g_dust_drag_min, g_dust_drag_max) * (1.0f / 3600.0f)), 0);

    switch (obj->state) {
    case 0:
        moby_set_state(obj, GIANT_CLANK_PAD_WAITS, -1);
        vars->sound = -1;
        break;
    case GIANT_CLANK_PAD_WAITS:
        sound_slot = VOICE_ROW(vars->sound);
        if ((u8 *)sound_slot->voice.moby != obj || sound_slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0, 4, obj);
        if (g_hero.ground_moby != obj || g_hero.air_frames != 0)
            break;
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            if (g_current_map_index == LEVEL_DOBBO)
                TryClaimNotice(4, TEXT_FIGHT_THUG_LEADER_ON_LUNAR_CITY, 1);
            else if (g_current_map_index == LEVEL_DAMOSEL)
                TryClaimNotice(4, TEXT_TO_ACTIVATE, 1);
        } else if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
            TryClaimNotice(4, TEXT_RETURN_TO_START, 1);
        }
        if (!(g_pad_state.pressed & PAD_TRIANGLE) || g_notice_owner_l00 != 4)
            break;
        if (g_current_map_index == LEVEL_DOBBO || g_current_map_index == LEVEL_DAMOSEL)
            moby_set_state(obj, GIANT_CLANK_PAD_STARTS_SCENE, -1);
        else
            moby_set_state(obj, GIANT_CLANK_PAD_IS_USED, -1);
        break;
    case GIANT_CLANK_PAD_STARTS_SCENE:
        if (g_current_map_index == LEVEL_DOBBO) {
            if (req_push_queue(&g_request_queue_l09, 100)) {
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, GIANT_CLANK_PAD_SHOWS_SCENE, -1);
            }
        } else if (g_current_map_index == LEVEL_DAMOSEL) {
            if (req_push_queue(&g_request_queue_l09, 0x92)) {
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, GIANT_CLANK_PAD_SHOWS_SCENE, -1);
            }
        }
        break;
    case GIANT_CLANK_PAD_SHOWS_SCENE:
        if (game_is_either_mode_two()) {
            g_cinematic_phase_flag_l09 = 1;
            break;
        }
    case GIANT_CLANK_PAD_IS_USED: {
        int lvl;

        g_cinematic_phase_flag_l09 = 0;
        obj->in_view = 1;
        lvl = g_current_map_index;
        *(u16 *)((u8 *)obj + 0x34) &= ~1;
        if (lvl == LEVEL_DOBBO) {
            g_game_flag_table[PROGRESS_THUG_LEADER_SEEN] = 1;
            g_game_flag_table[PROGRESS_BACK_FROM_DOBBO_ORBIT] = 1;
        } else if (lvl == LEVEL_DAMOSEL) {
            g_game_flag_table[PROGRESS_MOTHERSHIP_SEEN] = 1;
            g_game_flag_table[PROGRESS_BACK_FROM_DAMOSEL_ORBIT] = 1;
        }
        level_leave_for(vars->arena, 1);
        break;
    }
    case 5:
    case 6:
        break;
    }
    if (obj->state_time < 0xFFFF)
        obj->state_time += 1;
}
