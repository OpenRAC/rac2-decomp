#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/particles.h"
#include "pvars/rotating_bouncing_effect.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Part2Vars {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ s32 alpha;
    /* 0x70 */ u8 pad_70[0xC];
    /* 0x7C */ s32 unk_7C;
} Part2Vars;

extern void part_spawn_explosion_burst_l00(void *, float, float, void *, int);
extern char g_zero_vector[] __attribute__((sda));
extern int coll_test_point(void *, float, int, void *);
extern char g_bounce_surface_normal[];

extern struct C3PairGlobal { int x[2]; } g_ring_burst_particle_colors;
extern unsigned char *part_spawn_puff_l00(float *, float *, int, int, float);

extern void func_L00_003D6FB8_1(char *p);

extern void func_L00_003DC820_1(char *pkt);

extern void func_L00_003DC8A8_1(char *pkt, float angle);

extern void gfx_init_small_sprite_packet_c_any(char *);

extern void gfx_scale_sprite_packet_corners_c_any(char *, float);

extern void func_L00_003E0CE8_1(char *pkt);

extern void func_L00_003E0D70_1(char *pkt, float angle);

extern void func_L00_003DFF98_1(char *p);

extern void func_L00_003E0020_1(char *p, float scale);

extern CameraSystem g_camera_l00;

/* Sets up a large square sprite packet with default corners, colors and texture coordinates. */
void gfx_init_large_sprite_packet(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -2.0f;
    packet->corners[1][2] = 2.0f;
    packet->corners[2][2] = -2.0f;
    packet->corners[3][2] = 2.0f;
    packet->corners[0][1] = -2.0f;
    packet->corners[2][1] = 2.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -2.0f;
    packet->corners[3][1] = 2.0f;
    packet->corners[3][3] = 1.0f;
}

/* Draws a two-layer glow sprite at a point, turned to face the camera. */
void gfx_draw_two_layer_glow_sprite(int unused, float *pos, int color, int first, int second, float scale)
{
    WorldQuad pkt;
    float m[16];
    float quat[4];
    float off[4];
    long long r;
    float dx, dy;

    func_L00_003D6FB8_1(&pkt);
    pkt.uv[0][0] = 0;
    pkt.uv[1][1] = 1.0f;
    pkt.uv[2][0] = 1.0f;
    pkt.uv[3][0] = 1.0f;
    pkt.uv[3][1] = 1.0f;
    pkt.uv[0][1] = 0;
    pkt.uv[1][0] = 0;
    pkt.uv[2][1] = 0;
    r = GetEffectTextureDescriptor(11);
    pkt.clamp = 0;
    pkt.tex0 = r;
    pkt.tex1 = GS_TEX1_SMOOTH;
    pkt.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    dx = g_camera_l00.pos[0] - pos[0];
    dy = g_camera_l00.pos[1] - pos[1];
    pkt.colors[3] = color + first;
    pkt.colors[2] = color + first;
    pkt.colors[1] = color + first;
    pkt.colors[0] = color + first;
    quat[3] = 0;
    quat[2] = fast_arc_tan(dx, dy);
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera_l00.pos),
                              g_camera_l00.pos[2] - pos[2]);
    quat[0] = math_random_angle();
    euler_to_matrix(m, quat);
    FastVecSub(off, g_camera_l00.pos, pos);
    vec_scale_to_length(off, off, 0.5f);
    m[12] = pos[0] + off[0];
    m[13] = pos[1] + off[1];
    m[14] = pos[2] + off[2];
    m[15] = 1.0f;
    FastVecScale(&pkt, &pkt, scale);
    FastVecScale(pkt.corners[1], pkt.corners[1], scale);
    FastVecScale(pkt.corners[2], pkt.corners[2], scale);
    FastVecScale(pkt.corners[3], pkt.corners[3], scale);
    draw_world_quad(&pkt, m, 0);
    pkt.colors[3] = color + second;
    pkt.colors[2] = color + second;
    pkt.colors[1] = color + second;
    pkt.colors[0] = color + second;
    FastVecScale(&pkt, &pkt, 0.5f);
    FastVecScale(pkt.corners[1], pkt.corners[1], 0.5f);
    FastVecScale(pkt.corners[2], pkt.corners[2], 0.5f);
    FastVecScale(pkt.corners[3], pkt.corners[3], 0.5f);
    draw_world_quad(&pkt, m, 0);
}

