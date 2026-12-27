#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "structs/particles/simple_types.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/music.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern unsigned char *g_part_tex_flash, *g_part_tex_white_flash;

typedef struct RecordView {
    int f0;
    unsigned char pad4[6];
    short h10;
    unsigned char pad12[20];
    int f32;
} RecordView;

typedef struct RequestStoreResultSlot {
    int f0;
    unsigned char pad4[108];
} RequestStoreResultSlot;

typedef struct Globals {
    unsigned char pad0[108];
    short h108;
    short h110;
    short h112;
    unsigned char pad114[18];
    int f132;
} Globals;

extern RequestStoreResultSlot g_sound_voice_records[];

extern Globals g_music_stream_state[];




extern int color_tween(int a, int b, float f);















#define NOT_SDA __attribute__((section(".data")))

extern void STUB_printf(const char *, ...);
extern char g_str_request_result_message[];

typedef struct {
    char pad00[0x2C];
    short state;
    char pad2E[2];
    int value;
    int quarter;
} FileLoadVoiceState;
extern FileLoadVoiceState g_fileLoadVoiceState;

extern int g_current_map_index MACRO_ADDR;
extern float g_particle_ground_vector[] MACRO_ADDR;

extern unsigned char *g_fading_texture_indices;

extern unsigned char *g_color_blend_textures;

/* Stores the incoming handle into the record's first word and, for a non-negative index, into the next slot of a 112-byte-stride table, then either bumps a state short from 1 to 2 or passes three shorts and one word of a global block to a helper. */
/* Called when a loading request gets its result. It stores the result in the request and moves the request on to its next step. */
void request_store_result_and_advance(void *result, long request_addr)
{
    RecordView *request = request_addr;
    RequestStoreResultSlot *slot;
    int slot_index;

    if (request == 0)
        return;
    request->f0 = (int)result;
    slot_index = request->f32;
    if (slot_index >= 0) {
        slot = g_sound_voice_records + slot_index;
        *(int *)((char *)slot + 0x70) = (int)result;
    }
    if (result != 0) {
        if (request->h10 == 1)
            request->h10 = 2;
    } else {
        snd_play_stream_by_id(g_music_stream_state->h108, g_music_stream_state->h112, g_music_stream_state->f132, g_music_stream_state->h110);
    }
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ s16 unk_4C;
} RequestStoreResultAndAdvanceAltGlobals;

/* Called when a loading request gets its result. It stores the result and moves the request on to its next step. */
void request_store_result_and_advance_alt(s32 result, long request_addr)
{
    s32 request = request_addr;
    if (request == 0)
        return;
    *(s32 *)request = result;
    if (result != 0) {
        if (*(short *)(request + 0xA) == 1)
            *(short *)(request + 0xA) = 2;
    } else {
        RequestStoreResultAndAdvanceAltGlobals *globals = (u8 *)g_music_stream_state;
        snd_start_music_stream(globals->unk_48,
                      globals->unk_4C,
                      globals->unk_4A);
    }
}

/* Called when a request gets its result. A good result moves the request to state 4, and a zero result resets it. */
/* rac1-decomp src/game/audio/stream.c: music_transition_start_callback() */
void request_store_result_move_to_done(int stream, long arg) {
    struct MusicStreamChannel *channel = (struct MusicStreamChannel *)(int)arg;
    if (channel != 0) {
        channel->handle = stream;
        if (stream != 0) {
            short state = channel->state;
            if (state == STREAM_STARTING) {
                channel->state = STREAM_PLAYING;
                if (channel->crossfade_enabled != 0) {
                    g_music_state.crossfade_state = state; /* KEPT: CROSSFADE_BRIDGE_STARTS, which has the same number */
                }
            }
        } else {
            channel->state = STREAM_NONE;
        }
    }
}

