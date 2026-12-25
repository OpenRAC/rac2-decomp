#include "structs/blast_effect.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "structs/world_quad.h"
#include "vector_math.h"

#define SPARK_COUNT 20

typedef int Quad __attribute__((mode(TI)));
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec16;

/* A moby that fades away. */
typedef struct {
    Moby *moby;
    int color; /* its colour without the fade: red, green, blue */
    int unk_08;
    float fade; /* 1 to 0 */
    void (*callback)(Moby *moby); /* called at the end */
    int unk_14[3];
} FadeEntry;

/* Two points that wobble around the ends of a lightning arc; they are worked out from three angles each. */
typedef struct {
    /* 0x00 */ float angles[3];
    /* 0x0C */ float angle_steps[3]; /* each frame */
    /* 0x18 */ float radii[3];
    /* 0x24 */ float angles_2[3];
    /* 0x30 */ float angle_steps_2[3];
    /* 0x3C */ float radii_2[3];
    /* 0x48 */ float unk_48[2];
    /* 0x50 */ float offset[4];
    /* 0x60 */ float offset_2[4];
    /* 0x70 */ float unk_70[4];
} ArcWave;

/* The names that end in a number are linker names, one for each unit that calls a function; each comment says which
   function it is. */
extern void func_002833F0_1(void *matrix, void *angles); /* euler_rotation_basis */
extern float func_00283198_1(float angle); /* math_fast_sin_or_cos_b, the sine */
extern void func_00282D30_2(void *out, void *vector, float scale); /* FastVecScale */
extern void func_00282D30_3(void *out, void *vector, float scale); /* FastVecScale */
extern float func_00283B98_2(float a, float b); /* FastAddRotations */
extern float func_00283B98_3(float a, float b); /* FastAddRotations */
extern void func_00282CF0_9(void *out, void *a, void *b); /* FastVecSub */
extern void func_00282CC0_15(void *out, void *a, void *b); /* FastVecAdd */
extern int func_002A7820_2(int low, int high); /* math_random_int_range */
extern float func_002A7878_5(float low, float high); /* math_random_float_range */
extern float func_002A7940_2(void); /* math_random_angle */
extern Particle *func_002C16C0_1(void *position, void *velocity, int life, int alpha, unsigned rgb, int spin_speed,
                                 float size, float size_step, float velocity_scale, float up_speed,
                                 float carry); /* part_spawn_burst */
extern int func_001163B0(void); /* rand */
extern void ref_L00_003E4948_00(void); /* not known */
extern void ref_L00_003E5340_00(void *position, void *velocity, int life, int mode,
                                int flag); /* part_spawn_spinning_debris (assumed) */
/* Draws a sprite (assumed). */
extern void ref_L00_003E6F48_01(void *position, float size, int color, int alpha, int texture, float angle,
                                int unk_kind, float unk_offset);

extern int D_L00_001B2B50_1 __attribute__((sda)); /* g_blast_effect_records, as a number */
extern int D_L00_001B05DC_1 __attribute__((sda)); /* g_mini_nuke_blast_moby */
extern int D_L00_001B05DC_2 __attribute__((sda)); /* the same */
extern char D_L00_001A8F20_1[] __attribute__((sda)); /* g_default_vector: 0, 0, 0 (assumed) */
extern char g_default_vector[] __attribute__((sda));
extern char *g_blast_owned_piece_pool __attribute__((sda)); /* BlastPiece[BLAST_PIECE_COUNT] */
extern FadeEntry g_fading_moby_list[];
extern char g_hero_state_block[]; /* up (assumed) */
extern char g_camera_l00_position[];
extern unsigned char *g_effect_param_pointer_b; /* a picture */
extern u8 *g_effect_definitions[]; /* the pictures of each PARTICLE_* type */

extern int moby_is_in_special_class_range(Moby *moby);
extern float *moby_get_private_value_0(Moby *moby);
extern void set_moby_color(Moby *moby, int red, int green, int blue);
/* The angle of a direction. */
/* Divides a vector by a number. */
extern void vec_fast_divide_helper(void *out, void *vector, float divisor);
/* Counts a timer down; not 0 when it has run out (assumed). */
extern int math_fast_float_d(void *timer);
extern void gfx_draw_billboard_quad(void *position, int texture, int color, int kind, float scale, float offset,
                                    float angle);
