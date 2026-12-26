#include "include_asm.h"
#include "common.h"
#include "structs/vector.h"
#include "structs/pad.h"

extern char *part_alloc(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int);
extern int gfx_pack_color_floats(float, float, float, float);
extern unsigned char *g_part_tex_flash, *g_part_tex_white_flash;
extern void part_kill(char *);
extern void FastVecAdd(char *, char *, char *);

#ifndef RAC2_T_REC_F4EC78016
#define RAC2_T_REC_F4EC78016
typedef struct RecordView {
    int f0;
    unsigned char pad4[6];
    short h10;
    unsigned char pad12[20];
    int f32;
} RecordView;
#endif

#ifndef RAC2_T_SLOT_F4EC78016
#define RAC2_T_SLOT_F4EC78016
typedef struct Slot {
    int f0;
    unsigned char pad4[108];
} Slot;
#endif

#ifndef RAC2_T_GLOBALS_F4EC78016
#define RAC2_T_GLOBALS_F4EC78016
typedef struct Globals {
    unsigned char pad0[108];
    short h108;
    short h110;
    short h112;
    unsigned char pad114[18];
    int f132;
} Globals;
#endif

extern Slot g_sound_voice_records[];

extern Globals g_music_stream_state[];

extern void snd_play_stream_by_id(int a, int b, int c, int d);

extern float Fe617c30b_FUN_00283CE0(int a);

extern void Fe617c30b_FUN_00282D30(char *p, char *q, float f);

extern void Fe617c30b_FUN_00282CC0(char *p, char *q, char *r);

extern int Fe617c30b_FUN_002A9568(int a, int b, float f);

extern int Fe617c30b_FUN_00282978(char *p);

extern void Fe617c30b_FUN_002B9180(char *p);

extern int Fb77d67f1_FUN_00282948(char *p);

extern void Fb77d67f1_FUN_002B9180(char *p);

extern int func_00282978_4(char *p);

extern void func_002B9180_8(char *p);

extern int func_00283CF0_4(float f);

extern void func_00282CC0_14(char *a, char *b, char *c);

extern void func_00282D30_14(char *a, char *b, float f);

extern int Fd1c348f5_FUN_00282978(char *p);

extern int Fd1c348f5_FUN_00283CF0(float v);

extern void Fd1c348f5_FUN_002B9180(char *p);

extern int F3c007b59_FUN_00282978(void *p);

extern void F3c007b59_FUN_002B9180(void *p);

extern unsigned int F3c007b59_FUN_00283CF0(float x);

#ifndef RAC2_T_OBJ_F3C007B59
#define RAC2_T_OBJ_F3C007B59
typedef struct {
    unsigned char pad0[4];
    unsigned int w04;
    unsigned char c08;
    unsigned char c09;
    unsigned char c10;
    unsigned char c11;
    float f12;
    unsigned char pad16[8];
    float f24;
    unsigned char pad28[4];
    float f36;
    float f40;
    float f44;
} OBJ;
#endif

extern void func_00282CC0_8(void *, void *, void *);

extern s32 fast_dec_word_timer(void *);

extern void func_002B9180_4(void *);

extern int Fc10c1216_FUN_00282978(char *);

extern void Fc10c1216_FUN_002B9180(char *);

extern int Fc10c1216_FUN_00283CF0(float);

extern void Fc10c1216_FUN_00282CC0(char *, char *, char *);

extern void snd_start_music_stream(s32, s32, s32);

extern short g_request_prev_state;

#define NOT_SDA __attribute__((section(".data")))

extern short r1_D_001517F0 NOT_SDA;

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

typedef struct {
    char reserved[0x18E];
    short active;
    int value;
} State;

extern PadState g_pad_state;


extern float coll_get_heightmap_height(VecQuad *pos);
extern int g_current_map_index MACRO_ADDR;
extern float g_particle_ground_vector[] MACRO_ADDR;

extern unsigned char *g_fading_texture_indices;

extern void vec_transform_or_copy(char *, char *);

/* func_002BB838 uses the profile in 002BB838-qcopy.c. */

extern int FastTweenColor(int, int, float);
extern unsigned char *g_color_blend_textures;


