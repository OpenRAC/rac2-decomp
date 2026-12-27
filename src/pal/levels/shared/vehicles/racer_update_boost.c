#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "moby_classes.h"

extern int GetFirstMobyInGroup(void *out, int group, int include_inactive, int only_inactive);
extern int GetNextMobyInGroup(void *out_moby, struct Moby *moby, int include_inactive, int only_inactive);
extern void moby_trail_end(void *owner);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);
/* racer_update_boost_pal, the PAL copy of racer_update_boost: the same C, where rename part_spawn_burst_l04 becomes part_spawn_burst_l04_pal. */
#include "structs/pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RacerVars {
    /* 0x00 */ u8 pad_00[0x254];
    /* 0x254 */ s32 group_254;
    /* 0x258 */ u8 pad_258[0x4];
    /* 0x25C */ s32 group_25C;
    /* 0x260 */ u8 pad_260[0x18];
    /* 0x278 */ s32 timer_278;
    /* 0x27C */ f32 unk_27C;
    /* 0x280 */ u8 pad_280[0xC];
    /* 0x28C */ f32 view_angle;
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ u8 pad_2A0[0x98];
    /* 0x338 */ s32 timer_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 pad_340[0x184];
    /* 0x4C4 */ void *unk_4C4;
    /* 0x4C8 */ u8 pad_4C8[0x178];
    /* 0x640 */ s32 unk_640;
    /* 0x644 */ u8 pad_644[0xC];
    /* 0x650 */ s32 unk_650;
    /* 0x654 */ u8 pad_654[0xC0];
    /* 0x714 */ s32 sound;
} RacerVars;

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern void racer_release_sound_handles(int, unsigned char *);
/* Integer and float arguments keep their order within each EE register bank. */
extern int g_level_frame_count_l04[] __attribute__((sda));
extern float g_fov_tangent_l04;
extern void moby_trail_add_copy(void *, float, int, int);
extern void UpdateViewContext(void);
extern void set_identity_matrix(void *);
/* Frozen Batch A A04-table-select-76; acknowledged claim 8c4d82cfbf43e138ed35e757fdaeee3e7c4651fa684549ba9d5e8ac22c56d111. */
typedef unsigned char BatchA_A04_u8;

typedef unsigned int BatchA_A04_u32;

/* Steps the record's phase at +0x1FC down by 0.1 (wrapping up by 8 once it reaches -8) and
   draws the effect with it. */
void bike_animate_boost_flame_streak(void *arg0);

extern void bike_animate_boost_flame_streak(void *);
/* A04-table-select-76 freshly exact-verified under family reservation */
BatchA_A04_u32 race_get_course_win_count(BatchA_A04_u8 *a0);

/* A04-table-select family, incrementing form: bumps the state-selected byte */
/* shared native body of family A04-table-select: reads the state-selected byte */
/* A04-table-select family, incrementing form (second slot pair) */

/* Sweeps the 0x800 packed 64-byte records, redrawing the four live kinds */
extern Moby *g_moby_pool_start_l04 __attribute__((sda));

/* Retail reaches its record base off $gp (a small-data symbol), and the three
   state words at 0x48 of the record and of the indexed record. */
/* race_set_state_flag_b reaches its global off $gp, so its body lives in
   race_set_state_flags_a.c. */

/* race_set_state_flags_c reaches one of its globals absolutely and another off $gp,
   so its body lives in race_set_state_flags_a.c. */

/* UpdateRaceSelectionMenu reaches its small globals off $gp, so its body lives in
   update_race_selection_menu.c. */

/* The EE assigns the point, parameter and mode to a0-a2, and the two
 * float arguments to f12-f13, independently of their C interleaving. */
void part_spawn_burst_l04_pal(VecQuad *position, VecQuad *direction, int count, int mode);

extern void racer_emit_exhaust_particles();

