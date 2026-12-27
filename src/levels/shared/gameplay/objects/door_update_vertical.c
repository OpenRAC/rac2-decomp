#include "common.h"
#include "missions.h"
#include "units.h"
#include "enums/level.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "structs/gs_packet.h"
#include "pvars/door_vertical.h"

/* Three 0x90-byte quad packets (the RAC1 layout: four positions, four colours,
   eight UVs, then tag, TEX0, TEX1 and ALPHA register words). */
typedef struct { u8 header[0x40]; unsigned int colour[4]; float uv[8]; unsigned long tag, tex0, tex1, alpha; } DoorPacket;
extern DoorPacket g_effect_quad_packets_a, g_effect_quad_packets_b, g_effect_quad_packets_c;
extern u8 *g_moby_pointer_table[];
extern int g_level_frame_count_l08 MACRO_ADDR;
extern int g_flare_last_frame __attribute__((sda));
extern int g_flare_quad_count __attribute__((sda));
extern int g_flare_texture_id_l08 __attribute__((sda));
extern int g_flare_tex_bits_a __attribute__((sda));
extern int g_flare_tex_bits_b __attribute__((sda));
extern int g_flare_tex_bits_c __attribute__((sda));
extern int g_flare_tex_bits_d __attribute__((sda));
extern int g_flare_tex_bits_e __attribute__((sda));
extern int g_flare_first_colour __attribute__((sda));
extern int g_flare_tex_bits_f __attribute__((sda));
extern int g_flare_tex_bits_g __attribute__((sda));
extern int g_flare_tex_bits_h __attribute__((sda));
extern int g_flare_tex_bits_i __attribute__((sda));
extern int g_flare_tex_bits_j __attribute__((sda));
extern int g_flare_second_colour __attribute__((sda));
extern int g_flare_tex_bits_k __attribute__((sda));
extern int g_flare_tex_bits_l __attribute__((sda));
extern int g_flare_tex_bits_m __attribute__((sda));
extern int g_flare_tex_bits_n __attribute__((sda));
extern int g_flare_tex_bits_o __attribute__((sda));
extern int g_flare_third_colour __attribute__((sda));
extern float g_flare_uv_speed __attribute__((sda));
extern float g_flare_wave_speed __attribute__((sda));
extern float g_flare_wave_amplitude __attribute__((sda));
extern float g_flare_z_offset __attribute__((sda));
extern u8 *g_flare_last_moby __attribute__((sda));
extern u8 g_saved_mission_flags[];
extern int g_current_map_index;

/* The four measured state floats occupy one 16-byte parameter block. */

/* Retail accesses: byte +0x31, halfwords +0x32/+0x34, byte +0xb0. */