/* Stores the incoming handle into the record's first word and, for a non-negative index, into the next slot of a 112-byte-stride table, then either bumps a state short from 1 to 2 or passes three shorts and one word of a global block to a helper. */
/* Called when a loading request gets its result. It stores the result in the request and moves the request on to its next step. */
void request_store_result_and_advance(void *result, long request_addr)
{
    RecordView *request = (RecordView *)request_addr;
    Slot *slot;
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

/* Called when a loading request gets its result. It stores the result and moves the request on to its next step. */
void request_store_result_and_advance_alt(s32 result, long request_addr)
{
    s32 request = (s32)request_addr;
    if (request == 0)
        return;
    *(s32 *)request = result;
    if (result != 0) {
        if (*(short *)(request + 0xA) == 1)
            *(short *)(request + 0xA) = 2;
    } else {
        u8 *globals = (u8 *)g_music_stream_state;
        snd_start_music_stream(*(short *)(globals + 0x48),
                      *(short *)(globals + 0x4C),
                      *(short *)(globals + 0x4A));
    }
}

/* Called when a request gets its result. A good result moves the request to state 4, and a zero result resets it. */
void request_store_result_move_to_done(int result, long request_addr)
{
    short *request = (short *)(int)request_addr;
    short old_state;
    if (request != 0) {
        *(int *)request = result;
        if (result != 0) {
            old_state = request[5];
            if (old_state == 1) {
                request[5] = 4;
                if (request[8] != 0) g_request_prev_state = old_state;
            }
        } else {
            request[5] = 0;
        }
    }
}

/* rac1-decomp src/game/stream.c: func_00217970 */
/* Called when a request gets its result. A pending request in state 9 is moved to state 4, and a zero result resets it. */
void request_resume_pending_result(int result, long request_addr) {
    short *request = (short *)(int)request_addr;
    if (request != 0) {
        if (result < 0) {
            *(int *)request = result;
        }
        if (result != 0) {
            if (request[5] == 9) {
                request[5] = 4;
                if (request[8] != 0) {
                    r1_D_001517F0 = 1;
                }
            }
        } else {
            request[5] = 0;
        }
    }
}

/* Called when a request gets its result. A request in state 1 moves to state 8, and a zero result resets it. */
void request_store_result_move_to_end(int result, long request_addr) {
    short *request = (short *)(int)request_addr;

    if (request != 0) {
        *(int *)request = result;
        if (result != 0) {
            if (request[5] == 1) {
                request[5] = 8;
            }
        } else {
            request[5] = 0;
        }
    }
}

/* Stores the result into a request that is still waiting. Prints an error if the request already had a result. */
void request_store_result_once(int value, long address)
{
    char *request = (char *)(int)address;
    if (request == 0)
        return;
    if (*(unsigned int *)request != 0xFFFFFFFFU) {
        STUB_printf(g_str_request_result_message);
        return;
    }
    *(int *)request = value;
    if (value == 0)
        *(short *)(request + 0xA) = 7;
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
    {
        FileLoadVoiceState *voice = &g_fileLoadVoiceState;
        if (voice->state != 1)
            return;
        if (result == 0)
            return;
        voice->state = 2;
        voice->value = *(int *)(request + 0x18);
        voice->quarter = *(int *)(request + 0x18) / 4;
    }
}

/* func_002B8108 is in 002B7E28-g8.c. */

/* Clears the active flag and value of the first controller port state. */
void pad_clear_port_state(void) {
    g_pad_state.hist_idx = 0;
    g_pad_state.hist_count = 0;
}

/* func_002B85F8 is in 002B7E28-g8.c. */

/* Clears all the saved input values for a controller. */
void ClearPadInput(u8 *pad) {
 s32 *slots=(s32 *)(pad+0x140);s32 remaining=15;
 *(s32 *)(pad+0x1b0)=0;*(volatile s32 *)(pad+0x1d4)=1;
 *(volatile s32 *)(pad+0x1a0)=0;*(volatile s32 *)(pad+0x1a4)=0;*(volatile s32 *)(pad+0x1a8)=0;
 *(volatile s32 *)(pad+0x1d0)=1;*(volatile s32 *)(pad+0x1b4)=0;*(volatile s32 *)(pad+0x1b8)=0;
 *(volatile s32 *)(pad+0x1c0)=0;*(volatile s32 *)(pad+0x1c4)=0;*(volatile s32 *)(pad+0x1c8)=0;*(volatile s32 *)(pad+0x1d8)=0;
 do { slots[-16]=0;remaining--;slots[0]=0;slots++; }while(remaining>=0);
}


/* Updates both controller ports. */
void pad_poll_ports(void) {
    extern void poll_pad_device_state(void *);
    extern State g_pad_device_state;
    poll_pad_device_state((State *)&g_pad_state);
    poll_pad_device_state(&g_pad_device_state);
}

/* Original assembly: a `j` with a trapping `addi $a1,$zero,0` in its delay slot; the compiler emits only addiu. */
/* Gets a free particle of the given kind from the particle pool. */
ASM_FUNC("asm/game", func_002B9030);

ASM_FUNC("asm/game", func_002B9038);

/* Original assembly: RAC1 overlays/shared/particle_create_kill.c, func_L00_002688A8. */
/* Removes a particle and gives its slot back to the pool. */
ASM_FUNC("asm/game", func_002B9180);

/* Original assembly: lqc2/qmtc2/vitof VU0 ops and trapping addi; the compiler cannot emit them. */
/* Updates a particle with the vector unit, moving it by its velocity. */
ASM_FUNC("asm/game", func_002B9288);

/* Original assembly: `lw; nop; jr $v0` keeps a load-delay nop before an indirect tail jump; cc1 never emits the nop and has no indirect sibling call (MATCHING-BLOCKERS 4). */
/* Jumps to the update function for a particle kind. */
ASM_FUNC("asm/game", func_002B9380);

/* Original assembly: RAC1 game/render/partproc.c, func_00218A80; $ra saved at $gp+0x2DB8, $at as a working register and trapping add/addi. */
/* Updates every live particle once per frame. */
ASM_FUNC("asm/game", func_002B9390);

/* Draws all the live particles. */
ASM_FUNC("asm/game", func_002B9420);

/* Original assembly: qmfc2 VU0 op and trapping add/addi; the compiler cannot emit them. */
/* Processes a batch of particles with the vector unit. */
ASM_FUNC("asm/game", func_002BA048);

/* Moves a falling particle and removes it when it sinks below its floor or leaves the map. */
void part_update_falling(char *particle)
{
    float *fields = (float *)particle;
    float *motion = fields + 0xC;
    float floor_height = motion[3];
    float step[4] __attribute__((aligned(16)));
    VecQuad pos1, pos2;
    int old_x, old_y;
    float ground_height;

    if (g_current_map_index == 15) {
        if (fields[6] < floor_height) {
            part_kill(particle);
            return;
        }
    } else if (fields[6] < floor_height || fields[4] < 0.0f || fields[5] < 0.0f || fields[4] > 1024.0f || fields[5] > 1024.0f) {
        part_kill(particle);
        return;
    }
    old_x = (int)fields[8];
    old_y = (int)fields[9];
    FastVecAdd((char *)step, (char *)motion, (char *)g_particle_ground_vector);
    FastVecAdd((char *)(fields + 8), (char *)(fields + 8), (char *)step);
    FastVecAdd((char *)(fields + 4), (char *)(fields + 4), (char *)step);
    if (*(short *)(particle + 0xA) != 2 && (old_x != (int)fields[8] || old_y != (int)fields[9])) {
        pos1 = *(VecQuad *)(fields + 8);
        ground_height = coll_get_heightmap_height(&pos1);
        if (ground_height >= g_particle_ground_vector[4]) {
            pos2 = *(VecQuad *)(fields + 8);
            floor_height = coll_get_heightmap_height(&pos2);
        } else {
            floor_height = g_particle_ground_vector[4];
        }
        if (fields[10] < floor_height) {
            part_kill(particle);
            return;
        }
    }
    motion[2] -= 0.0027222223f;
    motion[3] = floor_height + g_particle_ground_vector[2];
}

/* Fades a particle in and out over its short life and steps through its texture frames. */
void part_update_fading_texture(char *particle)
{
    int alpha = *(short *)(particle + 0xA) * *(int *)(particle + 0x20) / 27;
    *(unsigned int *)(particle + 4) = (*(unsigned int *)(particle + 4) & 0xFFFFFFu) | (alpha << 24);
    if (func_00282978_4(particle + 0xA)) {
        func_002B9180_8(particle);
    } else {
        particle[2] = g_fading_texture_indices[(27 - *(short *)(particle + 0xA)) / 3];
    }
}

/* func_002BABE8 is in 002B7E28-g8.c (its global read uses the retail's one-register
   `lui`/`lw` pair, which only a -G8 unit emits). */

/* Does nothing. This particle kind needs no update. */
void part_update_noop_a(void) {
}

/* func_002BAE50 is matched in its own unit, src/game/particles/part_spawn_scaling.c (default flags). */

/* Changes the size of a particle over its life, slows it down, moves it and fades its colour. */
void part_update_scaling(char *particle)
{
    char *motion = particle + 32;
    int total_life;
    int scaled_life;
    int time_left;
    float size;

    total_life = *(int *)(motion + 0x1C);
    time_left = *(short *)(particle + 0xA);
    scaled_life = *(short *)(motion + 0x18) * (total_life - time_left) / total_life + *(short *)(motion + 0x1A);

    size = Fe617c30b_FUN_00283CE0(scaled_life) * 1000.0f;
    *(float *)(particle + 0xC) = size;
    Fe617c30b_FUN_00282D30(motion, motion, 9.8000001907348632812500e-01f);
    Fe617c30b_FUN_00282CC0(particle + 16, particle + 16, motion);
    *(unsigned char *)(particle + 8) = *(unsigned char *)(particle + 8) + 1;
    size = Fe617c30b_FUN_00283CE0(*(int *)(motion + 0x1C));
    *(int *)(particle + 4) = Fe617c30b_FUN_002A9568(*(int *)(motion + 0x14), *(int *)(motion + 0x10),
                               (float)*(short *)(particle + 0xA) / size);
    if (Fe617c30b_FUN_00282978(particle + 10) != 0)
        Fe617c30b_FUN_002B9180(particle);
}

/* Moves a particle upward, grows it and fades it out at the end of its life. */
void part_update_rising_fade(u8 *particle)
{
    u8 *head = particle;
    u8 *motion = particle + 0x20;

    if (fast_dec_word_timer((char *)motion) != 0) {
        part_kill((char *)head);
        return;
    }
    {
        u8 *position = head + 0x10;

        vec_transform_or_copy((char *)position, (char *)position);
    }
    *(f32 *)(head + 0xC) = *(f32 *)(head + 0xC) + *(f32 *)(motion + 4);
    if (*(s32 *)(motion) < 6) {
        *(unsigned int *)(head + 4) = (*(unsigned int *)(head + 4) & 0xFFFFFF)
            | ((unsigned int)(*(s32 *)(motion) * 127 / 6) << 24);
    }
}


/* Grows a particle and fades it out at the end of its life. */
void part_update_growing_fade(char *particle)
{
    char *motion = particle + 32;

    if (Fb77d67f1_FUN_00282948(motion) != 0) {
        Fb77d67f1_FUN_002B9180(particle);
        return;
    }
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + *(float *)(motion + 4);
    if (*(int *)(particle + 0x20) < 6)
        *(int *)(particle + 4) = (*(int *)(particle + 4) & 0xFFFFFF)
                         | ((*(int *)(particle + 0x20) * 127 / 6) << 24);
}

/* blends a sub-object into a position, adds a float field, stores an interpolated value in the
   word at +4 and scales the frame count into a byte table at +2 */
/* Moves a particle, blends its colour over its life and steps through its texture frames. */
void part_update_color_blend(char *particle)
{
    char *head = particle;
    char *motion = particle + 32;
    unsigned int color;
    float total_life;

    Fe617c30b_FUN_00282CC0(head + 16, head + 16, motion);
    if (Fe617c30b_FUN_00282978(head + 10) != 0) {
        Fe617c30b_FUN_002B9180(head);
        return;
    }
    *(float *)(head + 0xC) = *(float *)(head + 0xC) + *(float *)(motion + 0x1C);
    total_life = Fe617c30b_FUN_00283CE0(*(int *)(motion + 0x18));
    color = FastTweenColor(*(int *)(motion + 0x14), *(int *)(motion + 0x10),
                      (float)*(short *)(head + 0xA) / total_life);
    *(int *)(head + 4) = color;
    if (*(short *)(head + 0xA) < 6) {
        *(int *)(head + 4) = (color & 0xFFFFFF) | (((int)(*(short *)(head + 0xA) * (color >> 24))) / 6 << 24);
    }
    *(unsigned char *)(head + 2) = g_color_blend_textures[((*(int *)(motion + 0x18) - *(short *)(head + 0xA)) * 10) / *(int *)(motion + 0x18)];
}

/* decays a float field by 0.04 with a saturating early-out that consults a helper and returns; otherwise adds 12000 to a second field, nudges a third by 0.0484 while it stays below 0.225, merges two 255-scaled byte lanes into a header word, hands a sub-object to two helpers and decrements a byte counter */
/* Fades a sparkle particle out, makes it glow brighter for a moment and slows it down. */
void part_update_sparkle(char *particle)
{
    char *motion = particle + 32;
    float fade_left;
    int blue, alpha;
    int old_color;

    fade_left = *(float *)(motion + 0x1C) + (-0.04f);
    *(float *)(motion + 0x1C) = fade_left;
    if (fade_left <= 0.0f || func_00282978_4(particle + 10) != 0) {
        func_002B9180_8(particle);
        return;
    }
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + 12000.0f;
    if (*(float *)(motion + 0x18) < 0.225f) {
        *(float *)(motion + 0x18) = *(float *)(motion + 0x18) + 0.0484f;
    }
    blue = func_00283CF0_4(*(float *)(motion + 0x18) * 255.0f) & 0xff;
    alpha = func_00283CF0_4(*(float *)(motion + 0x1C) * 255.0f);
    old_color = *(unsigned short *)(particle + 4);
    *(int *)(particle + 4) = old_color | (blue << 16) | (alpha << 24);
    func_00282CC0_14(particle + 16, particle + 16, motion);
    func_00282D30_14(motion, motion, 0.9f);
    *(char *)(particle + 8) = *(unsigned char *)(particle + 8) - 1;
}

/* func_002BBCB0 is in 002BBCB0-g8-qcopy.c. */


/* func_002BC508 is in 002BC508-g8.c. */

/* Creates a flashing particle near a point. It spins in a random direction and grows each frame. */
char *part_spawn_flash(char *pos, int spin, int color, float spread, float low, float high, float accel, float size)
{
    char *particle = part_alloc(13);
    char *motion;
    if (particle) {
        qcopy(particle + 16, pos);
        motion = particle + 32;
        *(int *)(particle + 4) = color;
        particle[9] = FloatToInt(4.0f) + 64;
        particle[3] = 0x48;
        *(float *)(particle + 0xC) = size;
        particle[1] = 0;
        particle[8] = 0;
        particle[2] = g_part_tex_flash[0];
        *(float *)(particle + 0x10) += math_random_signed_float_range(0.0f, spread);
        *(float *)(particle + 0x14) += math_random_signed_float_range(0.0f, spread);
        *(float *)(particle + 0x18) += math_random_signed_float_range(0.0f, spread);
        *(short *)(particle + 0xA) = 10;
        *(int *)(motion + 4) = 0;
        if (math_random_int_below(2))
            *(int *)(motion + 8) = spin;
        else
            *(int *)(motion + 8) = -spin;
        *(int *)(motion + 0x14) = color & 0xffffff;
        *(float *)(motion + 0xC) = math_random_float_range(low, high);
        *(float *)(motion + 0x10) = accel;
    }
    return particle;
}

/* Spins and grows a flash particle. It flares up, then fades out and is removed. */
void part_update_flash(char *particle)
{
    char *motion = particle + 32;
    int expired;
    int alpha_byte;
    float fade_scale;

    *(unsigned char *)(particle + 8) = *(unsigned char *)(particle + 8) + *(unsigned char *)(motion + 8);
    *(float *)(particle + 0x18) = *(float *)(particle + 0x18) + *(float *)(motion + 0x10);
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) * *(float *)(motion + 0xC);
    if (*(int *)(motion + 4) == 0) {
        expired = Fd1c348f5_FUN_00282978(particle + 10);
        if (expired != 0) {
            *(int *)(motion + 4) = 1;
            *(short *)(particle + 0xA) = 30;
            *(int *)(particle + 4) = *(int *)(motion + 0x14) | 0x7f000000;
        } else {
            fade_scale = (float)(10 - *(short *)(particle + 0xA)) * 9.6000003814697265625000e+00f;
            alpha_byte = Fd1c348f5_FUN_00283CF0(fade_scale);
            *(int *)(particle + 4) = ((alpha_byte + 32) << 24) | *(int *)(motion + 0x14);
        }
    } else {
        expired = Fd1c348f5_FUN_00282978(particle + 10);
        if (expired != 0) {
            Fd1c348f5_FUN_002B9180(particle);
        } else {
            fade_scale = (float)*(short *)(particle + 0xA) * 4.2333333492279052734375e+00f;
            alpha_byte = Fd1c348f5_FUN_00283CF0(fade_scale);
            *(int *)(particle + 4) = (alpha_byte << 24) | *(int *)(motion + 0x14);
        }
    }
}