/* Called when a request gets its result. A pending request in state 9 is moved to state 4, and a zero result resets it. */
/* rac1-decomp src/game/audio/stream.c: music_primary_replace_callback() */
void request_resume_pending_result(int stream, long arg) {
    struct MusicStreamChannel *channel = (struct MusicStreamChannel *)(int)arg;
    if (channel != 0) {
        if (stream < 0) {
            channel->handle = stream;
        }
        if (stream != 0) {
            if (channel->state == STREAM_TO_BODY) {
                channel->state = STREAM_PLAYING;
                if (channel->crossfade_enabled != 0) {
                    g_music_state.crossfade_state = CROSSFADE_BRIDGE_STARTS;
                }
            }
        } else {
            channel->state = STREAM_NONE;
        }
    }
}

/* Called when a request gets its result. A request in state 1 moves to state 8, and a zero result resets it. */
/* rac1-decomp src/game/audio/stream.c: music_primary_start_callback() */
void request_store_result_move_to_end(int stream, long arg) {
    struct MusicStreamChannel *channel = (struct MusicStreamChannel *)(int)arg;
    if (channel != 0) {
        channel->handle = stream;
        if (stream != 0) {
            if (channel->state == STREAM_STARTING) {
                channel->state = STREAM_IN_START;
            }
        } else {
            channel->state = STREAM_NONE;
        }
    }
}

/* Stores the result into a request that is still waiting. Prints an error if the request already had a result. */
/* rac1-decomp src/game/audio/stream.c: set_sound_handle_id() */
void request_store_result_once(int stream, long arg) {
    struct MusicStreamChannel *channel = (struct MusicStreamChannel *)(int)arg;
    if (channel != 0) {
        if (channel->handle != STREAM_PENDING) {
            STUB_printf(g_str_request_result_message);
        } else {
            channel->handle = stream;
            if (stream == 0) {
                channel->state = STREAM_ENDED;
            }
        }
    }
}

/* Called when a streamed file has loaded. Remembers the result and its quarter value for the file voice state. */
void music_remaining_time_callback(int value, long address)
{
    char *request = (char *)(int)address;
    int result = value;
    if (request == 0)
        return;
    *(int *)(request + 0x18) = result;
    if (*(short *)(request + 0x10) == 0)
        return;
    if (g_fileLoadVoiceState.state != 1)
        return;
    if (result == 0)
        return;
    g_fileLoadVoiceState.state = 2;
    g_fileLoadVoiceState.value = *(int *)(request + 0x18);
    g_fileLoadVoiceState.quarter = *(int *)(request + 0x18) / 4;
}

/* Clears the active flag and value of the first controller port state. */
void pad_clear_port_state(void) {
    g_pad_state.hist_idx = 0;
    g_pad_state.hist_count = 0;
}

/* Clears all the saved input values for a controller. */
void ClearPadInput(PadState *pad) {
    int i;

    pad->raw_held = 0;
    pad->held = 0;
    pad->pressed = 0;
    pad->released = 0;
    pad->no_buttons = 1;
    pad->raw_pressed = 0;
    pad->raw_released = 0;
    pad->held_unmasked = 0;
    pad->pressed_unmasked = 0;
    pad->released_unmasked = 0;
    pad->no_direction = 1;
    pad->stick_moved = 0;
    for (i = 0; i < 16; i++) {
        pad->analog[i] = 0.0f;
        pad->analog_unmasked[i] = 0.0f;
    }
}

/* Updates both controller ports. */
/* rac1-decomp src/game/render/tiefunc.c: light_ties_both_halves() */
void pad_poll_ports(void) {
    poll_pad_device_state(g_pad_state);
    poll_pad_device_state(g_pad_device_state);
}

/* Original assembly: a `j` with a trapping `addi $a1,$zero,0` in its delay slot; the compiler emits only addiu. */
/* Gets a free particle of the given kind from the particle pool. */
ASM_FUNC("asm/game", part_alloc);

ASM_FUNC("asm/game", part_alloc_from_pool);