/* The five floats come first and the two ints last: the floats then go to
   f12-f16 and the ints to a1 and a2, and the int argument is set up after
   the float ones, as the retail code has it. */
/* The emitter table the object points at: the slot id at 0x644, then the
   four rows of four heights from 0x660 on. */
/* Walks the four rows of the emitter table: every row's height is lowered by
   the shared floor, the three threshold vectors are nudged by the row's share
   and handed to the particle scheduler, and a row that sinks too far is lifted
   back to the floor. */
void racer_emit_exhaust_particles(char *a0);

/* Releases the callback records this moby still holds: every handle slot that is set
   names a record of the callback table, and the one that belongs to this moby is
   handed to the release helper. Each slot is cleared afterwards. */
void racer_release_sound_handles(int a0, BatchA_A04_u8 *a1);

/* Inlining puts the literal rate straight into $f12, so each call loads it again. */
static inline void CallL00_00322AC0(void *state, float rate, int level, int slot)
{
    moby_trail_add_copy(state, rate, level, slot);
}

/* Updates the racer boost each frame: collects nearby boost pickups, charges the boost, and keeps the boost flame, sound and camera zoom going (PAL). */
void racer_update_boost_pal(Moby *moby)
{
    float delta[4], rotation[16];
    Moby *pickup_moby;
    Moby *boost_moby;
    int red, green, blue;
    int period = 42;
    int alpha = 128;
    RacerVars *vars = moby->pvars;
    unsigned char *state;
    int *data;
    float wave, active, angle, sine, radius;
    unsigned int color;
    angle = IntToFloat(period);
    red = g_level_frame_count_l04[0] % period;
    {
        float phase = (float)red;
        wave = FastSin(((phase / angle) * 2.0f) * PI + -PI);
    }
    red = FloatToInt(wave * 48.0f) + 104;
    green = FloatToInt(wave * 64.0f) + 208;
    blue = FloatToInt(wave * 24.0f) + 60;
    if (green > 255) green = 255;
    if (vars->timer_278) {
        ApproachValue(&vars->unk_27C, 0.20000002f, 0.008f);
        ApproachValue(&vars->view_angle, 97.0f, 0.96631575f);
        if (vars->timer_278) fast_dec_word_timer(&vars->timer_278);
        moby_trail_update((unsigned char *)vars + 0x4e0, 1);
        state = (unsigned char *)vars + 0x4e0;
    } else {
        if ((moby->state == 3 || (g_pad_state.held & (PAD_R2 | PAD_R1))) && vars->timer_338 < 25 && vars->unk_33C > 0) {
            vars->timer_338 = 200;
            --vars->unk_33C;
            if (moby->state != 3) snd_play_from_class_bank(0, 0, moby, 0x474);
            if (!snd_is_voice_playing_for_owner(moby, vars->sound)) {
                if (moby->state != 3) vars->sound = PlayMobySound(15, 4, moby);
                else {
                    vars->sound = PlayMobySound(24, 5, moby);
                    snd_set_slot_field(vars->sound, 0x400);
                }
            }
            if (vars->unk_4C4) {
                Moby *child = vars->unk_4C4;
                unsigned char *childState = child->pvars;
                if (vars->unk_27C <= PAL_SPEED(PER_SEC(1))) *(int *)(childState + 0x1c0) = 0;
            }
            if (!vars->unk_640) {
                moby_trail_start(moby, (unsigned char *)vars + 0x4e0);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 64, 1);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 48, 2);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 32, 3);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 16, 4);
                vars->unk_640 = 1;
            }
        }
        state = (unsigned char *)vars + 0x4e0;
        if (fast_dec_word_timer(&vars->timer_338)) {
            active = 0.0f;
            moby_trail_end(state);
            vars->unk_640 = 0;
        } else {
            active = 1.0f;
            moby_trail_update(state, 1);
        }
        ApproachValue(&vars->unk_27C, active * 0.120000005f, 0.002f);
        if (vars->unk_27C < 0.0f) vars->unk_27C = 0.0f;
        if (active > 0.5f) ApproachValue(&vars->view_angle, 97.0f, 0.96631575f);
        else ApproachValue(&vars->view_angle, 80.0f, 0.2439867f);
    }
    if (moby->state != 3) {
        float viewAngle = vars->view_angle;
        viewAngle *= DEG_PER_SEC(30);
        sine = FastSin(viewAngle);
        sine /= FastCos(viewAngle);
        g_fov_tangent_l04 = sine;
        UpdateViewContext();
    }
    if (vars->group_25C != -1) {
        GetFirstMobyInGroup(&pickup_moby, vars->group_25C, 0, 0);
        if (pickup_moby) do {
            if (pickup_moby->oclass == MOBY_CLASS_ROTATING_EFFECT) {
                data = pickup_moby->pvars;
                FastVecSub(delta, pickup_moby->position, moby->position);
                if (*data == 0 && vars->unk_33C < 3 && vector_length_sq(delta) < 1.0f) {
                    ++vars->unk_33C;
                    if (moby->state != 3) snd_play_from_class_bank(0, 0, moby, 0xa99);
                    part_spawn_burst_l04_pal((VecQuad *)pickup_moby->position, (VecQuad *)vars->unk_290, 8, 0);
                    *data = 250;
                }
            }
            GetNextMobyInGroup(&pickup_moby, pickup_moby, 0, 0);
        } while (pickup_moby);
    }
    if (vars->group_254 != -1) {
        GetFirstMobyInGroup(&boost_moby, vars->group_254, 0, 0);
        if (boost_moby) {
            /* One four-term OR would be rebalanced by fold, so the terms join in steps. */
            unsigned int high = (alpha << 24) | (blue << 16);
            high |= green << 8;
            color = high | red;
            do {
                if (boost_moby->oclass == MOBY_CLASS_HOVERBOARD_BOOST_PAD) radius = 1.25f;
                else if (boost_moby->oclass == MOBY_CLASS_CHILD_MOBY_STREAM) radius = 3.75f;
                else goto next;
                boost_moby->flags |= MOBY_GLOWS;
                boost_moby->glow_color = color;
                if (!fast_dec_byte_timer(&boost_moby->command)) goto next;
                FastVecSub(delta, boost_moby->position, g_hero.motion.pos);
                if (FastVecDot(delta, delta) > 20.0f) goto next;
                set_identity_matrix(rotation);
                matrix_from_basis_rows(rotation, boost_moby->rot_rows);
                transform_vector(delta, delta, rotation);
                if (!(math_fabs(delta[0]) < 2.8f) || !(math_fabs(delta[1]) < radius) || !(math_fabs(delta[2]) < 1.5f)) goto next;
                data = boost_moby->pvars;
                vars->timer_278 += *data;
                if (!snd_is_voice_playing_for_owner(moby, vars->sound)) {
                    if (moby->state != 3) vars->sound = PlayMobySound(15, 4, moby);
                    else {
                        vars->sound = PlayMobySound(24, 5, moby);
                        snd_set_slot_field(vars->sound, 0x400);
                    }
                }
                if (moby->state != 3) PlayMobySound(12, 0, moby);
                vars->unk_650 = *data;
                boost_moby->command = 50;
                if (vars->unk_4C4) {
                    Moby *child = vars->unk_4C4;
                    unsigned char *childState = child->pvars;
                    if (vars->unk_27C <= PAL_SPEED(PER_SEC(1))) *(int *)(childState + 0x1c0) = 0;
                }
                if (!vars->unk_640) {
                    moby_trail_start(moby, (unsigned char *)vars + 0x4e0);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 64, 1);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 48, 2);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 32, 3);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 16, 4);
                    vars->unk_640 = 1;
                }
next:
                GetNextMobyInGroup(&boost_moby, boost_moby, 0, 0);
            } while (boost_moby);
        }
    }
}
