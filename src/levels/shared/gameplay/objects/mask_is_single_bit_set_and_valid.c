#include "common.h"
#include "units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/usage_stat.h"
#include "structs/impact.h"
#include "pvars/fading_scaled.h"
#include "pvars/spark_lane.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/space_ship.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/text.h"


/* The private data of the object, as far as this file uses it. */
typedef struct AnimStartVars {
    /* 0x00 */ u8 pad_00[0x4E0];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s32 slot;
} AnimStartVars;

/* spark_lane_update: the level's pulse settings, read as {low, high} pairs.  A pair's
 * first word is a plain small-data symbol (one instruction, so it can take a call's
 * delay slot, where the assembler gives it the $gp form), its second word
 * `[1]` an offset address, which stays the absolute macro load.  The colour pair
 * at 0x001AFF18 also reads its first word through $gp outside a delay slot:
 * common.h's SDATA view, spelled out (this unit does not include common.h). */
extern float g_spark_rate_min[] __attribute__((sda));
extern float g_spark_value_min[] __attribute__((sda));
extern int g_spark_color_pair[] __attribute__((sda));
extern int D_L22_001AFF18_gp[] __asm__("D_L22_001AFF18__gp") __attribute__((section(".sdata")));
extern float g_spark_angle_scale[] __attribute__((sda));
extern float g_hero_action_float_param[] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));

extern UsageStat g_subtitle_history[];

extern void moby_set_state(void *, int, int);
extern void spark_emit_random(char *);
extern void spark_lane_draw(u8 *);

/* Family cbc1388ebe801e68 (116 B, 2 placements): arm one animation slot on a
 * resident object.  Two global guards, a "current slot" guard, then five
 * resident stores in the retail order.
 *
 * The indexed read `p + a1 * 4 + 1152` must be written as a named byte pointer
 * (`w = p + a1 * 4`) followed by the load at `w + 1152`: when the 1152 is folded
 * into the same PLUS chain, gcc canonicalises the commutative `addu` with the
 * scaled index as the first source operand, one byte away from retail.
 */

extern u8 g_music_stream_state[];

extern int list_is_key_missing(int);

/* Checks that exactly one bit is set in the given value and that the matching entry passes its test; returns 1 if so, otherwise 0. */
int mask_is_single_bit_set_and_valid(f32 maskValue) {
    union { f32 f; unsigned int u; } bits;
    int bitCount = 0;
    int i;
    int bitIndex = 0;

    bits.f = maskValue;
    for (i = 0; i < 32; i++) {
        if (bits.u & 1) {
            bitCount++;
            if (bitCount >= 2)
                return 0;
            bitIndex = i;
        }
        bits.u >>= 1;
    }
    if (bitCount == 0)
        return 0;
    if (bitCount == 1) {
        if (list_is_key_missing(bitIndex) == 0)
            return 1;
    }
    return 0;
}

/* shared native body of family cbc1388ebe801e68 */
/* Starts the animation in the given slot on an object, unless another one is already running, and sets its timer. */
void anim_start_slot(Moby *moby, int slot) {
    Moby *animState = g_music_stream_state;
    SpaceShipVars *vars = moby->pvars;
    int bit;
    if ((int)animState->pvars != 0) return;
    if ((int)animState->pclass != -1) return;
    if (slot == vars->unk_4E8) return;
    bit = 1 << slot;
    { u8 *entry = (u8 *)vars + slot * 4; *(int *)&animState->pclass = (*(int *)(entry + 0x480) & 0x3fff) + 2000; }
    animState->next = 0;
    vars->unk_4E8 = slot;
    vars->unk_4E4 = 1800;
    vars->unk_4E0 |= bit;
}


extern void anim_start_free_slot_in_range(Moby *a0, int a1, int a2);

/* Arm one animation slot in the range [a1, a2]: a random slot of the range is
 * tried first and the next one after it, wrapping around, until a free slot
 * is found; when every slot of the range is taken, the range is cleared and
 * the last slot tried is armed.
 *
 * The mask lives in the controller at +0x4E0 of the object at +0x68.
 */