/* Original assembly: RAC1 overlays/shared/particle_create_kill.c, func_L00_002688A8. */
/* Removes a particle and gives its slot back to the pool. */
ASM_FUNC("asm/game", part_kill);

/* Original assembly: lqc2/qmtc2/vitof VU0 ops and trapping addi; the compiler cannot emit them. */
/* Updates a particle with the vector unit, moving it by its velocity. */
ASM_FUNC("asm/game", part_update_vector);

/* Original assembly: `lw; nop; jr $v0` keeps a load-delay nop before an indirect tail jump; cc1 never emits the nop and has no indirect sibling call (MATCHING-BLOCKERS 4). */
/* Jumps to the update function for a particle kind. */
ASM_FUNC("asm/game", part_dispatch_update);

/* Original assembly: RAC1 game/render/partproc.c, func_00218A80; $ra saved at $gp+0x2DB8, $at as a working register and trapping add/addi. */
/* Updates every live particle once per frame. */
ASM_FUNC("asm/game", part_update_all);

/* Draws all the live particles. */
ASM_FUNC("asm/game", func_002B9420);

/* Original assembly: qmfc2 VU0 op and trapping add/addi; the compiler cannot emit them. */
/* Processes a batch of particles with the vector unit. */
ASM_FUNC("asm/game", part_process_batch);

/* Moves a falling particle and removes it when it sinks below its floor or leaves the map. */
void part_update_falling(Particle *particle)
{
    Particle *fields = particle;
    float *motion = (float *)&fields->data[16];
    float floor_height = motion[3];
    float step[4] __attribute__((aligned(16)));
    VecQuad pos1, pos2;
    int old_x, old_y;
    float ground_height;

    if (g_current_map_index == LEVEL_GORN) {
        if (fields->position[2] < floor_height) {
            part_kill(particle);
            return;
        }
    } else if (fields->position[2] < floor_height || fields->position[0] < 0.0f || fields->position[1] < 0.0f || fields->position[0] > 1024.0f || fields->position[1] > 1024.0f) {
        part_kill(particle);
        return;
    }
    old_x = (int)*(float *)fields->data;
    old_y = (int)*(float *)&fields->data[4];
    FastVecAdd(step, motion, g_particle_ground_vector);
    FastVecAdd((char *)fields->data, fields->data, step);
    FastVecAdd((char *)fields->position, fields->position, step);
    if (particle->timer != 2 && (old_x != (int)*(float *)fields->data || old_y != (int)*(float *)&fields->data[4])) {
        pos1 = *(VecQuad *)fields->data;
        ground_height = coll_get_heightmap_height(&pos1);
        if (ground_height >= g_particle_ground_vector[4]) {
            pos2 = *(VecQuad *)fields->data;
            floor_height = coll_get_heightmap_height(&pos2);
        } else {
            floor_height = g_particle_ground_vector[4];
        }
        if (*(float *)&fields->data[8] < floor_height) {
            part_kill(particle);
            return;
        }
    }
    motion[2] -= PER_SEC_SQ(9.8f);
    motion[3] = floor_height + g_particle_ground_vector[2];
}

/* Fades a particle in and out over its short life and steps through its texture frames. */
void part_update_fading_texture(Particle *particle)
{
    int alpha = particle->timer * ((FadingTextureData *)particle->data)->alpha / 27;
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    } else {
        particle->texture = g_fading_texture_indices[(27 - particle->timer) / 3];
    }
}

/* Does nothing. This particle kind needs no update. */
void part_update_noop_a(void) {
}

