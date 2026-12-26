/* View-state layout and reconstruction adapted from OpenRAC/rac1-decomp
 * src/game/draw.c, UpdateViewContext (GPL-3.0); RC2-specific conditions retained. */
#include "common.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"

typedef struct ViewP {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;
    Vec4 regs[5]; Vec4 gif[4];
    f32 near_clip; f32 far_clip; f32 aspect_x; f32 aspect_y;
    Vec4 fov; f32 proj[16]; f32 proj2[16]; f32 proj3[16];
    Vec4 inverse_screen_scale, screen_scale, screen_bias, inverse_projection_scale, viewport_aspect, aspect_scale, clip_scale, clip_distances;
    f32 half_width, half_height, scr_x, scr_y, fog_mul, fog_add, fog_near_dist, fog_far_dist, fog_slope, fog_base, fog_near_int, fog_far_int;
    s32 fog_r, fog_g, fog_b;
} ViewP;

extern ViewP g_view_params;
extern int g_is_pal_video MACRO_ADDR;
extern int g_current_game_mode MACRO_ADDR;
extern unsigned char g_display_mode_flag MACRO_ADDR;
extern Vec4 g_clip_view_vectors[4], g_projection_view_vectors[3], g_projection_view_vectors_alt[2];
extern float g_projection_params[4];
extern float g_fog_multiplier MACRO_ADDR;
extern float g_fog_multiplier_a, g_fog_multiplier_b;
typedef struct FogRegs2P { char pad[0x28]; int mul, max, far_int, near_int; } FogRegs2P;
extern FogRegs2P g_fog_regs_a, g_fog_regs_b;
typedef struct FogPacketP { char pad[0x10]; int mul, far_int, near_int; char pad1c[0x44]; Vec4 constants[3]; char pad90[0x10]; int x, y; } FogPacketP;
extern FogPacketP g_fog_packet;