/* func_002BCB00 is defined in 002BCB00-zero-ti-barrier.c. */

/* func_002BCC58 is in 002BCC58-g8.c. */


/* func_002BD0D0 is in 002BD0D0-g8.c. */

/* Does nothing. This particle kind needs no update. */
void part_update_noop_b(void) {
}

/* Makes a particle pulse in brightness while it drifts, then removes it when it has faded. */
void part_update_pulsing(OBJ *particle)
{
    float *motion = (float *)((char *)particle + 0x20);
    float pulse;
    float negated;

    pulse = motion[1] + motion[3] * 1.3000000268220901489258e-02f;
    motion[1] = pulse;
    if (pulse <= 0.0f || F3c007b59_FUN_00282978(&particle->c10) != 0) {
        F3c007b59_FUN_002B9180(particle);
    } else {
        pulse = motion[1];
        if (2.1999999880790710449219e-01f <= pulse) {
            negated = motion[3];
            negated = -negated;
            motion[3] = negated;
            motion[1] = pulse + negated * 1.3000000268220901489258e-02f;
        }
        particle->f12 = particle->f12 + 8.1900000000000000000000e+03f;
        particle->w04 = (particle->w04 & 0xFFFFFFu) |
                 (F3c007b59_FUN_00283CF0(motion[1] * 2.5500000000000000000000e+02f) << 24);
        motion[2] = motion[2] + 1.2000000104308128356934e-02f;
        if (motion[2] > 1.0f)
            motion[2] = motion[2] - 1.0f;
        particle->c08 = (unsigned char)(motion[2] * 2.5500000000000000000000e+02f);
        particle->f24 = particle->f24 - 1.9999999552965164184570e-02f;
    }
}