/* Changes the size of a particle over its life, slows it down, moves it and fades its colour. */
void part_update_scaling(Particle *particle)
{
    ScalingData *motion = (ScalingData *)particle->data;
    int total_life;
    int scaled_life;
    int time_left;
    float size;

    total_life = motion->life;
    time_left = particle->timer;
    scaled_life = motion->size_growth * (total_life - time_left) / total_life + motion->start_size;

    size = IntToFloat(scaled_life) * 1000.0f;
    particle->size = size;
    FastVecScale(motion->velocity, motion->velocity, 0.98f);
    FastVecAdd(particle->position, particle->position, motion->velocity);
    particle->spin = particle->spin + 1;
    size = IntToFloat(motion->life);
    particle->color = color_tween(motion->start_color, motion->end_color,
                               (float)particle->timer / size);
    if (FastDecTimer(&particle->timer) != 0)
        part_kill(particle);
}

/* Moves a particle upward, grows it and fades it out at the end of its life. */
void part_update_rising_fade(Particle *particle)
{
    GrowingFadeData *motion = (GrowingFadeData *)particle->data;

    if (fast_dec_word_timer(&motion->timer) != 0) {
        part_kill(particle);
        return;
    }
    {
        u8 *position = particle->position;

        vec_transform_or_copy(position, position);
    }
    particle->size = particle->size + motion->growth;
    if (motion->timer < 6) {
        particle->color = (particle->color & 0xFFFFFF)
            | ((unsigned int)(motion->timer * 127 / 6) << 24);
    }
}

/* Grows a particle and fades it out at the end of its life. */
void part_update_growing_fade(Particle *particle)
{
    GrowingFadeData *motion = (GrowingFadeData *)particle->data;

    if (fast_dec_word_timer(&motion->timer) != 0) {
        part_kill(particle);
        return;
    }
    particle->size = particle->size + motion->growth;
    if (motion->timer < 6)
        particle->color = (particle->color & 0xFFFFFF)
                         | ((motion->timer * 127 / 6) << 24);
}

/* blends a sub-object into a position, adds a float field, stores an interpolated value in the
   word at +4 and scales the frame count into a byte table at +2 */
/* Moves a particle, blends its colour over its life and steps through its texture frames. */
void part_update_color_blend(Particle *particle)
{
    ColorBlendData *motion = (ColorBlendData *)particle->data;
    unsigned int color;
    float total_life;

    FastVecAdd(particle->position, particle->position, motion->velocity);
    if (FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
        return;
    }
    particle->size = particle->size + motion->growth;
    total_life = IntToFloat(motion->life);
    color = FastTweenColor(motion->start_color, motion->end_color,
                      (float)particle->timer / total_life);
    particle->color = color;
    if (particle->timer < 6) {
        particle->color = (color & 0xFFFFFF) | (((int)(particle->timer * (color >> 24))) / 6 << 24);
    }
    particle->texture = g_color_blend_textures[((motion->life - particle->timer) * 10) / motion->life];
}

/* decays a float field by 0.04 with a saturating early-out that consults a helper and returns; otherwise adds 12000 to a second field, nudges a third by 0.0484 while it stays below 0.225, merges two 255-scaled byte lanes into a header word, hands a sub-object to two helpers and decrements a byte counter */
/* Fades a sparkle particle out, makes it glow brighter for a moment and slows it down. */
void part_update_sparkle(Particle *particle)
{
    SparkleData *motion = (SparkleData *)particle->data;
    float fade_left;
    int blue, alpha;
    int old_color;

    fade_left = motion->alpha + (-0.04f);
    motion->alpha = fade_left;
    if (fade_left <= 0.0f || FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
        return;
    }
    particle->size = particle->size + 12000.0f;
    if (motion->blue < 0.225f) {
        motion->blue = motion->blue + 0.0484f;
    }
    blue = FloatToInt(motion->blue * 255.0f) & 0xff;
    alpha = FloatToInt(motion->alpha * 255.0f);
    old_color = (u16)particle->color;
    particle->color = old_color | (blue << 16) | (alpha << 24);
    FastVecAdd(particle->position, particle->position, motion->velocity);
    FastVecScale(motion->velocity, motion->velocity, 0.9f);
    particle->spin = particle->spin - 1;
}

