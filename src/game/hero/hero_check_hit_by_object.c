#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HeroCheckVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0xC];
    /* 0x38 */ s32 lock_mode;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ void *player;
    /* 0x4C */ u8 pad_4C[0x8];
    /* 0x54 */ s32 unk_54;
} HeroCheckVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PartVars {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} PartVars;

extern long long GetEffectTextureDescriptor(char *p);

extern float fast_arc_tan(float x, float y);

extern float vec_distance_xy(char *p, float *v);

extern void euler_to_matrix(float *matrix, float *quat);

extern void FastVecSub(float *off, float *v, char *p);

extern void draw_world_quad(char *pkt, float *matrix, int mode);


#define RAC2_T_VEC16_FC936841D

typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} BootAimVector;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec16;

typedef struct {
    u8 field00[0x14];
    void *field14;
    u8 field18[8];
} NativeObjectSearchRecord32;

extern BootAimVector g_active_camera;

extern void F2c74c194_FUN_00282D30(char *dst, char *src, float scale);

extern void F8411efa9_FUN_00328CA8(char *pkt);

extern long long F8411efa9_FUN_0027C878(char *p);

extern float F8411efa9_FUN_00283248(float x, float y);

extern float F8411efa9_FUN_00282E20(char *p);

extern void F8411efa9_FUN_00283410(float *matrix, float *quat);

extern void F8411efa9_FUN_00282F20(float *off, char *src, float scale);

extern void F8411efa9_FUN_00328D30(char *pkt, float angle);

extern void F8411efa9_FUN_00280B90(char *pkt, float *matrix, int mode);

extern float math_random_angle(void);

extern float func_002A7878_1(float a, float b);

extern float FastCos(float a);

extern float FastSin(float a);

extern int math_random_int_range(int a, int b);

extern int math_random_int_below(int a);

extern void *part_spawn_water_drop(char *p, float *q, int a, int b);

extern void Fc936841d_FUN_00282CF0(char *local, char *first, char *second);

extern void Fc936841d_FUN_00282CC0(char *target, char *first, char *local);

extern NativeObjectSearchRecord32 g_health_l00_drain_slots[];

extern unsigned char *g_hit_result[];

extern char g_music_state[];

extern char g_str_hero_hit_by_object_debug[];

extern int snd_resume_music_stream(void);

extern void moby_set_byte_on_group(int, int);

extern void STUB_printf(const char *, ...);

extern float math_random_float_range(float, float);

extern void vec_scale_to_length(float *, float *, float);

extern char g_spark_records[];

extern void matrix_mul_vec3(void *, void *, void *);

extern char g_random_direction_table[][16];

extern char g_zero_l00_vector[];

extern float math_random_float_range(float, float);

extern void vec_build_spherical_offset(void *, float, float, float);

extern void FastVecAdd(void *, void *, void *);

extern long long GetEffectTextureDescriptor(char *p);

extern float fast_arc_tan(float x, float y);

extern float vec_distance_xy(char *p, float *v);

extern void euler_to_matrix(float *matrix, float *quat);

extern void draw_world_quad(char *pkt, float *matrix, int mode);

#ifndef RAC2_T_VEC16_FC936841D
#endif

/* Finds the first matching object in the thirty resident records. */

/* func_00327038 is in 00327038-probe-g8.c. */

/* func_00327380 is in 00327038-ground-g8.c. */


/* func_00327A60 uses small data in 00327038-g8.c. */

/* func_00327B40 is in 00327038-push-g8.c. */

/* func_00327D08 is matched in 00327038-g8.c (-G8 small data). */

/* func_00327D50 is in 00327038-ring-g8.c. */


/* func_003281F0 is in 003281F0-g8.c. */

/* func_003285C0 is matched in its own unit, src/game/particles/part_spawn_flying_chunk_a.c (-frac2-qcopy -frac2-qcopy-barrier). */


/* Checks the player and records in the owner whether he can be hurt; if he can, raises his hit counter. */
void hero_check_hit_by_object(Moby *self)
{
    Moby *player = g_hit_result[0];
    HeroCheckVars *vars = self->pvars;
    unsigned char *player_vars;
    char *game_state;
    if (player == 0)
        return;
    if (player->pclass->type != 18)
        return;
    player_vars = player->pvars;
    if (player_vars != 0) {
        if (*(short *)(player_vars + 0x16) == 0) {
            if (player_vars[0x14] != 0) {
                player->unk_BC += 2;
                if (player->unk_BC >= 25) {
                    game_state = g_music_state;
                    if (*(short *)(game_state + 0x72) == 3 && *(short *)(game_state + 0x6C) < 6000)
                        snd_resume_music_stream();
                }
                if (player->group != MOBY_NO_GROUP)
                    moby_set_byte_on_group(player->group, player->unk_BC);
            }
            vars->unk_54 = 0;
        } else {
            vars->unk_54 = 1;
        }
    } else {
        STUB_printf(g_str_hero_hit_by_object_debug, player->oclass);
    }
}

