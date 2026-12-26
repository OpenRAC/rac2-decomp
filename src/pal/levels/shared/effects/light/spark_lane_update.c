#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkLaneVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} SparkLaneVars;

/* func_PAL_L22_003CD550, the PAL copy of func_L22_003C9880: the same C, where the rate
 * becomes 1/50, the phase step 0.0003490659f, the 1080 window 900, and every read of the
 * clock D_001A7390 is scaled to 50 Hz.  The window test reads history[31].time after the
 * scaling (retail's load follows the division's zero check), not through a local. */
extern float g_spark_rate_min[] __attribute__((sda));
extern float g_spark_value_min[] __attribute__((sda));
extern int g_spark_color_pair[] __attribute__((sda));
extern int D_L22_001AFF18_gp[] __asm__("D_L22_001AFF18__gp") __attribute__((section(".sdata")));
extern float g_spark_angle_scale[] __attribute__((sda));
extern float g_hero_action_float_param[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));

/* The per-subtitle history src/game/gameplay/subtitle_update_state_machine.c updates (12-byte rows). */
typedef struct {
    unsigned short count, pad;
    unsigned int time, levels;
} SubtitleHistory;
extern SubtitleHistory g_subtitle_history[];

extern void moby_set_state(void *, int, int);
extern f32 math_random_float_range(f32 low, f32 high);
extern int PlayMobySound(int index, int a1, char *a2);
extern int subtitle_request_voice_line(int, int);
extern f32 FastVecDot(void *, void *);
extern void spark_emit_random_pal(char *);
extern void spark_lane_draw(u8 *);
extern void gfx_add_draw_callback_first(void (*)(u8 *), void *);
extern f32 FastAddRotations(f32, f32);
extern f32 FastSin(f32);
extern int FastTweenColor(int, int, f32);
extern f32 fast_vec_dist(void *a0, void *a1);

/* Per-frame update for moby class 2489: sets up four flickering lanes, reacts to the player being near, throws sparks and pulses its colour. (PAL: 50 Hz timings) */
void spark_lane_update_pal(Moby *obj)
{
    SparkLaneVars *vars = obj->pvars;
    int state = obj->state;
    int i;

    switch (state) {
    case 0:
        moby_set_state(obj, 1, -1);
        obj->draw_dist = 255;
        {
            float *offset, *rate, *radius;
            i = 0;
            radius = (float *)((u8 *)vars + 0x10);
            rate = (float *)((u8 *)vars + 0x30);
            offset = (float *)((u8 *)vars + 0x20);
            for (; i < 4; i++) {
                *offset++ = (float)i * 0.25f;
                *rate++ = math_random_float_range(g_spark_rate_min[0], g_spark_rate_min[1]) * 0.020000001f;
                *radius++ = math_random_float_range(g_spark_value_min[0], g_spark_value_min[1]);
            }
        }
        break;
    case 1: {
        Hero *player;
        SubtitleHistory *history;

        if (fast_vec_dist(g_hero.motion.pos, obj->position) < 3.0f)
            g_hero_action_float_param[0] = *(float *)vars;
        player = &g_hero;
        if (player->state.current == HERO_STATE_BOUNCE_JUMP && player->state_timer == state)
            PlayMobySound(0, 0, (char *)obj);
        history = g_subtitle_history;
        {
            /* unsigned int snapshot: retail tests the u16 with an andi and
             * increments the unmasked value */
            unsigned int count = history[31].count;
            if ((unsigned short)count <= 65534) {
                Hero *player2 = &g_hero;
                if (player2->state.current == HERO_STATE_BOUNCE_JUMP)
                    history[31].count = 65535;
                else if (player2->ground_moby == obj) {
                    /* each arm reads the clock itself: reorg merges the two
                     * reads into the branch's delay slot */
                    if ((unsigned short)count != 0) {
                        if (((s32)g_frame_counter[0] * 5 + 2) / 6 - history[31].time > 900 || history[31].time == 0)
                            subtitle_request_voice_line(2504, 31);
                        else if (history[31].time < ((s32)g_frame_counter[0] * 5 + 2) / 6)
                            history[31].time = ((s32)g_frame_counter[0] * 5 + 2) / 6;
                    } else {
                        history[31].count = count + 1;
                        if (history[31].time < ((s32)g_frame_counter[0] * 5 + 2) / 6)
                            history[31].time = ((s32)g_frame_counter[0] * 5 + 2) / 6;
                        history[31].levels =
                            (history[31].levels | (1 << g_current_map_index[0])) | 0x80000000;
                    }
                }
            }
        }
        if (FastVecDot(obj->rot_rows[2], g_hero.gravity_dir) < -0.6f) {
            spark_emit_random_pal((char *)obj);
            gfx_add_draw_callback_first(spark_lane_draw, obj);
        }
        break;
    }
    }
    if (obj->in_view) {
        float pulse;
        vars->unk_04 = FastAddRotations(vars->unk_04,
                                            g_spark_angle_scale[0] * 0.0003490659f);
        pulse = FastSin(vars->unk_04);
        pulse = pulse * pulse;
        pulse = pulse * pulse;
        obj->glow_color = FastTweenColor(D_L22_001AFF18_gp[0], g_spark_color_pair[1], pulse * pulse);
    }
}

