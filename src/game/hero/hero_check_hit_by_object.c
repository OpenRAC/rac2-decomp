#include "common.h"
#include "structs/water_pool.h"
#include "structs/collision.h"
#include "structs/hero.h"
#include "units.h"
#include "structs/effect_record.h"
#include "pvars/falling_chunk.h"
#include "pvars/thrown_burst.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "globals/health_drain_slots.h"

#define RAC2_T_VEC16_FC936841D

extern CameraSystem g_camera;

extern void F8411efa9_FUN_00328CA8(char *pkt);

extern void F8411efa9_FUN_00328D30(char *pkt, float angle);

extern HealthDrainSlots g_health_l00_drain_slots[];

extern CollisionHit g_collision_hit;

extern char g_str_hero_hit_by_object_debug[];

extern void STUB_printf(const char *, ...);

extern char g_spark_records[];

extern char g_trail_sparkle_points_l00[][16];

#ifndef RAC2_T_VEC16_FC936841D
#endif

/* Finds the first matching object in the thirty resident records. */

/* Checks the player and records in the owner whether he can be hurt; if he can, raises his hit counter. */
void hero_check_hit_by_object(Moby *self)
{
    Moby *player = g_collision_hit.moby;
    ThrownBurstVars *vars = self->pvars;
    WaterControl *player_vars;
    if (player == 0)
        return;
    if (player->pclass->type != MOBY_TYPE_WATER)
        return;
    player_vars = player->pvars;
    if (player_vars != 0) {
        if (player_vars->freeze_timer == 0) {
            if (player_vars->is_frozen != 0) {
                player->command += 2;
                if (player->command >= 25) {
                    if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000)
                        snd_resume_music_stream();
                }
                if (player->group != MOBY_NO_GROUP)
                    moby_set_group_command(player->group, player->command);
            }
            vars->has_landed = 0;
        } else {
            vars->has_landed = 1;
        }
    } else {
        STUB_printf(g_str_hero_hit_by_object_debug, player->oclass);
    }
}

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x24];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 self;
} PartClaimSparkRecord;

/* Claims a free spark record for the owner and gives it a random direction. */
void part_claim_spark_record(Moby *self)
{
    char *record = g_spark_records;
    ThrownBurstVars *vars = self->pvars;
    int i;

    for (i = 0; i < 100; i++) {
        if (((PartClaimSparkRecord *)record)->self != 0) {
            record += 0x40;
            continue;
        }
        ((PartClaimSparkRecord *)record)->self = (int)self;
        ((PartClaimSparkRecord *)record)->unk_30 = 0;
        ((PartClaimSparkRecord *)record)->unk_00 = math_random_float_range(-1.0f, 1.0f);
        ((PartClaimSparkRecord *)record)->unk_04 = math_random_float_range(-1.0f, 1.0f);
        ((PartClaimSparkRecord *)record)->unk_08 = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length((float *)record, (float *)record, 0.1275f);
        vars->player++;
        break;
    }
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 *unk_24;
} PartUpdateOrbitingSparksSparkPos;

