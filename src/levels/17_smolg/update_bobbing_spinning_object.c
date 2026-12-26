#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "pvars/bobbing_spinning_object.h"

/* The instance data of the bobbing object. */
typedef struct {
    float bobPhase;             /* 0x00 */
    float bobOffset;            /* 0x04 */
    float swayPhase;            /* 0x08 */
    float tiltPhase;            /* 0x0C */
    float rise;                 /* 0x10: height of the upper rest above the lower one */
    int state;                  /* 0x14 */
    int timer;                  /* 0x18 */
    float baseZ;                /* 0x1C */
    float minRise;              /* 0x20 */
    float maxRise;              /* 0x24 */
    float minWait;              /* 0x28: seconds */
    float maxWait;              /* 0x2C */
    float riseTime;             /* 0x30 */
    float fallTime;             /* 0x34 */
    float spinSpeed;            /* 0x38: radians per frame */
    int sound;                  /* 0x3C */
    int stopped;                /* 0x40 */
} BobberVars;


/* The frame counter is an incomplete array: it keeps its absolute address
   load, while the complete tuning scalars use GP addressing. The -g profile
   keeps retail's div.s hazards. */
extern int g_flash_frame_counter[] __attribute__((sda));
extern float g_motion_bob_period __attribute__((sda));
extern float g_motion_bob_amplitude __attribute__((sda));
extern float g_motion_sway_amplitude __attribute__((sda));
extern float g_motion_sway_period __attribute__((sda));
extern float g_motion_tilt_period __attribute__((sda));
extern char g_effect_color_params[] MACRO_ADDR;

extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);

/* Rests at a low and a high height in turn, easing each move along a cosine,
   while bobbing, swaying and spinning; plays its sound while the hero is near
   and is destroyed when hit. */
void UpdateBobbingSpinningObject(Moby *moby)
{
    BobbingSpinningObjectVars *vars = moby->pvars;
    float spin;
    float ratio;
    int color;
    int flash;

    /* Flash bright for 15 frames of every 60, phased by the instance id. */
    flash = (g_flash_frame_counter[0] + moby->uid) % 60 < 15;
    color = flash ? 0x80FFFFFF : 0x80404040;
    moby->glow_color = color;
    if (vars->stopped == 1)
        return;

    switch (vars->unk_14) {
    case 0:
        /* First update: pick the rise, the spin and a random point in the cycle. */
        vars->base_z = moby->position[2];
        vars->rise = math_random_float_range(vars->min_rise, vars->max_rise);
        spin = math_random_float_range(PER_SEC(DEG(15)), PER_SEC(DEG(45)));
        if (math_random_int_below(2))
            spin = -spin;
        vars->spin_speed = spin;
        vars->sound = -1;
        if (math_random_int_below(2)) {
            moby->position[2] += vars->rise;
            vars->unk_14 = 3;
        } else {
            vars->unk_14 = 1;
        }
        vars->unk_18 = math_random_int_range(FloatToInt(vars->min_wait * 60.0f),
                                    FloatToInt(vars->max_wait * 60.0f));
        vars->unk_18 = math_random_int_range(0, vars->unk_18);
        break;

    case 1:
        /* Resting low. */
        if (fast_dec_word_timer(&vars->unk_18)) {
            vars->unk_18 = FloatToInt(vars->rise_time * 60.0f);
            vars->unk_14 = 2;
        }
        moby->position[2] = vars->base_z;
        break;

    case 2:
        /* Rising. */
        if (fast_dec_word_timer(&vars->unk_18)) {
            moby->position[2] = vars->base_z + vars->rise;
            vars->unk_14 = 3;
            vars->unk_18 = math_random_int_range(FloatToInt(vars->min_wait * 60.0f),
                                        FloatToInt(vars->max_wait * 60.0f));
        } else {
            ratio = IntToFloat(vars->unk_18) / (vars->rise_time * 60.0f);
            moby->position[2] = vars->base_z +
                vars->rise * (FastCos(ratio * DEG(180)) * 0.5f) +
                vars->rise * 0.5f;
        }
        break;

    case 3:
        /* Resting high. */
        if (fast_dec_word_timer(&vars->unk_18)) {
            vars->unk_18 = FloatToInt(vars->fall_time * 60.0f);
            vars->unk_14 = 4;
        }
        moby->position[2] = vars->base_z + vars->rise;
        break;

    case 4:
        /* Falling. */
        if (fast_dec_word_timer(&vars->unk_18)) {
            moby->position[2] = vars->base_z;
            vars->unk_14 = 1;
            vars->unk_18 = math_random_int_range(FloatToInt(vars->min_wait * 60.0f),
                                        FloatToInt(vars->max_wait * 60.0f));
        } else {
            ratio = IntToFloat(vars->unk_18) / (vars->fall_time * 60.0f);
            moby->position[2] = vars->base_z +
                vars->rise * (FastCos((1.0f - ratio) * DEG(180)) * 0.5f) +
                vars->rise * 0.5f;
        }
        break;
    }

    /* The periods are in seconds: 0.00029088825 is one degree per second, in radians per frame. */
    moby_bob(moby, &vars->phase, &vars->bob_offset, g_motion_bob_amplitude,
                  360.0f / g_motion_bob_period * DEG_PER_SEC(1), moby->position[2]);
    moby_wobble(moby, &vars->sway_phase, &vars->tilt_phase, g_motion_sway_amplitude,
                  360.0f / g_motion_sway_period * DEG_PER_SEC(1),
                  360.0f / g_motion_tilt_period * DEG_PER_SEC(1));
    moby->rot[2] = FastAddRotations(moby->rot[2], vars->spin_speed);

    if (vec_distance_xy(moby->position, g_hero.motion.pos) < 80.0f) {
        VoicePoolRow *voice = VOICE_ROW(vars->sound);
        if (voice->voice.moby != moby || !voice->voice.state)
            vars->sound = PlayMobySound(0, 4, moby);
    } else {
        int sound = vars->sound;
        if (sound != -1) {
            VoicePoolRow *voice = VOICE_ROW(sound);
            if (voice->voice.moby == moby && voice->voice.state)
                snd_stop_voice(sound);
        }
        vars->sound = -1;
    }

    if (moby_get_hit(moby, 0x4010000, 0)) {
        SpawnExplosion(moby->position, 10.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
        part_spawn_masked_debris(moby, 127, g_effect_color_params, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        part_spawn_scaled_bolts(moby, 9, 0);
        DeleteMoby(moby);
    } else {
        moby->hit_slot = 255;
    }
}