/* Claims a free spark record for the owner and gives it a random direction. */
void part_claim_spark_record(Moby *self)
{
    char *record = g_spark_records;
    int *vars = self->pvars;
    int i;

    for (i = 0; i < 100; i++) {
        if (*(int *)(record + 0x34) != 0) {
            record += 0x40;
            continue;
        }
        *(int *)(record + 0x34) = (int)self;
        *(int *)(record + 0x30) = 0;
        *(float *)(record + 0x0) = math_random_float_range(-1.0f, 1.0f);
        *(float *)(record + 0x4) = math_random_float_range(-1.0f, 1.0f);
        *(float *)(record + 0x8) = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length((float *)record, (float *)record, 0.1275f);
        vars[0x48 / 4]++;
        break;
    }
}

/* Moves the owner's spark records around it and frees each one after it has turned a full circle. */
void part_update_orbiting_sparks(Moby *owner)
{
    int table_addr = (int)g_spark_records;
    char *spark_pos = (char *)(table_addr + 0x10);
    char *spark_aux = (char *)(table_addr + 0x20);
    int left = 99;
    char *spark_base = (char *)table_addr;
    PartVars *vars = owner->pvars;
    do {
        if (*(char **)(spark_pos + 0x24) == owner) {
            matrix_mul_vec3(spark_pos, spark_base, owner->rot_rows);
            vec_scale_to_length((float *)spark_aux, (float *)spark_pos, 1.0f);
            FastVecAdd(spark_pos, spark_pos, owner->position);
            *(float *)(spark_pos + 0x20) += 0.6283186078071594f;
            if (*(float *)(spark_pos + 0x20) >= 6.2831854820251465f) {
                *(int *)(spark_pos + 0x24) = 0;
                --vars->unk_48;
            }
        }
        spark_base += 0x40;
        spark_aux += 0x40;
        spark_pos += 0x40;
    } while (--left >= 0);
}

/* func_00328A20 is in 00328A20.c. */

/* func_00328B68 is in 00328A20.c. */