void anim_start_free_slot_in_range(Moby *moby, int first, int last) {
    SpaceShipVars *ctl = moby->pvars;
    int count;
    int offset;
    int i;

    if (last < first)
        return;
    count = last - first + 1;
    offset = math_random_int_below(count);
    for (i = 0; i < count; i++) {
        int slot = first + offset;
        if (((ctl->unk_4E0 >> slot) ^ 1) & 1) {
            anim_start_slot(moby, slot);
            return;
        }
        offset = (offset + 1) % count;
    }
    i = 0;
    if (count > 0) {
        int mask = ctl->unk_4E0;
        for (; i < count; i++) {
            mask &= ~(1 << (first + i));
        }
        ctl->unk_4E0 = mask;
    }
    anim_start_slot(moby, first + offset);
}

/* A three-label switch, the third one sharing the default's body: with only two cases cc1
 * emits a comparison chain, and the third label is what makes it build the decision tree
 * (`beq` on the high case, then an `slti` guard on the range, then `bne` on the low one). */
/* Returns a float setting from the object's private data, picked by the object's class. */
f32 moby_get_class_setting_value(Moby *moby) {
    switch (moby->oclass) {
    case 0xE3A /* moby class 3642 */: return *(f32 *)(moby->pvars + 0x2C);
    case 0xE3B /* moby class 3643 */: return *(f32 *)(moby->pvars + 0x44);
    case 0xE3C /* moby class 3644 */:
    default: return *(f32 *)(moby->pvars + 0x44);
    }
}

extern void hero_restart_in_mode(int a0, int a1, void *a2);

/* Per-frame update for moby class 637: when the player is close, it starts an effect on this object. */
void proximity_effect_update(u8 *moby) {
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) return;
    if (fast_vec_dist(g_hero.motion.pos, moby + 0x10) < 4.0f) {
        hero_restart_in_mode(2, 0x56, moby);
    }
}

extern void DeleteMoby(void *);
extern int coll_sweep_from_object(void *, void *, f32, int, f32, f32, int, int, int);

/* Halves whatever the two floats say, doubles it back, rescales it by the
 * controller's rate, then hands the result to the placement call as the alpha;
 * the controller's counter also drives the byte at +0x23 (a 127/40 ramp). */
/* Per-frame update for moby class 1427: rescales the object, fades it in with a timer, places an effect on it and removes it when the timer ends. */
void fading_scaled_moby_update(u8 *moby) {
    Moby *obj = moby;
    MobyClass *sub = obj->pclass;
    FadingScaledVars *ctl = obj->pvars;
    u8 *resident;
    f32 v;
    int n;

    v = obj->scale / sub->scale * 0.5f;
    v += ctl->scroll;
    obj->scale = v + v;
    obj->scale = obj->scale * sub->scale;
    n = ctl->timer;
    if (n < 0x28) obj->alpha = n * 127 / 40;
    resident = (u8 *)&g_hero;
    coll_sweep_from_object(*(void **)(resident + 0x2290), obj->position, v, 0x30000, (f32)FloatToInt(ctl->alpha), 1.0f, 0, 1, 0);
    if (fast_dec_word_timer(&ctl->timer))
        DeleteMoby(obj);
}

/* State 0 seeds four lanes (phase offsets, random rates and values); state 1
 * reacts to the player (distance, sound, subtitle 31's history, a facing test that
 * runs spark_emit_random and registers spark_lane_draw); while visible the
 * phase advances and drives the packed colour at +0x78.  Reading the player through pointer locals
 * lets cse derive the first one from the position address the distance call
 * took (`addiu $a0,$s1,-0x80`) and rebuild the second, as retail does. */