/* Creates a flashing particle near a point. It spins in a random direction and grows each frame. */
char *part_spawn_flash(char *pos, int spin, int color, float spread, float low, float high, float accel, float size)
{
    Particle *particle = part_alloc(PARTICLE_FLASH);
    FlashData *motion;
    if (particle) {
        qcopy(particle->position, pos);
        motion = (FlashData *)particle->data;
        particle->color = color;
        particle->draw_range = FloatToInt(4.0f) + 64;
        particle->blend = 0x48;
        *(float *)((char *)particle + 0xC) = size;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = g_part_tex_flash[0];
        particle->position[0] += math_random_signed_float_range(0.0f, spread);
        particle->position[1] += math_random_signed_float_range(0.0f, spread);
        particle->position[2] += math_random_signed_float_range(0.0f, spread);
        particle->timer = 10;
        motion->fades_out = 0;
        if (math_random_int_below(2))
            motion->spin = spin;
        else
            motion->spin = -spin;
        motion->color = color & 0xffffff;
        motion->growth = math_random_float_range(low, high);
        motion->rise = accel;
    }
    return particle;
}

/* Spins and grows a flash particle. It flares up, then fades out and is removed. */
void part_update_flash(Particle *particle)
{
    FlashData *motion = (FlashData *)particle->data;
    int expired;
    int alpha_byte;
    float fade_scale;

    particle->spin = particle->spin + motion->spin;
    particle->position[2] = particle->position[2] + motion->rise;
    particle->size = particle->size * motion->growth;
    if (motion->fades_out == 0) {
        expired = FastDecTimer(&particle->timer);
        if (expired != 0) {
            motion->fades_out = 1;
            particle->timer = 30;
            particle->color = motion->color | 0x7f000000;
        } else {
            fade_scale = (float)(10 - particle->timer) * 9.6f;
            alpha_byte = FloatToInt(fade_scale);
            particle->color = ((alpha_byte + 32) << 24) | motion->color;
        }
    } else {
        expired = FastDecTimer(&particle->timer);
        if (expired != 0) {
            part_kill(particle);
        } else {
            fade_scale = (float)particle->timer * PER_SEC(254);
            alpha_byte = FloatToInt(fade_scale);
            particle->color = (alpha_byte << 24) | motion->color;
        }
    }
}

/* Does nothing. This particle kind needs no update. */
void part_update_noop_b(void) {
}

/* Makes a particle pulse in brightness while it drifts, then removes it when it has faded. */
void part_update_pulsing(Particle *particle)
{
    PulseData *motion = (PulseData *)particle->data;
    float pulse;
    float negated;

    pulse = motion->alpha + motion->direction * 0.013f;
    motion->alpha = pulse;
    if (pulse <= 0.0f || FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
    } else {
        pulse = motion->alpha;
        if (0.22f <= pulse) {
            negated = motion->direction;
            negated = -negated;
            motion->direction = negated;
            motion->alpha = pulse + negated * 0.013f;
        }
        particle->size = particle->size + 8190.0f;
        particle->color = (particle->color & 0xFFFFFF) |
                 (FloatToInt(motion->alpha * 255.0f) << 24);
        motion->turn = motion->turn + 0.012f;
        if (motion->turn > 1.0f)
            motion->turn = motion->turn - 1.0f;
        particle->spin = (unsigned char)(motion->turn * 255.0f);
        particle->position[2] = particle->position[2] - 0.02f;
    }
}

/* Moves two points of a streak particle along a velocity, fades it and removes it when it is invisible. */
void part_update_streak(Particle *particle)
{
    f32 *pos_a = particle->position;
    StreakData *streak = (StreakData *)particle->data;
    f32 *pos_b = streak->end;
    f32 *velocity = streak->velocity;
    int color;

    FastVecAdd(pos_a, pos_a, velocity);
    FastVecAdd(pos_b, pos_b, velocity);
    vec_transform_or_copy(pos_a, pos_a);
    vec_transform_or_copy(pos_b, pos_b);
    color = particle->color - (FloatToInt(velocity[3]) << 24);
    particle->color = color;
    *(int *)((char *)particle + 0xC) = color;
    if (color < 0)
        part_kill(particle);
}