/* Resets a drawing packet to a flat white square with default settings. */
void gfx_reset_draw_packet(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -1.0f;
    *(float *)(packet + 24) = 1.0f;
    *(float *)(packet + 40) = -1.0f;
    *(float *)(packet + 56) = 1.0f;
    *(float *)(packet + 4) = -1.0f;
    *(float *)(packet + 36) = 1.0f;
    *(float *)(packet + 52) = 1.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(float *)(packet + 20) = -1.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* Scales the four corner vectors of a drawing packet. */
void gfx_scale_draw_packet_corners(char *packet, float scale)
{
    F2c74c194_FUN_00282D30(packet, packet, scale);
    F2c74c194_FUN_00282D30(packet + 16, packet + 16, scale);
    F2c74c194_FUN_00282D30(packet + 32, packet + 32, scale);
    F2c74c194_FUN_00282D30(packet + 48, packet + 48, scale);
}

/* Draws a sprite at a position, facing the camera, with a given color, brightness, size and tilt. */
void gfx_draw_facing_sprite(char *pos, int color, int alpha, char *texture_id, int blend_mode,
                                        char *direction, float size, float roll)
{
    char packet[144];
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    F8411efa9_FUN_00328CA8(packet);
    texture_reg = F8411efa9_FUN_0027C878(texture_id);

    *(int *)(packet + 76) = color + (alpha << 24);
    *(int *)(packet + 72) = color + (alpha << 24);
    *(int *)(packet + 68) = color + (alpha << 24);
    *(int *)(packet + 64) = color + (alpha << 24);
    *(long long *)(packet + 112) = 0LL;
    *(long long *)(packet + 120) = texture_reg;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(long long *)(packet + 136) = ((long long)blend_mode << 2) | 0x8000000040LL;

    rotation[3] = 0.0f;
    rotation[2] = F8411efa9_FUN_00283248(*(float *)(direction + 0), *(float *)(direction + 4));
    rotation[1] = -F8411efa9_FUN_00283248(F8411efa9_FUN_00282E20(direction), *(float *)(direction + 8));
    rotation[0] = roll;

    F8411efa9_FUN_00283410(matrix, rotation);
    F8411efa9_FUN_00282F20(offset, direction, 0.025f);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    F8411efa9_FUN_00328D30(packet, size);
    F8411efa9_FUN_00280B90(packet, matrix, 0);
}

/* func_00328F18 follows func_0032B3E0 below, after the helpers it declares. */

/* func_003290D0 is in 003290D0-particle.c. */

typedef struct {
    float v[4];
    float f10;
    float f14;
    float f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int pad2C;
    int f30;
    int f34;
    void *owner;
    int pad3C;
} F328Tail;

typedef struct {
    float m[4];
    F328Tail t;
} F328Particle;

typedef struct {
    char pad[0x4C];
    int count;
} F328Owner;

extern F328Particle g_object_particles[300];
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastTweenColor(float, int, int);
extern float FastAddRotations(float, float);
extern float math_random_float_range(float, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int fast_dec_word_timer(void *);

/* Updates the owner's particles: their color fades, they spin and drift, and each is freed when its time is up. */
void part_update_object_particles(Moby *owner) {
    F328Particle *particles = g_object_particles;
    F328Particle *particle;
    F328Owner *vars = owner->pvars;
    int i;
    float time_ratio;
    float half_value = 0.5f;

    for (i = 0; i < 300; i++) {
        particle = &particles[i];
        if (particle->t.owner != owner)
            continue;
        time_ratio = IntToFloat(particle->t.f30);
        time_ratio /= IntToFloat(particle->t.f34);
        particle->t.f28 = FloatToInt((float)particle->t.f24 * time_ratio);
        particle->t.f20 = FastTweenColor(time_ratio * half_value, 0, particle->t.f1C);
        particle->t.f14 = FastAddRotations(particle->t.f14, particle->t.f10);
        particle->t.f18 += math_random_float_range(0.001f, 0.003f);
        FastVecAdd(particle, particle, &particle->t);
        FastVecScale(&particle->t, &particle->t, 0.99f);
        if (fast_dec_word_timer(&particle->t.f30)) {
            particle->t.owner = 0;
            vars->count--;
        }
    }
}

/* func_00329488 is in 00327038-pool.c. */

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B5200 vector from the
 * object's own position through three float helpers, writes the last matrix row from that
 * position, then dispatches the packet. */
void part_draw_object_particle(char *self)
{
    char packet[144];
    float matrix[16];
    float rotation[4];
    long long texture_reg;
    int color;

    F8411efa9_FUN_00328CA8(packet);
    texture_reg = GetEffectTextureDescriptor((char *)0x2E);

    *(long long *)(packet + 0x78) = texture_reg;
    *(long long *)(packet + 0x80) = 280993940374112LL;
    *(long long *)(packet + 0x88) = ((long long)*(int *)(self + 0x3C) << 2) | 0x8000000040LL;
    color = *(int *)(self + 0x30) + (*(unsigned char *)(self + 0x38) << 24);
    *(long long *)(packet + 0x70) = 0LL;
    *(int *)(packet + 0x4C) = color;
    *(int *)(packet + 0x48) = color;
    *(int *)(packet + 0x44) = color;
    *(int *)(packet + 0x40) = color;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_active_camera.x_140 - *(float *)(self + 0),
                            g_active_camera.y_144 - *(float *)(self + 4));
    rotation[1] = -fast_arc_tan(vec_distance_xy(self, &g_active_camera.x_140),
                             g_active_camera.z_148 - *(float *)(self + 8));
    rotation[0] = *(float *)(self + 0x24);

    euler_to_matrix(matrix, rotation);

    matrix[12] = *(float *)(self + 0);
    matrix[13] = *(float *)(self + 4);
    matrix[14] = *(float *)(self + 8);
    matrix[15] = 1.0f;

    F8411efa9_FUN_00328D30(packet, *(float *)(self + 0x28));
    draw_world_quad(packet, matrix, 0);
}

/* func_00329768 uses small data in 00329768-g8.c. */



/* Per frame: scales the value one helper returns by the factor another helper returns, stores both scaled samples and a third sample into a three-float record, and hands the record to a setter with two selector results. */
/* Throws out 48 sparks from the object in random directions. */
void part_emit_spark_burst(char *self)
{
    float velocity[3];
    float angle;
    float speed;
    int i;
    int lifetime;
    int spark_type;

    for (i = 47; i >= 0; i--) {
        angle = math_random_angle();
        speed = func_002A7878_1(0.0f, 0.050000004f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = func_002A7878_1(0.050000004f, 1.0833334177732467651367e-01f);
        lifetime = math_random_int_range(90, 120);
        spark_type = math_random_int_below(2);
        part_spawn_water_drop(self + 16, velocity, spark_type, lifetime);
    }
}

/* Format string for the missing-state message. */
extern char g_str_hero_under_falling_debug[];
/* Retail reads these two words with the assembler's lui/lw macro (the destination register
   as the address temporary): cc1 emits `lw reg,sym` for an sda symbol, and the assembler,
   with no small-data threshold here, expands it into lui/lw. */
extern int g_surface_height_tiles[] __attribute__((sda));
extern int g_surface_box_count[] __attribute__((sda));

extern int SampleSurfaceHeightMap(float *, float *, float, float, float);
extern void RippleDisturb(int, int, int, float, float, float, float);
extern int stub_empty_30(void);

/* Checks whether the player is under the falling object and, if so, hurts him or locks on to him. */
void hero_check_under_falling_object(Moby *self)
{
    unsigned char *hero_slot = g_hit_result[0];
    HeroCheckVars *vars = self->pvars;
    Moby *player;
    unsigned char *player_vars;
    char *player_vars2;
    float aux_vec[4];
    float ground_vec[4];
    char *game_state;
    int lock_mode;

    if (hero_slot == 0) {
        if (vars->lock_mode != 2)
            return;
    }
    lock_mode = vars->lock_mode;
    player = hero_slot;
    if (lock_mode == 2)
        player = vars->player;
    if (player->pclass->type == 18) {
        player_vars = player->pvars;
        if (player_vars != 0) {
            if (*(short *)(player_vars + 0x16) == 0) {
                *(int *)&ground_vec[0] = 0;
                if (lock_mode != 2)
                    SampleSurfaceHeightMap(ground_vec, aux_vec, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(ground_vec, aux_vec, vars->unk_20, vars->unk_24, vars->unk_28);
                player_vars2 = player->pvars;
                if (self->position[2] > ground_vec[0] && *(float *)(player_vars2 + 0xC) == 0.0f) {
                    vars->player = player;
                    vars->lock_mode = 2;
                    return;
                }
                if (player_vars[0x14] == 0) {
                    RippleDisturb(g_surface_height_tiles[0], g_surface_box_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        player->unk_BC += 1;
                        if (player->unk_BC >= 25) {
                            game_state = g_music_state;
                            if (*(short *)(game_state + 0x72) == 3 && *(short *)(game_state + 0x6C) < 6000)
                                snd_resume_music_stream();
                        }
                        if (player->group != MOBY_NO_GROUP)
                            moby_set_byte_on_group(player->group, player->unk_BC);
                    }
                }
                vars->unk_44 = 0;
            } else {
                vars->unk_44 = 1;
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
    char *entry = (char *)g_random_direction_table;
    for (i = 49; i >= 0; i--) {
        float length = math_random_float_range(0.01f, 7.0f);
        float yaw = math_random_angle();
        float pitch = math_random_float_range(0.0f, 3.1415927f);
        vec_build_spherical_offset(entry, length, yaw, pitch);
        FastVecAdd(entry, entry, g_zero_l00_vector);
        entry += 16;
    }
}


/* func_0032ABC0 is matched in its own unit, 0032ABC0.c. */


/* func_0032AE30 is a near miss: see nonmatching/game/func_0032AE30.c. */

/* func_0032AE30 is in 0032AE30-qcopy.c. */



/* func_0032B190 is defined in 0032B190-dbg.c (-g). */

/* Resets a drawing packet to a flat white square with default settings. */
void gfx_reset_draw_packet_copy(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -1.0f;
    *(float *)(packet + 24) = 1.0f;
    *(float *)(packet + 40) = -1.0f;
    *(float *)(packet + 56) = 1.0f;
    *(float *)(packet + 4) = -1.0f;
    *(float *)(packet + 36) = 1.0f;
    *(float *)(packet + 52) = 1.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(float *)(packet + 20) = -1.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* Scales the four corner vectors of a drawing packet. */
void gfx_scale_draw_packet_corners_copy(char *packet, float scale)
{
    F2c74c194_FUN_00282D30(packet, packet, scale);
    F2c74c194_FUN_00282D30(packet + 16, packet + 16, scale);
    F2c74c194_FUN_00282D30(packet + 32, packet + 32, scale);
    F2c74c194_FUN_00282D30(packet + 48, packet + 48, scale);
}

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B5200 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
void gfx_draw_facing_sprite_copy(char *pos, int color, int alpha, char *texture_id, int blend_mode,
                   float size, float roll, float camera_shift)
{
    char packet[144];
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    gfx_reset_draw_packet_copy(packet);
    texture_reg = GetEffectTextureDescriptor(texture_id);

    *(long long *)(packet + 136) = ((long long)blend_mode << 2) | 0x8000000040LL;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(int *)(packet + 76) = color + (alpha << 24);
    *(int *)(packet + 72) = color + (alpha << 24);
    *(int *)(packet + 68) = color + (alpha << 24);
    *(int *)(packet + 64) = color + (alpha << 24);
    *(long long *)(packet + 112) = 0LL;
    *(long long *)(packet + 120) = texture_reg;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_active_camera.x_140 - *(float *)(pos + 0),
                            g_active_camera.y_144 - *(float *)(pos + 4));
    rotation[1] = -fast_arc_tan(vec_distance_xy(pos, &g_active_camera.x_140),
                             g_active_camera.z_148 - *(float *)(pos + 8));
    rotation[0] = roll;

    euler_to_matrix(matrix, rotation);
    FastVecSub(offset, &g_active_camera.x_140, pos);
    vec_scale_to_length(offset, offset, camera_shift);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    gfx_scale_draw_packet_corners_copy(packet, size);
    draw_world_quad(packet, matrix, 0);
}

/* Draws a sprite at a position, nudged toward the camera, with a given color, brightness, size and tilt. */
void gfx_draw_facing_sprite_near_cam(char *pos, int color, int alpha, char *texture_id, int blend_mode,
                   float size, float roll, float camera_shift)
{
    char packet[144];
    float matrix[16];
    float rotation[4];
    float offset[4];
    long long texture_reg;

    gfx_reset_draw_packet(packet);
    texture_reg = GetEffectTextureDescriptor(texture_id);

    *(long long *)(packet + 136) = ((long long)blend_mode << 2) | 0x8000000040LL;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(int *)(packet + 76) = color + (alpha << 24);
    *(int *)(packet + 72) = color + (alpha << 24);
    *(int *)(packet + 68) = color + (alpha << 24);
    *(int *)(packet + 64) = color + (alpha << 24);
    *(long long *)(packet + 112) = 0LL;
    *(long long *)(packet + 120) = texture_reg;

    rotation[3] = 0.0f;
    rotation[2] = fast_arc_tan(g_active_camera.x_140 - *(float *)(pos + 0),
                            g_active_camera.y_144 - *(float *)(pos + 4));
    rotation[1] = -fast_arc_tan(vec_distance_xy(pos, &g_active_camera.x_140),
                             g_active_camera.z_148 - *(float *)(pos + 8));
    rotation[0] = roll;

    euler_to_matrix(matrix, rotation);
    FastVecSub(offset, &g_active_camera.x_140, pos);
    vec_scale_to_length(offset, offset, camera_shift);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    gfx_scale_draw_packet_corners(packet, size);
    draw_world_quad(packet, matrix, 0);
}

/* func_0032B598 is in 0032B598-qcopy.c. */

/* func_0032B7D0 is in 0032B7D0-qcopy.c. */


/* func_0032BBF0 is defined in 00316BC8-qcopy.c. */

/* Adds one more point to a line by continuing it from the previous two points. */
void gfx_extend_line_by_one_point(Vec16 *points, int index)
{
    char step[16];

    Fc936841d_FUN_00282CF0(step, (char *)&points[index - 2], (char *)&points[index - 3]);
    Fc936841d_FUN_00282CC0((char *)&points[index - 1], (char *)&points[index - 2], step);
}

/* func_0032BE30 is defined in 0032BE30-beam.c. */

/* func_0032C2E8 is in 00327038-quads-g8.c. */


/* func_0032C700 is in 0032C700-explosion.c. */

/* func_0032CA40 uses small data in 00327038-explosion-g8.c. */


/* finds the first matching object pointer in thirty resident32-byte records or returns-1 */
s32 part_find_effect_slot_by_object(void *object) {
    s32 result = -1;
    s32 index;
    for (index = 0; index < 30; index++) {
        if (g_health_l00_drain_slots[index].field14 == object) {
            result = index;
            break;
        }
    }
    return result;
}

/* func_0032D758 is in 00327038-slot.c. */

/* func_0032DA58 is in 0032DA58-g8.c. */

/* func_0032DD40 is in 0032DD40-g8.c. */


/* func_0032E4F0 uses small data in 00327038-g8.c. */