/* Sets up a large square sprite packet with default corners, colors and texture coordinates. */
void gfx_init_large_sprite_packet_b(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -2.0f;
    packet->corners[1][2] = 2.0f;
    packet->corners[2][2] = -2.0f;
    packet->corners[3][2] = 2.0f;
    packet->corners[0][1] = -2.0f;
    packet->corners[2][1] = 2.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -2.0f;
    packet->corners[3][1] = 2.0f;
    packet->corners[3][3] = 1.0f;
}

/* Starts a burst of particles from a point: probably 24 spread around the direction, then 24
   along it at increasing speeds. Stores the unit direction at the start of the moby's pvars. */
void EmitRingAndDirectionalParticles(Moby *moby, int unused, char *pos, char *direction)
{
    float end_point[4], burst_origin[4], unit_direction[4], spoke[4];
    struct C3PairGlobal colors;
    float rotated_spoke[4];
    char *vars = moby->pvars;
    float angle, scale;
    int i;
    PlayMobySound(0, 0, moby);
    vec_scale_to_length(end_point, direction, 2.0f);
    FastVecAdd(end_point, end_point, pos);
    FastVecCross(spoke, pos, end_point);
    vec_scale_to_length(burst_origin, direction, 0.15f);
    FastVecAdd(burst_origin, pos, burst_origin);
    vec_scale_to_length(spoke, spoke, 1.0f);
    FastVecScale(unit_direction, direction, 0.0009765625f);
    vec_scale_to_length(unit_direction, unit_direction, 1.0f);
    colors = g_ring_burst_particle_colors;
    angle = math_random_angle();
    i = 23;
    do {
        math_apply_axis_rotation_to_quat(rotated_spoke, spoke, direction, angle);
        --i;
        part_spawn_puff_l00(burst_origin, rotated_spoke, colors.x[rand() % 2], 20, 1.0f / 24.0f);
        angle = FastAddRotations(angle, 0.27318197f);
    } while (i >= 0);
    for (i = 0; i < 24; i++) {
        scale = IntToFloat(i) * 0.06521739f;
        {
            int *color = &colors.x[rand() % 2];
            int n = math_random_int_range(30, 50);
            part_spawn_dark_puff(pos, unit_direction, scale, *color, n);
        }
    }
    qcopy(vars, unit_direction);
}

extern void gfx_draw_directional_sprite(char *pos, int a1, int a2, float f12, float f13, char *a3, int t0,
                              char *src);