extern void *AllocateOwnedEffectParticle(BlastRecord *record, int kind, float unk_f12, float unk_f13, int position);
extern void part_update_owned_effect(BlastRecord *record);
extern void part_spawn_for_owned_pieces(BlastRecord *record);
/* KEPT: the order of the arguments in these prototypes is part of the bytes. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float size_factor_min, int spin_speed,
                                            void *velocity, float size_factor_max, float size, unsigned color,
                                            int carry);
extern Particle *part_spawn_burst(void *position, void *velocity, int life, int alpha, unsigned int rgb,
                                  int spin_speed, float size, float size_step, float velocity_scale,
                                  float up_speed, float carry);
extern Particle *part_spawn_gravity_fade(void *position, void *velocity, int life, unsigned int color,
                                         int spin_speed, int start_alpha, int end_alpha, float start_size,
                                         float end_size, float gravity, int position_w);

/* Makes a cloud of 20 grey puffs and 20 white glows that fly to the side where the camera is, with a flash in the
   middle when has_flash is 1. */
void part_l00_spawn_spark_burst_3(float *position, int unused, int has_flash)
{
    float to_camera[4], velocity[4], point[4];
    float camera_yaw, size, speed, pitch, yaw;
    int spin_speed, i, spin;
    Particle *particle;
    FadingPuff *puff;

    FastVecSub(to_camera, g_camera_l00_position, position);
    camera_yaw = mat_fast_helper_a(to_camera[0], to_camera[1]);
    for (i = SPARK_COUNT - 1; i >= 0; i--) {
        FastVecScale(velocity, g_hero_state_block, -(math_random_float_range(0.2f, 3.0f) * 0.016666668f));
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.3f, 0.75f) * PARTICLE_SIZE_ONE;
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.2f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.2f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle(point, 0.0f, 1.0f, spin_speed, velocity, 1.01f, size, 0x7F202020, 1);
        if (particle) {
            particle->blend = PARTICLE_BLENDS;
            particle->timer = 90;
            puff = (FadingPuff *)particle->data;
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
            puff->fade_in_time = IntToFloat(5);
            puff->state = PUFF_FADES_IN_TO_MAX;
            puff->max_alpha = 48;
            puff->max_timer = particle->timer;
        }
        speed = math_random_float_range(1.0f, 2.0f);
        pitch = math_random_float_range(0.0f, 1.3962636f);
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, 1.3962636f));
        vec_build_spherical_offset(velocity, speed * 0.016666668f, yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.1f);
        func_002C16C0_1(point, velocity, 30, 127, 0x7F7F7F, spin_speed,
                        math_random_float_range(0.1f, 0.5f) * PARTICLE_SIZE_ONE, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (has_flash == 1) {
        Particle *flash;

        size = 2.5f * PARTICLE_SIZE_ONE;
        spin = math_random_int_below(255);
        flash = func_002C16C0_1(position, D_L00_001A8F20_1, 5, 127, 0x207080, spin, size, 0.0f, 1.0f, 0.0f, 1.0f);
        if (flash) {
            flash->texture = *g_effect_param_pointer_b;
        }
        flash = func_002C16C0_1(position, D_L00_001A8F20_1, 5, 127, 0x207080, (spin + 128) & 255, size, 0.0f, 1.0f,
                                0.0f, 1.0f);
        if (flash) {
            flash->texture = *g_effect_param_pointer_b;
        }
    }
}