/* Moves the owner's spark records around it and frees each one after it has turned a full circle. */
void part_update_orbiting_sparks(Moby *owner)
{
    int table_addr = (int)g_spark_records;
    char *spark_pos = (char *)(table_addr + 0x10);
    char *spark_aux = (char *)(table_addr + 0x20);
    int left = 99;
    char *spark_base = (char *)table_addr;
    ThrownBurstVars *vars = owner->pvars;
    do {
        if (((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_24 == owner) {
            matrix_mul_vec3(spark_pos, spark_base, owner->rot_rows);
            vec_scale_to_length((float *)spark_aux, (float *)spark_pos, 1.0f);
            FastVecAdd(spark_pos, spark_pos, owner->position);
            ((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_20 += 0.6283186f;
            if (((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_20 >= 2 * PI) {
                *(int *)(spark_pos + 0x24) = 0;
                --vars->player;
            }
        }
        spark_base += 0x40;
        spark_aux += 0x40;
        spark_pos += 0x40;
    } while (--left >= 0);
}

/* Resets a drawing packet to a flat white square with default settings. */
void gfx_reset_draw_packet(WorldQuad *packet)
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

/* Scales the four corner vectors of a drawing packet. */
void gfx_scale_draw_packet_corners(char *packet, float scale)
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
} GfxDrawFacingSpriteDirection;

/* Draws a sprite at a position, facing the camera, with a given color, brightness, size and tilt. */
void gfx_draw_facing_sprite(float *pos, int color, int alpha, char *texture_id, void *blend_mode, GfxDrawFacingSpriteDirection *direction, float size, float roll)
{
    WorldQuad packet;
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    F8411efa9_FUN_00328CA8(&packet);
    texture_reg = GetEffectTextureDescriptor(texture_id);

    packet.colors[3] = color + (alpha << 24);
    packet.colors[2] = color + (alpha << 24);
    packet.colors[1] = color + (alpha << 24);
    packet.colors[0] = color + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture_reg;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = ((long long)blend_mode << 2) | 0x8000000040LL;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(*(float *)direction, direction->unk_04);
    rotation[1] = -fast_arc_tan(vec_length_xy(direction), direction->unk_08);
    rotation[0] = roll;

    euler_to_matrix(matrix, rotation);
    vec_scale_to_length(offset, direction, 0.025f);

    matrix[12] = pos[0] + offset[0];
    matrix[13] = pos[1] + offset[1];
    matrix[14] = pos[2] + offset[2];
    matrix[15] = 1.0f;

    F8411efa9_FUN_00328D30(&packet, size);
    draw_world_quad(&packet, matrix, 0);
}

/* gfx_draw_facing_sprite_near_cam follows gfx_draw_facing_sprite_copy below, after the helpers it declares. */

extern EffectRecord g_object_particles[300];

/* Updates the owner's particles: their color fades, they spin and drift, and each is freed when its time is up. */
void part_update_object_particles(Moby *owner) {
    EffectRecord *particles = g_object_particles;
    EffectRecord *particle;
    ThrownBurstVars *vars = owner->pvars;
    int i;
    float time_ratio;
    float half_value = 0.5f;

    for (i = 0; i < 300; i++) {
        particle = &particles[i];
        if (particle->owner != owner)
            continue;
        time_ratio = IntToFloat(particle->timer);
        time_ratio /= IntToFloat(particle->life);
        particle->alpha = FloatToInt((float)particle->max_alpha * time_ratio);
        particle->color = FastTweenColor(0, particle->start_color, time_ratio * half_value);
        particle->angle = FastAddRotations(particle->angle, particle->turn);
        particle->size += math_random_float_range(0.001f, 0.003f);
        FastVecAdd(particle, particle, &particle->velocity);
        FastVecScale(&particle->velocity, &particle->velocity, 0.99f);
        if (fast_dec_word_timer(&particle->timer)) {
            particle->owner = 0;
            vars->frames--;
        }
    }
}

/* Builds a 144-byte &packet, aims a quaternion at the shared 0x001B5200 vector from the
 * object's own position through three float helpers, writes the last matrix row from that
 * position, then dispatches the packet. */
void part_draw_object_particle(EffectRecord *self)
{
    WorldQuad packet;
    float matrix[16];
    float rotation[4];
    long long texture_reg;
    int color;

    F8411efa9_FUN_00328CA8(&packet);
    texture_reg = GetEffectTextureDescriptor(0x2E);

    packet.tex0 = texture_reg;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = ((long long)self->flags << 2) | 0x8000000040LL;
    color = self->color + (*(unsigned char *)&self->alpha << 24);
    packet.clamp = 0LL;
    packet.colors[3] = color;
    packet.colors[2] = color;
    packet.colors[1] = color;
    packet.colors[0] = color;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_camera.pos[0] - self->position[0],
                            g_camera.pos[1] - self->position[1]);
    rotation[1] = -fast_arc_tan(vec_distance_xy(self, g_camera.pos),
                             g_camera.pos[2] - self->position[2]);
    rotation[0] = self->angle;

    euler_to_matrix(matrix, rotation);

    matrix[12] = self->position[0];
    matrix[13] = self->position[1];
    matrix[14] = self->position[2];
    matrix[15] = 1.0f;

    F8411efa9_FUN_00328D30(&packet, self->size);
    draw_world_quad(&packet, matrix, 0);
}

/* Throws out 48 sparks from the object in random directions. */
void part_emit_spark_burst(Moby *self)
{
    float velocity[3];
    float angle;
    float speed;
    int i;
    int lifetime;
    int spark_type;

    for (i = 47; i >= 0; i--) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, PER_SEC(3));
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
        lifetime = math_random_int_range(90, 120);
        spark_type = math_random_int_below(2);
        part_spawn_water_drop(self->position, velocity, spark_type, lifetime);
    }
}

/* Format string for the missing-state message. */
extern char g_str_hero_under_falling_debug[];
/* Retail reads these two words with the assembler's lui/lw macro (the destination register
   as the address temporary): cc1 emits `lw reg,sym` for an sda symbol, and the assembler,
   with no small-data threshold here, expands it into lui/lw. */
extern int g_ripple_surfaces[] __attribute__((sda));
extern int g_ripple_surface_count[] __attribute__((sda));

/* Checks whether the player is under the falling object and, if so, hurts him or locks on to him. */
void hero_check_under_falling_object(Moby *self)
{
    Moby *hero_slot = g_collision_hit.moby;
    FallingChunkVars *vars = self->pvars;
    Moby *player;
    WaterControl *player_vars;
    WaterControl *player_vars2;
    float aux_vec[4];
    float ground_vec[4];
    int lock_mode;

    if (hero_slot == 0) {
        if (vars->lock_mode != 2)
            return;
    }
    lock_mode = vars->lock_mode;
    player = hero_slot;
    if (lock_mode == 2)
        player = vars->player;
    if (player->pclass->type == MOBY_TYPE_WATER) {
        player_vars = player->pvars;
        if (player_vars != 0) {
            if (player_vars->freeze_timer == 0) {
                *(int *)ground_vec = 0;
                if (lock_mode != 2)
                    SampleSurfaceHeightMap(ground_vec, aux_vec, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(ground_vec, aux_vec, vars->wave_position[0], vars->wave_position[1], vars->wave_position[2]);
                player_vars2 = player->pvars;
                if (self->position[2] > ground_vec[0] && player_vars2->wave_speed == 0.0f) {
                    vars->player = player;
                    vars->lock_mode = 2;
                    return;
                }
                if (player_vars->is_frozen == 0) {
                    RippleDisturb(g_ripple_surfaces[0], g_ripple_surface_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        player->command += 1;
                        if (player->command >= 25) {
                            if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (player->group != MOBY_NO_GROUP)
                            moby_set_group_command(player->group, player->command);
                    }
                }
                vars->has_burst = 0;
            } else {
                vars->has_burst = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, player->oclass);
        }
        vars->lock_mode = 1;
    } else {
        vars->lock_mode = 0;
    }
}

/* An empty function that does nothing. */
void moby_do_nothing(void)
{
}

/* Fills a table of 50 random direction vectors. */
void math_init_random_direction_table(void)
{
    int i;
    char *entry = g_trail_sparkle_points_l00;
    for (i = 49; i >= 0; i--) {
        float length = math_random_float_range(0.01f, 7.0f);
        float yaw = math_random_angle();
        float pitch = math_random_float_range(0.0f, PI);
        vec_build_spherical_offset(entry, length, yaw, pitch);
        FastVecAdd(entry, entry, g_hero.motion.body_center);
        entry += 16;
    }
}

/* part_claim_trail_node is a near miss: see nonmatching/game/func_0032AE30.c. */

/* Resets a drawing packet to a flat white square with default settings. */
void gfx_reset_draw_packet_copy(WorldQuad *packet)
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

/* Scales the four corner vectors of a drawing packet. */
void gfx_scale_draw_packet_corners_copy(char *packet, float scale)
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
} GfxDrawFacingSpritePos;

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B5200 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
void gfx_draw_facing_sprite_copy(GfxDrawFacingSpritePos *pos, int color, int alpha, char *texture_id, int blend_mode,
                   float size, float roll, float camera_shift)
{
    WorldQuad packet;
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    gfx_reset_draw_packet_copy(&packet);
    texture_reg = GetEffectTextureDescriptor(texture_id);

    packet.alpha = ((long long)blend_mode << 2) | 0x8000000040LL;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.colors[3] = color + (alpha << 24);
    packet.colors[2] = color + (alpha << 24);
    packet.colors[1] = color + (alpha << 24);
    packet.colors[0] = color + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture_reg;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_camera.pos[0] - *(float *)pos,
                            g_camera.pos[1] - pos->unk_04);
    rotation[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera.pos),
                             g_camera.pos[2] - pos->unk_08);
    rotation[0] = roll;

    euler_to_matrix(matrix, rotation);
    FastVecSub(offset, g_camera.pos, pos);
    vec_scale_to_length(offset, offset, camera_shift);

    matrix[12] = *(float *)pos + offset[0];
    matrix[13] = pos->unk_04 + offset[1];
    matrix[14] = pos->unk_08 + offset[2];
    matrix[15] = 1.0f;

    gfx_scale_draw_packet_corners_copy(&packet, size);
    draw_world_quad(&packet, matrix, 0);
}

/* Draws a sprite at a position, nudged toward the camera, with a given color, brightness, size and tilt. */
void gfx_draw_facing_sprite_near_cam(GfxDrawFacingSpritePos *pos, int color, int alpha, char *texture_id, int blend_mode,
                   float size, float roll, float camera_shift)
{
    WorldQuad packet;
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    gfx_reset_draw_packet(&packet);
    texture_reg = GetEffectTextureDescriptor(texture_id);

    packet.alpha = ((long long)blend_mode << 2) | 0x8000000040LL;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.colors[3] = color + (alpha << 24);
    packet.colors[2] = color + (alpha << 24);
    packet.colors[1] = color + (alpha << 24);
    packet.colors[0] = color + (alpha << 24);
    packet.clamp = 0LL;
    packet.tex0 = texture_reg;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_camera.pos[0] - *(float *)pos,
                            g_camera.pos[1] - pos->unk_04);
    rotation[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera.pos),
                             g_camera.pos[2] - pos->unk_08);
    rotation[0] = roll;

    euler_to_matrix(matrix, rotation);
    FastVecSub(offset, g_camera.pos, pos);
    vec_scale_to_length(offset, offset, camera_shift);

    matrix[12] = *(float *)pos + offset[0];
    matrix[13] = pos->unk_04 + offset[1];
    matrix[14] = pos->unk_08 + offset[2];
    matrix[15] = 1.0f;

    gfx_scale_draw_packet_corners(&packet, size);
    draw_world_quad(&packet, matrix, 0);
}

/* Adds one more point to a line by continuing it from the previous two points. */
void gfx_extend_line_by_one_point(Vec4f *points, int index)
{
    char step[16];

    FastVecSub(step, (char *)&points[index - 2], (char *)&points[index - 3]);
    FastVecAdd((char *)&points[index - 1], (char *)&points[index - 2], step);
}

/* finds the first matching object pointer in thirty resident32-byte records or returns-1 */
s32 part_find_effect_slot_by_object(void *object) {
    s32 result = -1;
    s32 index;
    for (index = 0; index < 30; index++) {
        if (g_health_l00_drain_slots[index].object == object) {
            result = index;
            break;
        }
    }
    return result;
}
