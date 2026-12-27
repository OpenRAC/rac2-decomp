#include "common.h"
#include "structs/particle.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
/* UpdateBeamLinkStrips_pal, the PAL copy of UpdateBeamLinkStrips: the same C, where rename part_spawn_short_lived becomes part_spawn_short_lived_pal. */
#include "structs/vector.h"

extern char *part_spawn_short_lived_pal(void *, void *, int, void *);

extern int g_beam_slot_state_2[16] MACRO_ADDR;
extern float g_beam_slot_angle_x[16] MACRO_ADDR;
extern float g_beam_slot_angle_y[16] MACRO_ADDR;
extern float g_beam_slot_angle_z[16] MACRO_ADDR;
extern int g_beam_slot_light_handle[16] MACRO_ADDR;
extern int g_beam_slot_light_handle_alt[16] MACRO_ADDR;
extern int g_beam_slot_flag[16] MACRO_ADDR;
extern unsigned char *g_sound_slot_ptrs[16][2];
extern Vec4 g_sound_slot_origins[16][4];
extern Vec4 g_sound_slot_positions[16];
extern Vec4 g_sound_slot_target_positions[16];
extern Vec4 g_beam_strip_buffers[][6];
extern Vec4 g_zero_vector_l09 MACRO_ADDR;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
} UpdateBeamLinkStripsPayload;

/* Updates one beam link slot: moves its two end points, draws its glow effect and fades it in and out. */
void UpdateBeamLinkStrips_pal(void *object, int slot)
{
    Vec4 delta, origin, direction, pos;
    float length, step;
    int i, alpha, first, second;
    Particle *effect;
    UpdateBeamLinkStripsPayload *payload;
    if (!game_is_playing()) return;
    alpha = g_sound_slot_ptrs[slot][0][0x23];
    FastVecSub(delta.f, g_sound_slot_positions[slot].f, g_sound_slot_origins[slot][0].f);
    first = slot * 2;
    second = first + 1;
    length = FastVecLength(&delta);
    step = length / IntToFloat(5);
    if (g_beam_slot_state_2[slot] == 2) {
        g_beam_slot_state_2[slot] = 3;
        for (i = 0; i < 6; i++) {
            float x = step * IntToFloat(i);
            g_beam_strip_buffers[first][i].f[1] = g_beam_strip_buffers[first][i].f[2] = 0.0f;
            g_beam_strip_buffers[first][i].f[3] = 1.0f;
            g_beam_strip_buffers[second][i].f[0] = g_beam_strip_buffers[first][i].f[0] = x;
            g_beam_strip_buffers[second][i].f[1] = g_beam_strip_buffers[second][i].f[2] = 0.0f;
            g_beam_strip_buffers[second][i].f[3] = 1.0f;
        }
    }
    g_beam_slot_angle_x[slot] = FastAddRotations(g_beam_slot_angle_x[slot], DEG(10));
    g_beam_slot_angle_y[slot] = fast_subtract_rotations(g_beam_slot_angle_y[slot], DEG(46));
    g_beam_slot_angle_z[slot] = FastAddRotations(g_beam_slot_angle_z[slot], 0.05236f);
    qcopy(&origin, g_sound_slot_origins[slot]);
    vec_scale_to_length(&direction, &delta, step);
    {
        float angleStep = (360.0f / (IntToFloat(6) * 0.5f)) * DEG(1);
        for (i = 0; i < 6; i++) {
            float t = IntToFloat(i);
            float y = FastSin(t / IntToFloat(5) * PI) * -0.09f + 0.1f;
            y *= FastSin(math_wrap_angle_to_pi(g_beam_slot_angle_x[slot] + t * angleStep));
            g_beam_strip_buffers[first][i].f[1] = 0;
            g_beam_strip_buffers[first][i].f[3] = 1;
            g_beam_strip_buffers[first][i].f[2] = y;
            g_beam_strip_buffers[first][i].f[0] = step * t;
        }
    }
    qcopy(&g_sound_slot_target_positions[slot], g_sound_slot_ptrs[slot][1] + 0x10);
    for (i = 0; i < 6; i++) {
        float t = IntToFloat(i);
        float x = math_wrap_angle_to_pi(g_beam_slot_angle_y[slot] + t * DEG(57));
        float z = math_wrap_angle_to_pi(g_beam_slot_angle_z[slot] + t * 0.20944f);
        float y = FastSin(z) * 0.2f;
        z = FastSin(x);
        {
            float noise = math_random_signed_float_range(0, 0.2f);
            (g_beam_strip_buffers[second] + i)->f[2] = (g_beam_strip_buffers[first][i].f[2] + y * z) + noise;
        }
        (g_beam_strip_buffers[second] + i)->f[1] = FastCos(x) * 0.1f;
        (g_beam_strip_buffers[second] + i)->f[3] = 1;
        (g_beam_strip_buffers[second] + i)->f[0] = step * t;
    }
    /* first is reused here as the endpoint index (retail keeps both in s5). */
    for (first = 0; first < 2; first++) {
        if (math_random_int_below(3)) continue;
        qcopy(&pos, g_sound_slot_ptrs[slot][first] + 0x10);
        vec_add_random_offset(&pos, 0.1f);
        effect = part_spawn_short_lived_pal(&pos, &g_zero_vector_l09, alpha * 127 / 100, g_sound_slot_ptrs[slot][first]);
        if (effect) {
            payload = effect->data;
            effect->size = 120000;
            effect->timer = 3;
            payload->unk_10 = 1.0f / IntToFloat(3);
            payload->unk_18 = 0x7F7F7F;
            if (g_beam_slot_flag[slot] == 1) payload->unk_16 = 1;
        }
    }
    g_beam_slot_light_handle[slot] = -1;
    g_beam_slot_light_handle_alt[slot] = -1;
}