/* Moves two points of a streak particle along a velocity, fades it and removes it when it is invisible. */
void part_update_streak(char *particle)
{
    char *pos_a = particle + 16;
    char *pos_b = particle + 32;
    char *velocity = particle + 48;
    int color;

    FastVecAdd(pos_a, pos_a, velocity);
    FastVecAdd(pos_b, pos_b, velocity);
    vec_transform_or_copy(pos_a, pos_a);
    vec_transform_or_copy(pos_b, pos_b);
    color = *(int *)(particle + 4) - (FloatToInt(*(float *)(velocity + 0xC)) << 24);
    *(int *)(particle + 4) = color;
    *(int *)(particle + 0xC) = color;
    if (color < 0)
        part_kill(particle);
}

/* func_002BDCE8 uses the qcopy profile in 002BDCE8.c. */

/* func_002BDEB0 is in 002BDEB0.c. */


/* func_002BE278 uses the quadword-copy profile in 002BE278-qcopy.c. */

/* func_002BE400 uses the no-gcse profile in 002BE400.c. */

/* func_002BE7E8 uses the quadword-copy profile in 002BE7E8-qcopy.c. */

/* calls a three-argument helper on the sub-objects at +16 and +32, then packs ((v[6]*v[4])/v[5])<<24 into the low 24 bits of the word at +4 and conditionally calls a second helper on +48 before a final call. */
/* Moves a particle and fades its colour in step with its timer. Removes it when it is done. */
void part_update_color_ramp(s32 *particle) {
    s32 *motion = (s32 *)((char *)particle + 0x20);
    s32 *position = (s32 *)((char *)particle + 0x10);
    func_00282CC0_8(position, position, motion);
    particle[1] = (particle[1] & 0x00ffffff) + ((motion[6] * motion[4] / motion[5]) << 24);
    if (fast_dec_word_timer((s32 *)((char *)particle + 0x30)) != 0) {
        func_002B9180_4(particle);
    }
}