/* Effect update by state: 1 starts the burst (one random-angle puff), 2 counts the timer down and draws the two fade rings. */
void part_update_burst_effect_l00(Moby *obj)
{
    Part2Vars *vars = obj->pvars;
    VecQuad pos;
    float scale;
    int n;

    switch (obj->state) {
    case 1:
        pos = *(VecQuad *)obj->position;
        gfx_draw_tapered_ribbon(0.0f, 0.85f, 0.25f, &pos, (char *)vars + 0x10, 0x103080, 4);
        scale = obj->scale * 95.0f;
        n = math_random_int_range(0x5F, 0x6F) >> 2;
        gfx_draw_camera_facing_sprite(obj->position, 0x103080, scale, n, math_random_angle(), (char *)0xB, 2, -1.0f);
        break;
    case 2:
        if (--vars->alpha <= 0)
            vars->alpha = 0;
        pos = *(VecQuad *)obj->position;
        gfx_draw_tapered_ribbon(0.0f, 0.85f, 0.25f, &pos, (char *)vars + 0x10, 0x103080, 4);
        if (vars->unk_7C == 0) {
            gfx_draw_directional_sprite(obj->position, 0x103080, vars->alpha,
                              obj->scale * 45.0f, 0.0f, (char *)0xB, 2, (char *)vars + 0x50);
            gfx_draw_directional_sprite(obj->position, 0x3F3F3F, vars->alpha,
                              obj->scale * 33.75f, 0.0f, (char *)0xB, 2, (char *)vars + 0x50);
        }
        break;
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void gfx_init_small_sprite_packet(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -1.0f;
    packet->corners[1][2] = 1.0f;
    packet->corners[2][2] = -1.0f;
    packet->corners[3][2] = 1.0f;
    packet->corners[0][1] = -1.0f;
    packet->corners[2][1] = 1.0f;
    packet->corners[3][1] = 1.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -1.0f;
    packet->corners[3][3] = 1.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
void gfx_scale_sprite_packet_corners(char *packet, float scale)
{
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} GfxDrawPos;

/* Builds a 144-byte &packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
void gfx_draw_camera_facing_sprite(char *pos, int color_rgb, float scale, int alpha, float roll, char *texture_id, int blend_flags, float offset_scale)
{
    WorldQuad packet;
    float m[16];
    float quat[4];
    float off[4];
    long long texture;

    func_L00_003DC820_1(&packet);
    texture = GetEffectTextureDescriptor(texture_id);

    packet.alpha = ((long long)blend_flags << 2) | 0x8000000040LL;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.colors[3] = color_rgb + (alpha << 24);
    packet.colors[2] = color_rgb + (alpha << 24);
    packet.colors[1] = color_rgb + (alpha << 24);
    packet.colors[0] = color_rgb + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l00.pos[0] - *(float *)pos,
                              g_camera_l00.pos[1] - ((GfxDrawPos *)pos)->unk_04);
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera_l00.pos),
                               g_camera_l00.pos[2] - ((GfxDrawPos *)pos)->unk_08);
    quat[0] = roll;

    euler_to_matrix(m, quat);
    FastVecSub(off, g_camera_l00.pos, pos);
    vec_scale_to_length(off, off, offset_scale);

    m[12] = *(float *)pos + off[0];
    m[13] = ((GfxDrawPos *)pos)->unk_04 + off[1];
    m[14] = ((GfxDrawPos *)pos)->unk_08 + off[2];
    m[15] = 1.0f;

    func_L00_003DC8A8_1(&packet, scale);
    draw_world_quad(&packet, m, 0);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} GfxDrawDirectionalSpriteDirection;

/* Builds a 144-byte &packet, derives a quaternion from source floats through four float helpers, writes the last matrix row from a source point plus a computed offset, then dispatches the packet. */
void gfx_draw_directional_sprite(char *pos, int color_rgb, int alpha, float scale, float roll, char *texture_id, int blend_flags,
                       char *direction)
{
    WorldQuad packet;
    float m[16];
    float quat[4];
    float off[4];
    long long texture;

    func_L00_003DC820_1(&packet);
    texture = GetEffectTextureDescriptor(texture_id);

    packet.colors[3] = color_rgb + (alpha << 24);
    packet.colors[2] = color_rgb + (alpha << 24);
    packet.colors[1] = color_rgb + (alpha << 24);
    packet.colors[0] = color_rgb + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = ((long long)blend_flags << 2) | 0x8000000040LL;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(*(float *)direction, ((GfxDrawDirectionalSpriteDirection *)direction)->unk_04);
    quat[1] = -fast_arc_tan(vec_length_xy(direction), ((GfxDrawDirectionalSpriteDirection *)direction)->unk_08);
    quat[0] = roll;

    euler_to_matrix(m, quat);
    vec_scale_to_length(off, direction, 0.025f);

    m[12] = *(float *)pos + off[0];
    m[13] = ((GfxDrawPos *)pos)->unk_04 + off[1];
    m[14] = ((GfxDrawPos *)pos)->unk_08 + off[2];
    m[15] = 1.0f;

    func_L00_003DC8A8_1(&packet, scale);
    draw_world_quad(&packet, m, 0);
}

/* The moving part of a bouncing object: phase, flags and a pointer to its motion state. */

/* Motion state of a BounceObject: velocity, spin, pivot and the bounce timer. */

/* Per-frame update of a bouncing object: runs its timed phases, then moves and bounces it. */
void rotating_bouncing_effect_update(Moby *object)
{
    float point[4];
    float rotation[12];
    float after[4], delta[4], probe[4];
    float matrix[16], normalStep[4], axis[4];
    RotatingBouncingEffectVars *state = object->pvars;
    float radius, length, projection;
    switch (object->state) {
    case 0:
        DeleteMoby(object);
        return;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            object->state = 3;
            state->timer = FloatToInt(10.0f);
            object->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        matrix_mul_vec3(point, state->pivot, object->rot_rows[0]);
        FastVecAdd(point, point, object->position);
        if (state->flags & 2) {
            part_spawn_explosion_burst_l00(object, 0.3f, 10.0f, point, -1);
        } else {
            SpawnExplosionEffects(object, g_zero_vector, point, 0.0f, 0.0f,
                5, 3, 5, 1.0f, 0.5f, 9.0f, 0.333f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        }
        DeleteMoby(object);
        return;
    case 3:
        if (fast_dec_word_timer(&state->timer)) {
            DeleteMoby(object);
            return;
        }
        object->alpha = FloatToInt((float)state->timer * 12.8f);
        break;
    }
    euler_rotation_basis(rotation, state->spin);
    matrix_mul_vec3(point, state->pivot, object->rot_rows[0]);
    multiply_matrix3x3(object->rot_rows[0], rotation, object->rot_rows[0]);
    matrix_mul_vec3(after, state->pivot, object->rot_rows[0]);
    FastVecSub(delta, after, point);
    FastVecSub(object->position, object->position, delta);
    FastVecAdd(object->position, object->position, state->velocity);
    radius = state->radius;
    state->velocity[2] -= state->gravity;
    matrix_mul_vec3(probe, state->pivot, object->rot_rows[0]);
    FastVecAdd(probe, probe, object->position);
    if (coll_test_point(probe, radius, 0, object)) {
        vec_scale_to_length(g_bounce_surface_normal, g_bounce_surface_normal, 1.0f);
        length = FastVecLength(state->velocity);
        projection = FastVecDot(state->velocity, g_bounce_surface_normal);
        if (projection < 0.0f) {
            reflect_vector(state->velocity, state->velocity, g_bounce_surface_normal);
            vec_scale_to_length(normalStep, g_bounce_surface_normal, projection * 0.5f);
            FastVecAdd(state->velocity, state->velocity, normalStep);
            vec_scale_to_length(state->velocity, state->velocity, length);
            FastVecCross(axis, g_bounce_surface_normal, state->velocity);
            vec_scale_to_length(axis, axis, 1.0f);
            math_build_axis_angle_quat(axis, axis, FastVecLength(state->spin));
            quaternion_to_matrix(axis, matrix);
            mat_get_euler_angles(matrix, state->spin);
        }
    }
}

/* Switches a moby on the first time it runs. */
void moby_activate_once(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void gfx_init_small_sprite_packet_b(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -1.0f;
    packet->corners[1][2] = 1.0f;
    packet->corners[2][2] = -1.0f;
    packet->corners[3][2] = 1.0f;
    packet->corners[0][1] = -1.0f;
    packet->corners[2][1] = 1.0f;
    packet->corners[3][1] = 1.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -1.0f;
    packet->corners[3][3] = 1.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
void gfx_scale_sprite_packet_corners_b(char *packet, float scale)
{
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
}

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
void gfx_draw_camera_facing_sprite_b(float *pos, int color_rgb, int alpha, char *texture_id, int blend_flags,
                       float scale, float roll, float offset_scale)
{
    WorldQuad packet;
    float m[16];
    float quat[4];
    float off[4];
    long long texture;

    func_L00_003DFF98_1(&packet);
    texture = GetEffectTextureDescriptor(texture_id);

    packet.alpha = ((long long)blend_flags << 2) | 0x8000000040LL;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.colors[3] = color_rgb + (alpha << 24);
    packet.colors[2] = color_rgb + (alpha << 24);
    packet.colors[1] = color_rgb + (alpha << 24);
    packet.colors[0] = color_rgb + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l00.pos[0] - pos[0],
                              g_camera_l00.pos[1] - pos[1]);
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera_l00.pos),
                               g_camera_l00.pos[2] - pos[2]);
    quat[0] = roll;

    euler_to_matrix(m, quat);
    FastVecSub(off, g_camera_l00.pos, pos);
    vec_scale_to_length(off, off, offset_scale);

    m[12] = pos[0] + off[0];
    m[13] = pos[1] + off[1];
    m[14] = pos[2] + off[2];
    m[15] = 1.0f;

    func_L00_003E0020_1(&packet, scale);
    draw_world_quad(&packet, m, 0);
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void gfx_init_small_sprite_packet_c(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -1.0f;
    packet->corners[1][2] = 1.0f;
    packet->corners[2][2] = -1.0f;
    packet->corners[3][2] = 1.0f;
    packet->corners[0][1] = -1.0f;
    packet->corners[2][1] = 1.0f;
    packet->corners[3][1] = 1.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -1.0f;
    packet->corners[3][3] = 1.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
void gfx_scale_sprite_packet_corners_c(char *packet, float scale)
{
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
}

/* Builds a 144-byte packet, derives a quaternion from source floats through four float helpers, writes the last matrix row from a source point plus a computed offset, then dispatches the packet. */
void gfx_draw_directional_sprite_b(float *pos, int color_rgb, int alpha, char *texture_id, int blend_flags,
                                        float *direction, float scale, float roll)
{
    WorldQuad packet;
    float m[16];
    float quat[4];
    float off[4];
    long long texture;

    func_L00_003E0CE8_1(&packet);
    texture = GetEffectTextureDescriptor(texture_id);

    packet.colors[3] = color_rgb + (alpha << 24);
    packet.colors[2] = color_rgb + (alpha << 24);
    packet.colors[1] = color_rgb + (alpha << 24);
    packet.colors[0] = color_rgb + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = ((long long)blend_flags << 2) | 0x8000000040LL;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(direction[0], direction[1]);
    quat[1] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
    quat[0] = roll;

    euler_to_matrix(m, quat);
    vec_scale_to_length(off, direction, 0.025f);

    m[12] = pos[0] + off[0];
    m[13] = pos[1] + off[1];
    m[14] = pos[2] + off[2];
    m[15] = 1.0f;

    func_L00_003E0D70_1(&packet, scale);
    draw_world_quad(&packet, m, 0);
}

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
void gfx_draw_camera_facing_sprite_c(float *pos, int color_rgb, int alpha, char *texture_id, int blend_flags,
                       float scale, float roll, float offset_scale)
{
    WorldQuad packet;
    float m[16];
    float quat[4];
    float off[4];
    long long texture;

    gfx_init_small_sprite_packet_c_any(&packet);
    texture = GetEffectTextureDescriptor(texture_id);

    packet.alpha = ((long long)blend_flags << 2) | 0x8000000040LL;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.colors[3] = color_rgb + (alpha << 24);
    packet.colors[2] = color_rgb + (alpha << 24);
    packet.colors[1] = color_rgb + (alpha << 24);
    packet.colors[0] = color_rgb + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l00.pos[0] - pos[0],
                              g_camera_l00.pos[1] - pos[1]);
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera_l00.pos),
                               g_camera_l00.pos[2] - pos[2]);
    quat[0] = roll;

    euler_to_matrix(m, quat);
    FastVecSub(off, g_camera_l00.pos, pos);
    vec_scale_to_length(off, off, offset_scale);

    m[12] = pos[0] + off[0];
    m[13] = pos[1] + off[1];
    m[14] = pos[2] + off[2];
    m[15] = 1.0f;

    gfx_scale_sprite_packet_corners_c_any(&packet, scale);
    draw_world_quad(&packet, m, 0);
}

/* A trail quad packet: four vertices, their colors and UVs, then the GS words. */
typedef struct {
    float vertex[4][4];
    unsigned int color[4];
    float uv[8];
    long long primitive;
    long long texture;
    long long mode;
    long long flags;
} __attribute__((aligned(16))) TrailPacket;

/* Draws a two-layer trail along a chain of points, fading its alpha toward the end. */
void DrawFadingTwoPassRibbon(float *points, int tex1, int tex2, int count,
                       unsigned int color1, unsigned int color2,
                       float unused, float scale, float scroll)
{
    TrailPacket core;
    TrailPacket outer;
    float cross[4], offset[4], ray[4], tangent[4];
    TrailPacket *outerPtr;
    int alpha1 = color1 >> 24, alpha2 = color2 >> 24;
    float *next = points + 4;
    int i;
    float zero;

    gfx_init_quad_packet_state(&core, tex1, 1, 128);
    outerPtr = &outer; /* a real pointer local, as in retail's stack layout */
    *(int *)core.uv = 0;
    zero = core.uv[0];
    core.color[3] = color1;
    core.color[2] = color1;
    core.color[1] = color1;
    core.color[0] = color1;
    core.uv[1] = 0;
    core.uv[3] = 1;
    core.uv[5] = 0;
    core.uv[7] = 1;
    core.uv[2] = scroll;
    core.uv[0] = scroll;
    core.uv[6] = scroll + 1;
    core.uv[4] = scroll + 1;

    gfx_init_quad_packet_state(&outer, tex2, 1, 128);
    outer.color[3] = color2;
    outer.color[2] = color2;
    outer.color[1] = color2;
    outer.color[0] = color2;
    outer.uv[1] = zero;
    outer.uv[3] = 1;
    outer.uv[7] = 1;
    outer.uv[5] = zero;
    outer.uv[2] = scroll;
    outer.uv[6] = scroll + 1;
    outer.uv[0] = scroll;
    outer.uv[4] = scroll + 1;

    FastVecSub(ray, points, g_camera_l00.pos);
    FastVecSub(tangent, next, points);
    FastVecCross(cross, tangent, ray);
    vec_scale_to_length(offset, cross, points[3]);
    FastVecAdd(core.vertex, points, offset);
    FastVecSub(&core.vertex[1], points, offset);
    FastVecScale(offset, offset, scale);
    FastVecAdd(outerPtr->vertex[0], points, offset);
    FastVecSub(&outer.vertex[1], points, offset);

    for (i = 1; i < count; i++) {
        float *point = points + i * 4;

        FastVecSub(ray, point, g_camera_l00.pos);
        FastVecSub(tangent, point, points + (i - 1) * 4);
        FastVecCross(cross, tangent, ray);
        vec_scale_to_length(offset, cross, point[3]);
        FastVecAdd(&core.vertex[2], point, offset);
        FastVecSub(&core.vertex[3], point, offset);
        FastVecScale(offset, offset, scale);
        FastVecAdd(&outer.vertex[2], point, offset);
        FastVecSub(&outer.vertex[3], point, offset);

        core.color[2] = core.color[3] = (color1 & 0xFFFFFF) |
            (FloatToInt(IntToFloat(alpha1) * (1 - IntToFloat(i) / IntToFloat(count))) << 24);
        outer.color[2] = outer.color[3] = (color2 & 0xFFFFFF) |
            (FloatToInt(IntToFloat(alpha2) * (1 - IntToFloat(i) / IntToFloat(count))) << 24);

        draw_world_quad(&core, 0, 0);
        draw_world_quad(&outer, 0, 0);

        qcopy(core.vertex, &core.vertex[2]);
        qcopy(&core.vertex[1], &core.vertex[3]);
        qcopy(outer.vertex, &outer.vertex[2]);
        qcopy(&outer.vertex[1], &outer.vertex[3]);
        core.color[0] = core.color[2];
        core.color[1] = core.color[3];
        outer.color[0] = outer.color[2];
        outer.color[1] = outer.color[3];
    }
}
