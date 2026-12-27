#include "common.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/render.h"
#include "structs/usage_stat.h"
/* infiltrator_ball_update_pal, the PAL copy of infiltrator_ball_update: the same C at 50 Hz, with the callees'
   PAL names, the frame counts and tuning values scaled by 5/6 and the per-frame steps by 6/5. */
#include "structs/voice.h"
#include "structs/moby.h"

/* Incomplete SDA arrays preserve the measured absolute accesses in this G8 unit. */
extern int g_current_game_mode_l19[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));
extern UsageStat g_subtitle_history[];
extern unsigned short g_infiltrator_ball_id NOT_SDA;
extern char g_white_fade_l19[] __attribute__((sda));
extern int g_cinematic_phase_flag_l19[] __attribute__((sda));
extern void *g_scene_switch_moby_l19[] __attribute__((sda));
extern int g_path_puzzle_step_count_l19 __attribute__((sda));
extern int g_path_puzzle_timer_max_l19 __attribute__((sda));
extern int g_path_puzzle_duration_l19 __attribute__((sda));
extern int g_path_puzzle_limit_l19 __attribute__((sda));
extern float g_ball_decay_rate __attribute__((sda));

extern void DrawPathPuzzleHud_pal(void);
extern void moby_set_flag_on(void *);
extern void path_puzzle_init_pal(void *);
extern void UpdateChoicePath(void *);
extern void path_puzzle_animate_turn_pal(void *);
extern void path_puzzle_update_glow_color_pal(void *);
extern int path_puzzle_select_node_from_stick(void *);
extern int subtitle_request_voice_line_pal(int, int);

typedef struct {
    char pad[0x40];
    unsigned char kind;
    char gap[0xF];
    short field50, field52, field54, field56;
    float field58;
    short field5c, field5e, field60, field62, field64, field66, field68, field6a;
    char tail[0x10];
    int sound;
} GrelbinState;

void infiltrator_ball_update_pal(Moby *moby)
{
    GrelbinState *puzzle;
    int i, sound, kind;

    puzzle = moby->pvars;
    if (g_current_game_mode_l19[0] != GAME_MODE_PUZZLE) {
        if (moby->state)
            moby_set_state(moby, 0, -1);
        return;
    }
    ApproachValue(g_white_fade_l19, 0.0f, 0.20000002f);
    g_cinematic_phase_flag_l19[0] = 1;
    switch (moby->state) {
    case 0:
        for (i = 0; i < 52; i++)
            snd_stop_voice(i);
        path_puzzle_init_pal(moby);
        moby->flags |= MOBY_OWN_MATRIX;
        ComputePathPuzzleTurn(moby);
        moby_set_state(moby, g_current_map_index[0] == LEVEL_JOBA ? 1 : 3, -1);
        break;
    case 1:
        if (PAL_FRAMES(g_frame_counter[0]) - g_subtitle_history[154].last_time > 900 || !g_subtitle_history[154].last_time)
            subtitle_request_voice_line_pal(0xA43, 0x9A);
        else if (g_subtitle_history[154].last_time < PAL_FRAMES(g_frame_counter[0]))
            g_subtitle_history[154].last_time = PAL_FRAMES(g_frame_counter[0]);
        moby_set_state(moby, 3, -1);
        break;
    case 2:
        if (!puzzle->field68) {
            moby_set_state(moby, 4, -1);
            break;
        }
        if (path_puzzle_select_node_from_stick(moby)) {
            puzzle->field6a = 1;
            UpdateChoicePath(moby);
            PlayMobySound(4, 0, moby);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        path_puzzle_animate_turn_pal(moby);
        if (puzzle->field56) {
            if (puzzle->field66 != -1) {
                puzzle->field52 = (unsigned short)puzzle->field66;
                puzzle->field66 = -1;
            } else {
                path_puzzle_choose_next_node(moby);
            }
            kind = puzzle->kind;
            kind ^= 255;
            if (kind == 0) {
                PlayMobySound(0, 0, moby);
            } else {
                sound = PlayMobySound(1, 0, moby);
                if (sound != -1)
                    snd_set_voice_pitch_bend(sound, FloatToInt(
                        IntToFloat(puzzle->field5e) / IntToFloat(g_path_puzzle_step_count_l19)
                        * 1024.0f) + 1024);
            }
            if (puzzle->field5e > puzzle->field60) {
                puzzle->field60 = (unsigned short)puzzle->field5e;
                puzzle->field68 = (unsigned short)puzzle->field68 + PAL_FRAMES(g_path_puzzle_limit_l19);
                if (puzzle->field68 > PAL_FRAMES(g_path_puzzle_timer_max_l19))
                    puzzle->field68 = PAL_FRAMES(g_path_puzzle_timer_max_l19);
            }
            if (puzzle->field5e == g_path_puzzle_step_count_l19) {
                PlayMobySound(5, 0, moby);
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 4:
        if (puzzle->field56) {
            if (puzzle->field5c != puzzle->field50) {
                puzzle->field52 = (unsigned short)puzzle->field5c;
                UpdateChoicePath(moby);
                PlayMobySound(2, 0, moby);
            } else {
                puzzle->field68 = PAL_FRAMES(g_path_puzzle_duration_l19);
                puzzle->field6a = 0;
                puzzle->field60 = 0;
                moby_set_state(moby, 2, -1);
            }
        } else {
            path_puzzle_animate_turn_pal(moby);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby))
            moby->state_time = 100;
        if (!moby->state_time) {
            g_infiltrator_ball_id = 65535;
            moby_set_flag_on(g_scene_switch_moby_l19[0]);
            goto destroy;
        }
        moby->state_time--;
        break;
    }
    if (g_pad_state.pressed & PAD_TRIANGLE) {
        if (moby->state == 5)
            moby_set_flag_on(g_scene_switch_moby_l19[0]);
    destroy:
        game_mode_end(0, 0);
        DeleteMoby(moby);
        return;
    }
    if (moby->state != 5 && puzzle->field6a)
        FastDecTimer(&puzzle->field68);
    if (puzzle->field6a && puzzle->field68) {
        VoicePoolRow *s = VOICE_ROW(puzzle->sound);
        if ((char *)s->voice.moby != moby || !s->voice.state)
            puzzle->sound = PlayMobySound(3, 4, moby);
    } else {
        if (puzzle->sound != -1) {
            VoicePoolRow *s = VOICE_ROW(puzzle->sound);
            if ((char *)s->voice.moby == moby && s->voice.state)
                snd_stop_voice(puzzle->sound);
        }
        puzzle->sound = -1;
    }
    path_puzzle_update_glow_color_pal(moby);
    puzzle->field58 -= g_ball_decay_rate * 0.020000001f;
    if (puzzle->field58 < -1.0f)
        puzzle->field58 += 1.0f;
    gfx_add_draw_callback_first(DrawPathPuzzleHud_pal, moby);
}