/* Rebuild clip, fog, projection and renderer packet constants for the current view. */
void UpdateViewContext(void) {
    f32 depth_scale;
    f32 depth_bias;
    f32 horizontal_clip_scale;
    f32 vertical_clip_scale;
    f32 fog_distance_range;
    f32 fog_intensity_range;
    f32 fog_distance_slope;
    f32 projection_near_clip;
    f32 far_clip;
    f32 fog_multiplier;
    f32 projection_fog_multiplier;
    f32 horizontal_fov;
    f32 vertical_fov;
    f32 viewport_width;
    f32 viewport_height;
    s32 near_bits;
    s32 far_bits;
    s32 mul_bits;

    depth_scale = -8388080.0f;
    depth_bias = 8388112.0f;
    if (g_is_pal_video != 0) {
        g_view_params.fov.f[1] = g_view_params.fov.f[0] * 0.756f;
    } else {
        g_view_params.fov.f[1] = g_view_params.fov.f[0] * 0.775f;
    }
    if (g_display_mode_flag) {
        g_view_params.fov.f[1] *= PER_SEC(45);
    }
    g_view_params.aspect_x = g_view_params.scr_x / g_view_params.half_width;
    g_view_params.aspect_y = g_view_params.scr_y / g_view_params.half_height;
    g_view_params.fov.f[2] = 1.0f / FastCos(fast_arc_tan(1.0f, g_view_params.fov.f[0]));
    g_view_params.fov.f[3] = 1.0f / FastCos(fast_arc_tan(1.0f, g_view_params.fov.f[1]));
    horizontal_clip_scale = 1.0f / FastCos(fast_arc_tan(1.0f, g_view_params.fov.f[0] * g_view_params.aspect_x));
    vertical_clip_scale = 1.0f / FastCos(fast_arc_tan(1.0f, g_view_params.fov.f[1] * g_view_params.aspect_y));
    horizontal_clip_scale /= g_view_params.fov.f[2];
    vertical_clip_scale /= g_view_params.fov.f[3];
    horizontal_clip_scale += vertical_clip_scale;
    horizontal_clip_scale *= 0.5f;
    if (g_current_game_mode == GAME_MODE_CUTSCENE && g_view_params.fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    g_view_params.aspect_scale.f[2] = 1.0f / g_view_params.aspect_x;
    g_view_params.aspect_scale.f[3] = 1.0f / g_view_params.aspect_y;
    g_view_params.clip_scale.f[0] = g_view_params.fov.f[2];
    g_view_params.clip_scale.f[1] = g_view_params.fov.f[3];
    g_view_params.clip_scale.f[2] = horizontal_clip_scale;
    g_view_params.clip_distances.f[0] = g_view_params.far_clip;
    g_view_params.clip_distances.f[1] = g_view_params.near_clip;
    g_view_params.aspect_scale.f[0] = g_view_params.aspect_x;
    g_view_params.aspect_scale.f[1] = g_view_params.aspect_y;
    qcopy(g_clip_view_vectors, &g_view_params.fov);
    qcopy(&g_clip_view_vectors[1], &g_view_params.aspect_scale);
    qcopy(&g_clip_view_vectors[2], &g_view_params.clip_scale);
    qcopy(&g_clip_view_vectors[3], &g_view_params.clip_distances);

    if (g_view_params.fog_far_dist < g_view_params.fog_near_dist + 1024.0f)
        g_view_params.fog_far_dist = g_view_params.fog_near_dist + 1024.0f;

    /* Carry the float bits into packet fields. */
    far_bits = *(s32 *)&g_view_params.fog_far_int;
    near_bits = *(s32 *)&g_view_params.fog_near_int;
    fog_distance_range = g_view_params.fog_far_dist - g_view_params.fog_near_dist;
    fog_intensity_range = g_view_params.fog_far_int - g_view_params.fog_near_int;
    fog_multiplier = fog_intensity_range * g_view_params.near_clip / fog_distance_range;
    fog_distance_slope = fog_intensity_range / (fog_distance_range / 1024.0f);
    g_view_params.fog_add =
        (g_view_params.fog_near_int * g_view_params.fog_far_dist - g_view_params.fog_far_int * g_view_params.fog_near_dist) /
        fog_distance_range;
    g_view_params.fog_slope = fog_distance_slope;
    g_view_params.fog_base = g_view_params.fog_near_int - g_view_params.fog_near_dist * (fog_distance_slope * (1.0f / 1024.0f));
    g_view_params.fog_mul = fog_multiplier;
    g_fog_multiplier = fog_multiplier;
    g_fog_multiplier_a = fog_multiplier;
    g_fog_multiplier_b = fog_multiplier;
    mul_bits = *(s32 *)&g_view_params.fog_mul;
    g_fog_packet.mul = mul_bits;
    g_fog_packet.far_int = far_bits;
    g_fog_packet.near_int = near_bits;
    g_fog_regs_a.mul = mul_bits;
    g_fog_regs_b.mul = mul_bits;
    g_fog_regs_a.far_int = far_bits;
    g_fog_regs_a.near_int = near_bits;
    g_fog_regs_b.far_int = far_bits;
    g_fog_regs_b.near_int = near_bits;
    g_fog_regs_a.max = 0x437EFFFF;
    g_fog_regs_b.max = 0x437EFFFF;
    SetTfragDists();

    projection_near_clip = g_view_params.near_clip;
    far_clip = g_view_params.far_clip;
    horizontal_fov = g_view_params.fov.f[0];
    vertical_fov = g_view_params.fov.f[1];
    viewport_width = g_view_params.half_width;
    viewport_height = g_view_params.half_height;
    projection_fog_multiplier = g_view_params.fog_mul;
    g_projection_params[0] = 0.5f / 210000.0f;
    g_projection_params[1] = -0.5f / 210000.0f;
    g_projection_params[2] = 0.5f;
    g_projection_params[3] = viewport_width / (horizontal_fov * 210000.0f);
    g_view_params.proj[0] = viewport_width / (horizontal_fov * projection_near_clip);
    g_view_params.proj[1] = 0.0f;
    g_view_params.proj[2] = 0.0f;
    g_view_params.proj[3] = 0.0f;
    g_view_params.proj[4] = 0.0f;
    g_view_params.proj[5] = viewport_height / (vertical_fov * projection_near_clip);
    g_view_params.proj[6] = 0.0f;
    g_view_params.proj[7] = 0.0f;
    g_view_params.proj[8] = 0.0f;
    g_view_params.proj[9] = 0.0f;
    g_view_params.proj[10] = (far_clip + projection_near_clip) /
                           (projection_near_clip * (far_clip - projection_near_clip)) * depth_scale;
    g_view_params.proj[11] = 1.0f / projection_near_clip * projection_fog_multiplier;
    g_view_params.proj[12] = 0.0f;
    g_view_params.proj[13] = 0.0f;
    g_view_params.proj[14] = projection_near_clip * (far_clip * -2.0f) /
                           (projection_near_clip * (far_clip - projection_near_clip)) * depth_scale;
    g_view_params.proj[15] = 0.0f;
    mem_copy_aligned(g_view_params.proj2, g_view_params.proj, 0x40);
    g_view_params.proj2[11] = 1.0f / g_view_params.near_clip;
    mem_copy_aligned(g_view_params.proj3, g_view_params.proj2, 0x40);
    g_view_params.proj3[0] /= g_view_params.scr_x;
    g_view_params.proj3[5] /= g_view_params.scr_y;
    g_view_params.proj3[10] /= depth_scale;
    g_view_params.proj3[14] /= depth_scale;
    g_view_params.inverse_screen_scale.f[0] = 1.0f / g_view_params.scr_x;
    g_view_params.inverse_screen_scale.f[1] = 1.0f / g_view_params.scr_y;
    g_view_params.inverse_screen_scale.f[2] = 1.0f / depth_scale;
    g_view_params.inverse_screen_scale.f[3] = 1.0f / g_view_params.fog_mul;
    g_view_params.screen_scale.f[0] = g_view_params.scr_x;
    g_view_params.screen_scale.f[1] = g_view_params.scr_y;
    g_view_params.screen_scale.f[2] = depth_scale;
    g_view_params.screen_scale.f[3] = g_view_params.fog_mul;
    g_view_params.inverse_projection_scale.f[0] = g_view_params.scr_x / g_view_params.proj[0];
    g_view_params.inverse_projection_scale.f[1] = g_view_params.scr_y / g_view_params.proj[5];
    g_view_params.inverse_projection_scale.f[2] = depth_scale / g_view_params.proj[10];
    g_view_params.inverse_projection_scale.f[3] = g_view_params.fog_mul;
    g_view_params.screen_bias.f[0] = 2048.0f;
    g_view_params.screen_bias.f[1] = 2048.0f;
    g_view_params.screen_bias.f[2] = depth_bias;
    g_view_params.screen_bias.f[3] = g_view_params.fog_add;
    g_view_params.viewport_aspect.f[0] = g_view_params.scr_x / g_view_params.half_width;
    g_view_params.viewport_aspect.f[1] = g_view_params.scr_y / g_view_params.half_height;
    g_view_params.viewport_aspect.f[2] = 1.0f;
    g_view_params.viewport_aspect.f[3] = 1.0f;
    g_view_params.fog_color = *(s32 *)&g_view_params.fog_far_int;
    g_view_params.unk4 = 0x103E4000;
    g_view_params.unk8 = 0xE;
    g_view_params.unkC = 0;
    /* Clear the first register quadword before the packet is rebuilt below. */
    qzero_nc(g_view_params.regs);

    g_view_params.gif[0].i[0] = *(s32 *)&g_view_params.fog_mul;
    g_view_params.gif[0].i[1] = 0x303E4000;
    g_view_params.gif[0].i[2] = 0x412;
    g_view_params.gif[0].i[3] = 0x303EC000;
    g_view_params.gif[1].i[0] = *(s32 *)&g_view_params.fog_mul;
    g_view_params.gif[1].i[1] = 0x302E4000;
    g_view_params.gif[1].i[2] = 0x412;
    g_view_params.gif[1].i[3] = 0x302EC000;
    g_view_params.gif[2].i[0] = *(s32 *)&g_view_params.fog_mul;
    g_view_params.gif[2].i[1] = 0x20364000;
    g_view_params.gif[2].i[2] = 0x41;
    g_view_params.gif[2].i[3] = 0;
    g_view_params.gif[3].i[0] = *(s32 *)&g_view_params.fog_mul;
    g_view_params.gif[3].i[1] = 0x20264000;
    g_view_params.gif[3].i[2] = 0x41;
    g_view_params.gif[3].i[3] = 0;
    qcopy(g_view_params.regs, g_view_params.gif);
    qcopy(&g_view_params.regs[1], &g_view_params.viewport_aspect);
    qcopy(&g_view_params.regs[2], &g_view_params.inverse_screen_scale);
    qcopy(&g_view_params.regs[3], &g_view_params.screen_scale);
    qcopy(&g_view_params.regs[4], &g_view_params.screen_bias);
    qcopy(g_projection_view_vectors, &g_view_params.screen_bias);
    qcopy(&g_projection_view_vectors[1], &g_view_params.screen_scale);
    qcopy(&g_projection_view_vectors[2], &g_view_params.viewport_aspect);
    qcopy(g_fog_packet.constants, &g_view_params.screen_bias);
    qcopy(&g_fog_packet.constants[1], &g_view_params.inverse_screen_scale);
    qcopy(&g_fog_packet.constants[2], &g_view_params.screen_scale);
    g_fog_packet.x = g_view_params.viewport_aspect.i[0];
    g_fog_packet.y = g_view_params.viewport_aspect.i[1];
    qcopy(g_projection_view_vectors_alt, &g_view_params.screen_scale);
    qcopy(&g_projection_view_vectors_alt[1], &g_view_params.screen_bias);
}