/* Updates a door: sets up the drawing data at the start, opens it when triggered, moves it up and down, and registers it for drawing. */
void door_update_vertical(Moby *moby)
{
    Vec4f *data = moby->pvars;
    float rate;
    float half;
    float phase;
    float uv;
    float corner;
    unsigned long texture;
    /* Preserve each 64-bit packing stage when combining the signed selectors
       into the unsigned GS register word. */
    unsigned long alpha;
    float position[4] __attribute__((aligned(16)));
    if (data == 0)
        return;
    switch (moby->behavior) {
    case 0:
        if (g_level_frame_count_l08 != g_flare_last_frame) {
            FastMemSet(g_moby_pointer_table, 0, 128);
            g_flare_quad_count = 0;
        }
        data->w *= DEG_PER_SEC(1);
        data->z = 0;
        texture = GetEffectTextureDescriptor(g_flare_texture_id_l08);
        alpha = (unsigned long)((long)((unsigned long)(
                    (long)((unsigned long)g_flare_tex_bits_a |
                           ((unsigned long)g_flare_tex_bits_b << 2)) |
                    (long)((unsigned long)g_flare_tex_bits_c << 4)) |
                    ((unsigned long)g_flare_tex_bits_d << 6)) |
                    (long)((unsigned long)g_flare_tex_bits_e << 32));
        g_effect_quad_packets_a.alpha = alpha;
        g_effect_quad_packets_a.colour[0] = g_effect_quad_packets_a.colour[1] = g_effect_quad_packets_a.colour[2] = g_effect_quad_packets_a.colour[3] = g_flare_first_colour;
        g_effect_quad_packets_a.tex0 = texture;
        g_effect_quad_packets_a.tag = 0;
        g_effect_quad_packets_a.tex1 = GS_TEX1_SMOOTH;
        texture = GetEffectTextureDescriptor(72);
        /* As in RAC1, each of these packets gets its ALPHA word last. */
        g_effect_quad_packets_b.colour[0] = g_effect_quad_packets_b.colour[1] = g_effect_quad_packets_b.colour[2] = g_effect_quad_packets_b.colour[3] = g_flare_second_colour;
        g_effect_quad_packets_b.tex0 = texture;
        g_effect_quad_packets_b.tex1 = GS_TEX1_SMOOTH;
        g_effect_quad_packets_b.tag = 0;
        alpha = (unsigned long)((long)((unsigned long)(
                    (long)((unsigned long)g_flare_tex_bits_f |
                           ((unsigned long)g_flare_tex_bits_g << 2)) |
                    (long)((unsigned long)g_flare_tex_bits_h << 4)) |
                    ((unsigned long)g_flare_tex_bits_i << 6)) |
                    (long)((unsigned long)g_flare_tex_bits_j << 32));
        g_effect_quad_packets_b.alpha = alpha;
        g_effect_quad_packets_c.colour[0] = g_effect_quad_packets_c.colour[1] = g_effect_quad_packets_c.colour[2] = g_effect_quad_packets_c.colour[3] = g_flare_third_colour;
        g_effect_quad_packets_c.tex0 = texture;
        g_effect_quad_packets_c.tex1 = GS_TEX1_SMOOTH;
        g_effect_quad_packets_c.tag = 0;
        alpha = (unsigned long)((long)((unsigned long)(
                    (long)((unsigned long)g_flare_tex_bits_k |
                           ((unsigned long)g_flare_tex_bits_l << 2)) |
                    (long)((unsigned long)g_flare_tex_bits_m << 4)) |
                    ((unsigned long)g_flare_tex_bits_n << 6)) |
                    (long)((unsigned long)g_flare_tex_bits_o << 32));
        g_effect_quad_packets_c.alpha = alpha;
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        if (MISSION_IS_DONE(moby->mission)) {
            data->z = PI;
            moby->behavior = DOOR_VERTICAL_IS_OPEN;
        } else {
            moby->behavior = DOOR_VERTICAL_IS_SHUT;
        }
        break;
    case DOOR_VERTICAL_IS_SHUT:
        if (MISSION_IS_DONE(moby->mission) || moby_is_switched_on(moby)) {
            if (g_current_map_index == LEVEL_GRELBIN)
                snd_start_in_slot(18, 0, moby);
            moby->behavior = DOOR_VERTICAL_OPENS;
        }
        break;
    case DOOR_VERTICAL_OPENS:
        phase = data->z;
        if (phase >= PI || phase < -3.0f) {
            data->z = PI;
            moby->behavior = DOOR_VERTICAL_IS_OPEN;
        }
        break;
    }
    rate = data->w;
    if (moby->behavior != DOOR_VERTICAL_OPENS || data->z >= PI || data->z < -3.0f)
        data->w = 0;
    half = (data->x - data->y) * 0.5f;
    phase = FastCos(fast_subtract_rotations(data->z, PI));
    moby->position[2] = data->y + (phase * half + half);
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT ||
        (g_hero.state.control_mode != HERO_MODE_DYING && g_hero.state.control_mode != HERO_MODE_QUICKSAND &&
         g_hero.state.current != HERO_STATE_DYING && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
         g_hero.state.current != HERO_STATE_BURN_DEATH))
        data->z = FastAddRotations(data->z, data->w);
    data->w = rate;
    if (g_level_frame_count_l08 != g_flare_last_frame) {
        phase = FastSin(math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08) * g_flare_wave_speed));
        g_flare_z_offset = g_flare_wave_amplitude * phase;
        uv = fast_fmod(IntToFloat(g_level_frame_count_l08) * g_flare_uv_speed, 1.0f);
        corner = uv + 2.0f;
        g_effect_quad_packets_a.uv[0] = uv;
        g_effect_quad_packets_a.uv[4] = uv;
        g_effect_quad_packets_a.uv[2] = corner;
        g_effect_quad_packets_a.uv[6] = corner;
        g_effect_quad_packets_a.uv[1] = uv;
        g_effect_quad_packets_a.uv[5] = corner;
        g_effect_quad_packets_a.uv[3] = uv;
        g_effect_quad_packets_a.uv[7] = corner;
        g_flare_last_frame = g_level_frame_count_l08;
        g_moby_pointer_table[0] = 0;
        g_flare_quad_count = 0;
    }
    qcopy(position, moby->position);
    position[3] = (moby->scale * 11.32f) / moby->pclass->scale;
    if (fast_bsphere_check(position, (float)moby->draw_dist) != -1) {
        gfx_add_draw_callback_first(DrawLayeredDoorQuads, moby);
        g_flare_last_moby = moby;
        g_moby_pointer_table[g_flare_quad_count++] = moby;
        g_moby_pointer_table[g_flare_quad_count] = 0;
    }
}