/* Makes a glowing particle pulse and cycle its colour while it drifts, then removes it when it has faded. */
void part_update_glow_pulse(char *particle)
{
    float *motion = (float *)(particle + 32);

    if (0.0f < motion[3])
        motion[1] = motion[1] + motion[3] * 0.007f;
    else if (0.03f < motion[1])
        motion[1] = motion[1] + motion[3] * 0.007f;
    else {
        motion[1] = motion[1] + motion[3] * 1.4000000664964318275452e-03f;
        *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + 5460.0f;
    }

    if (motion[1] <= 0.0244f || Fc10c1216_FUN_00282978(particle + 10) != 0) {
        Fc10c1216_FUN_002B9180(particle);
        return;
    }

    if (motion[1] >= 0.12f) {
        motion[3] = -motion[3];
        motion[1] = motion[1] + motion[3] * 0.007f;
    }
    *(float *)(particle + 0xC) = *(float *)(particle + 0xC) + 5460.0f;
    *(int *)(particle + 4) = (*(int *)(particle + 4) & 0xffffff) | (Fc10c1216_FUN_00283CF0(motion[1] * 255.0f) << 24);
    motion[2] = motion[2] + 0.002f;
    if (motion[2] > 1.0f)
        motion[2] = motion[2] - 1.0f;
    *(char *)(particle + 8) = (char)(motion[2] * 255.0f);
    Fc10c1216_FUN_00282CC0(particle + 16, particle + 16, (char *)(motion + 4));
}

