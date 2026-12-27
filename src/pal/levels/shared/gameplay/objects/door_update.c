#include "common.h"
#include "enums/level.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"

#include "structs/moby.h"
#include "structs/gs_packet.h"
typedef struct { u8 header[0x40]; unsigned int colour[4]; float uv[8]; unsigned long tag, tex0, tex1, alpha; } DoorPacket;
extern DoorPacket g_effect_quad_packets_a, g_effect_quad_packets_b, g_effect_quad_packets_c;
extern u8 *g_moby_pointer_table[];
extern int g_level_frame_count_l08 MACRO_ADDR;
extern int g_flare_last_frame __attribute__((sda));
extern int g_flare_quad_count __attribute__((sda));
extern int g_flare_l08_texture_id __attribute__((sda));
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
extern u8 g_moby_group_flags[];
extern int g_current_map_index;
extern void DrawLayeredDoorQuads(void *object);

/* Updates a door: sets up the drawing data at the start, opens it when triggered, moves it up and down, and registers it for drawing (PAL: 50 Hz timings). */
void door_update_pal(Moby *object)
{
    Vec4f *data = object->pvars;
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
    switch (object->behavior) {
    case 0:
        if (g_level_frame_count_l08 != g_flare_last_frame) {
            FastMemSet(g_moby_pointer_table, 0, 128);
            g_flare_quad_count = 0;
        }
        data->w *= 0.0003490659f;
        data->z = 0;
        texture = GetEffectTextureDescriptor(g_flare_l08_texture_id);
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
        ((Moby *)object)->in_view = 0;
        ((Moby *)object)->flags |= 1;
        if (g_moby_group_flags[object->mission + g_current_map_index * 16] & 0x80) {
            data->z = 3.1415927f;
            object->behavior = 3;
        } else {
            object->behavior = 1;
        }
        break;
    case 1:
        if ((g_moby_group_flags[object->mission + g_current_map_index * 16] & 0x80) || flag_is_third_pending_set(object)) {
            if (g_current_map_index == LEVEL_GRELBIN)
                snd_start_in_slot(18, 0, (int)object);
            object->behavior = 2;
        }
        break;
    case 2:
        phase = data->z;
        if (phase >= 3.1415927f || phase < -3.0f) {
            data->z = 3.1415927f;
            object->behavior = 3;
        }
        break;
    }
    rate = data->w;
    if (object->behavior != 2 || data->z >= 3.1415927f || data->z < -3.0f)
        data->w = 0;
    half = (data->x - data->y) * 0.5f;
    phase = FastCos(fast_subtract_rotations(data->z, 3.1415927f));
    object->position[2] = data->y + (phase * half + half);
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
    qcopy(position, object->position);
    position[3] = (object->scale * 11.32f) / object->pclass->scale;
    if (fast_bsphere_check(position, (float)object->draw_dist) != -1) {
        gfx_add_draw_callback_first(DrawLayeredDoorQuads, object);
        g_flare_last_moby = object;
        g_moby_pointer_table[g_flare_quad_count++] = object;
        g_moby_pointer_table[g_flare_quad_count] = 0;
    }
}