/* calls a three-argument helper on the sub-objects at +16 and +32, then packs ((v[6]*v[4])/v[5])<<24 into the low 24 bits of the word at +4 and conditionally calls a second helper on +48 before a final call. */
/* Moves a particle and fades its colour in step with its timer. Removes it when it is done. */
void part_update_color_ramp(Particle *particle) {
    ColorRampData *motion = (ColorRampData *)particle->data;

    FastVecAdd(particle->position, particle->position, motion->velocity);
    particle->color = (particle->color & 0x00ffffff) + ((motion->alpha * motion->timer / motion->life) << 24);
    if (fast_dec_word_timer(&motion->timer) != 0) {
        part_kill(particle);
    }
}

/* Makes a glowing particle pulse and cycle its colour while it drifts, then removes it when it has faded. */
void part_update_glow_pulse(Particle *particle)
{
    PulseData *motion = (PulseData *)particle->data;

    if (0.0f < motion->direction)
        motion->alpha = motion->alpha + motion->direction * 0.007f;
    else if (0.03f < motion->alpha)
        motion->alpha = motion->alpha + motion->direction * 0.007f;
    else {
        motion->alpha = motion->alpha + motion->direction * 0.0014000001f;
        particle->size = particle->size + 5460.0f;
    }

    /* BUG: it goes at an alpha of 0.0244 or less, so one that starts lower is gone after its first frame. */
    if (motion->alpha <= 0.0244f || FastDecTimer(&particle->timer) != 0) {
        part_kill(particle);
        return;
    }

    if (motion->alpha >= 0.12f) {
        motion->direction = -motion->direction;
        motion->alpha = motion->alpha + motion->direction * 0.007f;
    }
    particle->size = particle->size + 5460.0f;
    particle->color = (particle->color & 0xffffff) | (FloatToInt(motion->alpha * 255.0f) << 24);
    motion->turn = motion->turn + 0.002f;
    if (motion->turn > 1.0f)
        motion->turn = motion->turn - 1.0f;
    particle->spin = (char)(motion->turn * 255.0f);
    FastVecAdd(particle->position, particle->position, motion->velocity);
}

/* Makes a glow particle follow its parent object and pulse. Removes it when the parent is gone. */
void part_update_following_glow(Particle *particle)
{
    FollowingGlowData *motion;
    Moby *owner;
    float pulse;

    if (particle == 0)
        return;
    motion = (FollowingGlowData *)particle->data;
    owner = motion->owner;
    if (owner == 0 || (owner->state & 0xF0) == 0xF0) {
        part_kill(particle);
        return;
    }
    qcopy(particle->position, owner->position);
    pulse = motion->alpha + motion->alpha_step;
    motion->alpha = pulse;
    if (pulse < 0.0f) {
        part_kill(particle);
        return;
    }
    if (pulse > 0.6f) {
        motion->alpha_step = -motion->alpha_step;
        motion->alpha = pulse + motion->alpha_step;
    }
    motion->red += -0.0174f;
    if (motion->red < 0.0f)
        motion->red = 0.0f;
    motion->green += -0.01446f;
    if (motion->green < 0.0f)
        motion->green = 0.0f;
    motion->blue += -0.0015f;
    if (motion->blue < 0.0f)
        motion->blue = 0.0f;
    particle->color = gfx_pack_color_floats(motion->red, motion->green, motion->blue, motion->alpha);
    motion->turn += 0.0011f;
    if (motion->turn > 1.0f)
        motion->turn -= 1.0f;
    particle->spin = FloatToInt(motion->turn * 255.0f);
    particle->size = motion->owner->scale * 3000000.0f + 50000.0f;
}