/* func_002BEBC0 is in 002BEBC0-hazard-labels.c (retail keeps a branch label on its
   mtc1 hazard nop, which only a -frac2-hazard-labels unit reproduces). */

/* func_002BEE70 is in 002BEE70-g.c (it needs -g for its line notes' pre-division nops). */

/* Makes a glow particle follow its parent object and pulse. Removes it when the parent is gone. */
void part_update_following_glow(char *particle)
{
    float *motion;
    char *owner;
    float pulse;

    if (particle == 0)
        return;
    motion = (float *)(particle + 0x20);
    owner = *(char **)motion;
    if (owner == 0 || (*(unsigned char *)(owner + 0x20) & 0xF0) == 0xF0) {
        part_kill(particle);
        return;
    }
    qcopy(particle + 0x10, owner + 0x10);
    pulse = motion[1] + motion[2];
    motion[1] = pulse;
    if (pulse < 0.0f) {
        part_kill(particle);
        return;
    }
    if (pulse > 0.6f) {
        motion[2] = -motion[2];
        motion[1] = pulse + motion[2];
    }
    motion[4] += -0.0174f;
    if (motion[4] < 0.0f)
        motion[4] = 0.0f;
    motion[5] += -0.01446f;
    if (motion[5] < 0.0f)
        motion[5] = 0.0f;
    motion[6] += -0.0015f;
    if (motion[6] < 0.0f)
        motion[6] = 0.0f;
    *(int *)(particle + 4) = gfx_pack_color_floats(motion[4], motion[5], motion[6], motion[1]);
    motion[3] += 0.0011f;
    if (motion[3] > 1.0f)
        motion[3] -= 1.0f;
    *(char *)(particle + 8) = FloatToInt(motion[3] * 255.0f);
    *(float *)(particle + 0xC) = (*(float **)(particle + 0x20))[0xB] * 3000000.0f + 50000.0f;
}