/* Sprays 20 small white glows from a point to the side where the camera is. */
void part_spawn_small_spark_spray(float *position)
{
    float to_camera[4];
    float velocity[4];
    float point[4];
    float camera_yaw;
    float yaw;
    float speed;
    float pitch;
    float size_one;
    int spin_speed;
    int i;

    FastVecSub(to_camera, g_camera_l00_position, position);
    camera_yaw = mat_fast_helper_a(to_camera[0], to_camera[1]);

    for (i = SPARK_COUNT - 1; i >= 0; i--) {
        speed = math_random_float_range(0.25f, 0.5f);
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f); /* nothing uses this one */
        size_one = PARTICLE_SIZE_ONE;
        pitch = math_random_float_range(0.0f, 1.3962636f);
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, 1.3962636f));
        vec_build_spherical_offset(velocity, speed * 0.016666668f, yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.075f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.075f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.075f);
        part_spawn_burst(point, velocity, 15, 127, 0x7F7F7F, spin_speed,
                         math_random_float_range(0.05f, 0.2f) * size_one, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* Makes a moby pulsate: each axis is scaled between 0.2 and 0.5 by an angle of its own. */
void moby_update_color_scale(Moby *moby)
{
    float *vars; /* 1 to 3 are the three angles */
    float scale_x;
    float scale_y;
    float scale_z;

    vars = moby->pvars;
    func_002833F0_1(moby->rot_rows, moby->rot);
    scale_x = func_00283198_1(vars[1]) * 0.15f + 0.35000002f;
    scale_y = func_00283198_1(vars[2]) * 0.15f + 0.35000002f;
    scale_z = func_00283198_1(vars[3]) * 0.15f + 0.35000002f;
    func_00282D30_3(moby->rot_rows[0], moby->rot_rows[0], scale_x);
    func_00282D30_3(moby->rot_rows[1], moby->rot_rows[1], scale_y);
    func_00282D30_3(moby->rot_rows[2], moby->rot_rows[2], scale_z);
    vars[1] = func_00283B98_3(vars[1], 0.5f);
    vars[2] = func_00283B98_3(vars[2], 0.5f);
    vars[3] = func_00283B98_3(vars[3], 0.5f);
}

/* Whether a moby outside the special classes has a first value that is not above 0. If that value is its health, it is
   dead, not living (assumed). */
int coll_is_living_hittable_target(Moby *moby)
{
    float *health;

    if (moby_is_in_special_class_range(moby) != 0) {
        return 0;
    }
    health = moby_get_private_value_0(moby);
    if (health == 0) {
        return 0;
    }
    if (0.0f < *health) {
        return 0;
    }
    return 1;
}

/* Calls a helper and does nothing more. */
void blast_call_helper_no_args(void)
{
    ref_L00_003E4948_00();
}

/* What part_spawn_line_at_moby reads of the moby's own data. */
typedef struct {
    u8 unk_00[0x14];
    f32 position[3];
} LineVars;

/* Spawns nine glows, each with a large faint one around it, in a short line down from a place that the moby holds. */
void part_spawn_line_at_moby(Moby *moby)
{
    float origin[4];
    float back_offset[4];
    float up_step[4];
    float point[4];
    u8 **pictures;
    int spin_speed;
    Particle *particle;
    LineVars *vars;
    float size;
    int i;

    vars = moby->pvars;
    {
        float *start = vars->position;

        origin[0] = start[0];
        origin[1] = start[1];
        origin[2] = start[2];
    }
    origin[3] = 0.0f;
    FastVecScale(back_offset, moby->rot_rows[1], -0.1f);
    FastVecAdd(origin, origin, back_offset);
    FastVecScale(up_step, moby->rot_rows[2], 0.15f);
    FastVecAdd(origin, origin, up_step);
    FastVecScale(up_step, moby->rot_rows[2], -0.033333335f);
    pictures = g_effect_definitions;
    for (i = 8; i >= 0; i--) {
        point[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        spin_speed = math_random_int_below(255);
        size = 0.2f * PARTICLE_SIZE_ONE;
        part_spawn_gravity_fade(point, g_default_vector, 4, 0x808080, spin_speed, 127, 127, size, size, 0.0f, 1);
        size = 1.3f * PARTICLE_SIZE_ONE;
        particle = part_spawn_gravity_fade(origin, g_default_vector, 4, 0x406080, spin_speed, 16, 16, size, size,
                                           0.0f, 1);
        if (particle != 0) {
            particle->texture = *pictures[PARTICLE_SIZE_ALPHA_TWEEN];
        }
        FastVecAdd(origin, origin, up_step);
    }
}

/* Forgets the moby of the blast. */
void blast_clear_saved_pointer(void)
{
    D_L00_001B05DC_2 = 0;
}

/* Forgets the effect records and the moby of the blast. */
void blast_clear_state(void)
{
    D_L00_001B2B50_1 = 0;
    D_L00_001B05DC_1 = 0;
}

/* Throws out ten pieces of debris: one towards the camera, and nine at 15 to 75 degrees up from the moby, about a third
   of them in mode 1. */
void part_spawn_blast_sparks(Moby *moby, float *position)
{
    Vector to_camera, velocity, random;
    float distance;
    int divisor = 3; /* KEPT: as a variable, so that the compiler divides by a register */
    int i = 8;
    int mode;

    FastVecSub(to_camera, g_camera_l00_position, position);
    distance = FastVecLength(to_camera);
    *(Quad *)random = 0;
    random[0] = math_random_float_range(-1.0f, 1.0f);
    random[1] = math_random_float_range(-1.0f, 1.0f);
    random[2] = math_random_float_range(-1.0f, 1.0f);
    to_camera[2] += distance * 0.5f;
    *(Quad *)velocity = *(Quad *)random;
    vec_scale_to_length(velocity, velocity, distance * 0.0033333336f);
    vec_scale_to_length(to_camera, to_camera, (distance + distance) * 0.016666668f);
    FastVecAdd(velocity, velocity, to_camera);
    vec_fast_divide_helper(velocity, velocity, 0.16666667f);
    ref_L00_003E5340_00(position, velocity, math_random_int_range(60, 90), 0, 0);
    for (; i >= 0; i--) {
        float pitch, yaw, speed;

        mode = 0;
        pitch = math_random_float_range(0.26179942f, 1.308997f);
        yaw = math_random_angle();
        speed = math_random_float_range(8.0f, 12.0f);
        vec_build_spherical_offset(random, speed * 0.016666668f, yaw, pitch);
        random[2] += 0.050000004f;
        if ((func_001163B0() % divisor) == 0) {
            mode = 1;
        }
        matrix_mul_vec3(random, random, moby->rot_rows);
        ref_L00_003E5340_00(position, random, math_random_int_range(60, 90), mode, 0);
    }
}

/* Updates the blast record of this moby: it adds two sprites in about half of the frames until its time is up, moves
   its sprites and frees it when the last one is gone. */
void blast_update_effect_records(Moby *moby)
{
    BlastRecord *record;
    /* KEPT: from an int, which holds it in a register across the calls. */
    int zero = 0;
    float amount = (float)zero;
    int offset = 0;
    int i = BLAST_RECORD_COUNT - 1;

    do {
        i--;
        record = (BlastRecord *)(offset + (int)D_L00_001B2B50_1);
        if (record->owner == moby) {
            if (math_fast_float_d(&record->timer) != 0) {
                if (record->piece_count == 0) {
                    record->owner = 0;
                }
            } else if ((func_001163B0() & 1) == 0) {
                AllocateOwnedEffectParticle(record, 0, amount, amount, 0);
                AllocateOwnedEffectParticle(record, 0, amount, amount, 0);
            }
            part_update_owned_effect(record);
        }
        offset += sizeof(BlastRecord);
    } while (i >= 0);
}

/* Draws the sprites of the blast record of this moby. */
void blast_finish_effect_records(Moby *moby)
{
    BlastRecord *record;
    int i;
    int offset;

    offset = 0;
    i = BLAST_RECORD_COUNT - 1;
    do {
        i--;
        record = (BlastRecord *)(offset + (int)D_L00_001B2B50_1);
        if (record->owner == moby) {
            part_spawn_for_owned_pieces(record);
        }
        offset += sizeof(BlastRecord);
    } while (i >= 0);
}

/* Draws every sprite that belongs to a blast record. */
void part_spawn_for_owned_pieces(BlastRecord *record)
{
    BlastPiece *piece;
    int i;

    for (i = 0; i < BLAST_PIECE_COUNT; i++) {
        piece = (BlastPiece *)(i * sizeof(BlastPiece) + (int)g_blast_owned_piece_pool);
        if (piece->owner == record) {
            ref_L00_003E6F48_01(piece->position, piece->size, piece->color, piece->alpha, 46, piece->angle,
                                piece->unk_70, 0.25f);
        }
    }
}

/* Sets up a quad: two units wide and high, standing up, with the whole texture on it. */
void blast_reset_record(WorldQuad *quad)
{
    quad->clamp = 0;
    quad->uv[0][0] = 0.0f;
    quad->uv[0][1] = 0.0f;
    quad->uv[1][0] = 1.0f;
    quad->uv[1][1] = 0.0f;
    quad->uv[2][0] = 0.0f;
    quad->uv[2][1] = 1.0f;
    quad->uv[3][0] = 1.0f;
    quad->uv[3][1] = 1.0f;
    quad->corners[0][2] = -1.0f;
    quad->corners[1][2] = 1.0f;
    quad->corners[2][2] = -1.0f;
    quad->corners[3][2] = 1.0f;
    quad->corners[0][1] = -1.0f;
    quad->corners[2][1] = 1.0f;
    quad->corners[3][1] = 1.0f;
    quad->corners[0][0] = 0.0f;
    quad->corners[1][0] = 0.0f;
    quad->corners[2][0] = 0.0f;
    quad->corners[3][0] = 0.0f;
    quad->corners[0][3] = 1.0f;
    quad->corners[1][3] = 1.0f;
    quad->corners[2][3] = 1.0f;
    quad->tex1 = TEX1_SMOOTH;
    quad->corners[1][1] = -1.0f;
    quad->corners[3][3] = 1.0f;
}

/* Multiplies four vectors by a number. */
void vec_scale_four_b(float (*vectors)[4], float scale)
{
    func_00282D30_2(vectors[0], vectors[0], scale);
    func_00282D30_2(vectors[1], vectors[1], scale);
    func_00282D30_2(vectors[2], vectors[2], scale);
    func_00282D30_2(vectors[3], vectors[3], scale);
}

/* Does nothing. */
void blast_hook_empty(void)
{
}

/* Sets the alpha and the colour of a fading moby. The colour goes to its own from the given one. */
void moby_set_fading_alpha_color(int slot, int from_color)
{
    int color;
    int blue;

    g_fading_moby_list[slot].moby->alpha = FloatToInt(g_fading_moby_list[slot].fade * 96.0f);
    color = FastTweenColor(from_color, g_fading_moby_list[slot].color, g_fading_moby_list[slot].fade);
    blue = (color >> 16) & 0xFF;
    set_moby_color(g_fading_moby_list[slot].moby, color & 0xFF, (color >> 8) & 0xFF, blue);
}

/* A point on a smooth curve from start (t = 0) to end (t = 1), given the points before and after them. */
void math_interpolate_curve_point(float *out, float *start, float *end, float *previous, float *next, float t)
{
    float t_squared, t_cubed, cubic, square, slope;

    if (t == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (t == 1.0f) {
        qcopy(out, end);
        return;
    }
    t_squared = t * t;
    t_cubed = t_squared * t;

    cubic = (next[0] - end[0]) - (previous[0] - start[0]);
    square = (previous[0] - start[0]) - cubic;
    slope = end[0] - previous[0];
    out[0] = cubic * t_cubed + square * t_squared + slope * t + start[0];

    cubic = (next[1] - end[1]) - (previous[1] - start[1]);
    square = (previous[1] - start[1]) - cubic;
    slope = end[1] - previous[1];
    out[1] = cubic * t_cubed + square * t_squared + slope * t + start[1];

    cubic = (next[2] - end[2]) - (previous[2] - start[2]);
    square = (previous[2] - start[2]) - cubic;
    slope = end[2] - previous[2];
    out[2] = cubic * t_cubed + square * t_squared + slope * t + start[2];
    out[3] = 0.0f;
}

/* Turns the angles of each lightning arc wave and works out its two offsets. */
void part_update_wave_offsets(int unused, ArcWave *waves, int count)
{
    ArcWave *wave;
    int remaining;

    if (count <= 0) {
        return;
    }
    wave = waves;
    remaining = count;
    do {
        wave->angles[0] = func_00283B98_2(wave->angles[0], wave->angle_steps[0]);
        wave->angles[1] = func_00283B98_2(wave->angles[1], wave->angle_steps[1]);
        wave->angles[2] = func_00283B98_2(wave->angles[2], wave->angle_steps[2]);
        wave->angles_2[0] = func_00283B98_2(wave->angles_2[0], wave->angle_steps_2[0]);
        wave->angles_2[1] = func_00283B98_2(wave->angles_2[1], wave->angle_steps_2[1]);
        wave->angles_2[2] = func_00283B98_2(wave->angles_2[2], wave->angle_steps_2[2]);
        wave->offset[0] = math_fast_sin_or_cos_a(wave->angles[0]) * wave->radii[0];
        wave->offset[1] = math_fast_sin_or_cos_b(wave->angles[1]) * wave->radii[1];
        wave->offset[2] = -math_fast_sin_or_cos_b(wave->angles[2]) * wave->radii[2];
        wave->offset_2[0] = math_fast_sin_or_cos_a(wave->angles_2[0]) * wave->radii_2[0];
        wave->offset_2[1] = math_fast_sin_or_cos_b(wave->angles_2[1]) * wave->radii_2[1];
        wave->offset_2[2] = -math_fast_sin_or_cos_b(wave->angles_2[2]) * wave->radii_2[2];
        wave++;
    } while (--remaining != 0);
}

/* Sets points[count - 1] by going on in a straight line, with the same step, from the two points before it. */
void vec_extend_from_neighbours(Vec16 *points, int count)
{
    char step[16];

    func_00282CF0_9(step, &points[count - 2], &points[count - 3]);
    func_00282CC0_15(&points[count - 1], &points[count - 2], step);
}

/* Draws a flickering glow (texture 44): its angle is random, its alpha is between half of max_alpha and max_alpha, and
   its size between 1.5 and 2 times max_size. */
void part_spawn_random_effect(int unused, int position, int color, int max_alpha, float max_size)
{
    int alpha;
    float size;
    float angle;

    alpha = func_002A7820_2(max_alpha >> 1, max_alpha);
    color = color | (alpha << 24);
    size = func_002A7878_5(max_size * 0.75f, max_size);
    size = size + size;
    angle = func_002A7940_2();
    gfx_draw_billboard_quad((void *)position, 44, color, 1, size, 0.08f, angle);
}

/* Sets up a quad: four units wide and high, standing up, with the whole texture on it. The axes of the texture are the
   other way round than in blast_reset_record. */
void blast_reset_record_large(WorldQuad *quad)
{
    quad->clamp = 0;
    quad->uv[0][0] = 0.0f;
    quad->uv[1][0] = 0.0f;
    quad->uv[2][0] = 1.0f;
    quad->uv[3][0] = 1.0f;
    quad->uv[0][1] = 0.0f;
    quad->uv[1][1] = 1.0f;
    quad->uv[2][1] = 0.0f;
    quad->uv[3][1] = 1.0f;
    quad->corners[0][2] = -2.0f;
    quad->corners[1][2] = 2.0f;
    quad->corners[2][2] = -2.0f;
    quad->corners[3][2] = 2.0f;
    quad->corners[0][1] = -2.0f;
    quad->corners[2][1] = 2.0f;
    quad->corners[0][0] = 0.0f;
    quad->corners[1][0] = 0.0f;
    quad->corners[2][0] = 0.0f;
    quad->corners[3][0] = 0.0f;
    quad->corners[0][3] = 1.0f;
    quad->corners[1][3] = 1.0f;
    quad->corners[2][3] = 1.0f;
    quad->tex1 = TEX1_SMOOTH;
    quad->corners[1][1] = -2.0f;
    quad->corners[3][1] = 2.0f;
    quad->corners[3][3] = 1.0f;
}
