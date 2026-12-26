#include "common.h"
#include "pvars/giant_clank_pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
extern int g_input_block_flag __attribute__((sda));
extern int g_current_map_index __attribute__((section(".sdata")));
/* Volatile: retail keeps its store out of the branch delay slot. */
extern volatile int g_giant_clank_pad_busy __attribute__((section(".sdata")));
extern int g_pad_held_flags __attribute__((nosda));
extern SoundVoices g_sound_state;

extern u8 g_game_flag_table[];
extern char g_request_l09_queue[];

extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern void add_vectors(void *, void *, void *);
extern int math_random_int_range(int, int);
extern int FastTweenColor(int, int, float);
extern int func_001163B0(void);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, int, float);
extern void moby_set_state(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern int TryClaimNotice(int, int, int);
extern int req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern void data_set_small_value_and_refresh(int, int);
extern int game_is_either_mode_two(void);

/* Throws one dust puff at a random point around the object, then runs its state: 0 arms it,
   1 keeps its sound slot and, while the player stands on it, shows a message on levels 9 and
   18 and moves on when bit 0x10 of D_00138324 is set and D_L00_001A8FB4 is 4; 2 waits for
   func_00288AA0 on D_L09_001BFC00; 3 and 4 finish it. The frame counter at +0x96 saturates.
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
    dir = (func_001163B0() & 1) ? -n : n;
    part_spawn_ground_effect(pos, life, spin, size, tex, 2, dir, vel, 0,
                  -(math_random_float_range(g_dust_drag_min, g_dust_drag_max) * (1.0f / 3600.0f)));

    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        vars->sound = -1;
        break;
    case 1:
        sound_slot = VOICE_ROW(vars->sound);
        if ((u8 *)sound_slot->voice.moby != obj || sound_slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0, 4, obj);
        if (g_hero.ground_moby != obj || g_hero.air_frames != 0)
            break;
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            if (g_current_map_index == 9)
                TryClaimNotice(4, 0x27C6, 1);
            else if (g_current_map_index == 18)
                TryClaimNotice(4, 0x27ED, 1);
        } else if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
            TryClaimNotice(4, 0x27B4, 1);
        }
        if (!(g_pad_held_flags & 0x10) || g_input_block_flag != 4)
            break;
        if (g_current_map_index == 9 || g_current_map_index == 18)
            moby_set_state(obj, 2, -1);
        else
            moby_set_state(obj, 4, -1);
        break;
    case 2:
        if (g_current_map_index == 9) {
            if (req_push_queue(g_request_l09_queue, 100)) {
                req_launch_queued(g_request_l09_queue);
                moby_set_state(obj, 3, -1);
            }
        } else if (g_current_map_index == 18) {
            if (req_push_queue(g_request_l09_queue, 0x92)) {
                req_launch_queued(g_request_l09_queue);
                moby_set_state(obj, 3, -1);
            }
        }
        break;
    case 3:
        if (game_is_either_mode_two()) {
            g_giant_clank_pad_busy = 1;
            break;
        }
    case 4: {
        int lvl;

        g_giant_clank_pad_busy = 0;
        obj->in_view = 1;
        lvl = g_current_map_index;
        *(u16 *)((u8 *)obj + 0x34) &= ~1;
        if (lvl == 9) {
            g_game_flag_table[0x1D] = 1;
            g_game_flag_table[0x2D] = 1;
        } else if (lvl == 18) {
            g_game_flag_table[0x87] = 1;
            g_game_flag_table[0x9F] = 1;
        }
        data_set_small_value_and_refresh(vars->unk_00, 1);
        break;
    }
    case 5:
    case 6:
        break;
    }
    if (obj->state_time < 0xFFFF)
        obj->state_time += 1;
}