/* Per-frame update for moby class 2489: sets up four flickering lanes, reacts to the player being near, throws sparks and pulses its colour. */
void spark_lane_update(Moby *obj)
{
    SparkLaneVars *ctl = obj->pvars;
    int state = obj->state;
    int i;

    switch (state) {
    case 0:
        moby_set_state(obj, 1, -1);
        obj->draw_dist = 255;
        {
            float *offset, *rate, *radius;
            i = 0;
            radius = (float *)ctl->radii;
            rate = (float *)ctl->rates;
            offset = (float *)ctl->offsets;
            for (; i < 4; i++) {
                *offset++ = (float)i * 0.25f;
                *rate++ = math_random_float_range(g_spark_rate_min[0], g_spark_rate_min[1]) * (1.0f / 60.0f);
                *radius++ = math_random_float_range(g_spark_value_min[0], g_spark_value_min[1]);
            }
        }
        break;
    case 1: {
        u8 *player;
        UsageStat *history;

        if (fast_vec_dist(g_hero.motion.pos, obj->position) < 3.0f)
            g_hero_action_float_param[0] = ctl->lane_speed;
        player = (u8 *)&g_hero;
        if (*(int *)(player + 0x2294) == 0x81 && *(int *)(player + 0x1B8) == state)
            PlayMobySound(0, 0, (char *)obj);
        history = g_subtitle_history;
        {
            /* unsigned int snapshot: retail tests the u16 with an andi and
             * increments the unmasked value */
            unsigned int count = history[31].count;
            if ((unsigned short)count <= 65534) {
                u8 *player2 = (u8 *)&g_hero;
                if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP)
                    history[31].count = 65535;
                else if (g_hero.ground_moby == obj) {
                    /* each arm reads the clock itself: reorg merges the two
                     * reads into the branch's delay slot */
                    if ((unsigned short)count != 0) {
                        unsigned int last = history[31].last_time;
                        if (g_frame_counter[0] - last > 1080 || last == 0)
                            subtitle_request_voice_line(2504, 31);
                        else if (last < g_frame_counter[0])
                            history[31].last_time = g_frame_counter[0];
                    } else {
                        history[31].count = count + 1;
                        if (history[31].last_time < g_frame_counter[0])
                            history[31].last_time = g_frame_counter[0];
                        history[31].level_mask =
                            (history[31].level_mask | (1 << g_current_map_index[0])) | 0x80000000;
                    }
                }
            }
        }
        if (FastVecDot(obj->rot_rows[2], g_hero.gravity_dir) < -0.6f) {
            spark_emit_random((char *)obj);
            gfx_add_draw_callback_first(spark_lane_draw, obj);
        }
        break;
    }
    }
    if (obj->in_view) {
        float f;
        ctl->phase = FastAddRotations(ctl->phase,
                                            g_spark_angle_scale[0] * DEG_PER_SEC(1));
        f = FastSin(ctl->phase);
        f = f * f;
        f = f * f;
        obj->glow_color = FastTweenColor(D_L22_001AFF18_gp[0], g_spark_color_pair[1], f * f);
    }
}

extern void *moby_get_hit(void *a0, int a1, int a2);


extern void part_spawn_masked_debris(void *a0, int a1, void *a2, float f12, float f13, float f14, float f15, unsigned char a3);

extern void DeleteMoby(void *object);

/* Blows the object up: plays a random sound, adds an effect and a burst of sparks, then removes it. */
void moby_explode(u8 *moby, int a1, int a2) {
    Moby *obj = moby;
    Impact *target;
    int soundBase;
    int soundId;
    float offset[4];

    target = moby_get_hit(moby, -1, 0);
    if (target == 0)
        return;
    if (obj->oclass == 0x1213 /* moby class 4627 */) {
        soundBase = 0xB;
        soundId = 0xF7F;
    } else {
        soundBase = 0xC;
        soundId = 0xE0B;
    }
    snd_play_from_class_bank(soundBase + math_random_int_below(3), 0, obj, soundId);
    part_spawn_explosion_with_sparks(obj, obj->position, -1, 2.0f, 13.0f);
    PlayMobySound(0, 0, obj);
    vec_scale_to_length(offset, target->push, PER_SEC(14));
    part_spawn_masked_debris(obj, 3, offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    DeleteMoby(obj);
}

extern void moby_explode(u8 *a0, int a1, int a2);

/* Runs the explosion routine for the object and makes it fully visible. */
void moby_trigger_explosion(Moby *moby) {
    int vars = (int)moby->pvars;
    moby_explode(moby, vars, vars);
    moby->update_dist = 0xFF;
}

/* sway_update_decaying is in player_slot_has_object.c: it reaches the level's scale factor
 * through $gp, which this -G0 unit cannot produce. */


extern char *SpawnExplosion(void *a0, f32 f12, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, f32 f13);

/* Starts an effect on the object with a random size between 0.8 and 1.2. */
void part_start_random_scale_effect(u8 *moby) {
    f32 scale = math_random_float_range(0.8f, 1.2f);
    SpawnExplosion(moby, scale, 0, 5, 4, 4, 4, 4, 0, 0, 0, 0, 0, 20.0f);
}
