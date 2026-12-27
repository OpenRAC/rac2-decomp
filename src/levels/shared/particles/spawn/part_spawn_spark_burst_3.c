#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/homing_missile.h"
#include "structs/blast_effect.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "structs/world_quad.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/lancer.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"

extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

#define SPARK_COUNT 20

typedef float Vector[4] __attribute__((aligned(16)));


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
extern void cam_step_toward_goal_any(void); /* not known */
extern void *part_spawn_spinning_debris(void *position, void *velocity, int life, int mode,
                                int flag); /* part_spawn_spinning_debris (assumed) */
/* Draws a sprite (assumed). */
extern void gfx_draw_camera_facing_sprite_c_any(void *position, float size, int color, int alpha, int texture, float angle,
                                int unk_kind, float unk_offset);

extern int D_L00_001B2B50_1 __attribute__((sda)); /* g_blast_effect_records, as a number */
extern int D_L00_001B05DC_1 __attribute__((sda)); /* g_mini_nuke_blast_moby */
extern int D_L00_001B05DC_2 __attribute__((sda)); /* the same */
extern char D_L00_001A8F20_1[] __attribute__((sda)); /* g_zero_vector_l00: 0, 0, 0 (assumed) */
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char *g_blast_owned_piece_pool __attribute__((sda)); /* BlastPiece[BLAST_PIECE_COUNT] */
extern FadeEntry g_fading_moby_list[];
extern CameraSystem g_camera_l00;
extern unsigned char *g_part_tex_ground_effect_l00; /* a picture */
extern u8 *g_particle_texture_table_l00[]; /* the pictures of each PARTICLE_* type */

/* The angle of a direction. */
/* Divides a vector by a number. */
/* Counts a timer down; not 0 when it has run out (assumed). */
extern void part_update_owned_effect(BlastRecord *record);
extern void blast_draw_pieces(BlastRecord *record);
/* KEPT: the order of the arguments in these prototypes is part of the bytes. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float size_factor_min, float size_factor_max, int spin_speed, void *velocity, float size, unsigned color, int carry);

/* Makes a cloud of 20 grey puffs and 20 white glows that fly to the side where the camera is, with a flash in the
   middle when has_flash is 1. */
void part_spawn_spark_burst_3_l00(float *position, int unused, int has_flash)
{
    float to_camera[4], velocity[4], point[4];
    float camera_yaw, size, speed, pitch, yaw;
    int spin_speed, i, spin;
    Particle *particle;
    FadingPuff *puff;

    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);
    for (i = SPARK_COUNT - 1; i >= 0; i--) {
        FastVecScale(velocity, g_hero.gravity_dir, -(math_random_float_range(0.2f, 3.0f) * PER_SEC(1)));
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.3f, 0.75f) * PARTICLE_SIZE_ONE;
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.2f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.2f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle(point, 0.0f, 1.0f, 1.01f, spin_speed, velocity, size, 0x7F202020, 1);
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
        pitch = math_random_float_range(0.0f, DEG(80));
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(velocity, speed * PER_SEC(1), yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud(point, velocity, 30, 127, 0x7F7F7F, spin_speed,
                        math_random_float_range(0.1f, 0.5f) * PARTICLE_SIZE_ONE, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (has_flash == 1) {
        Particle *flash;

        size = 2.5f * PARTICLE_SIZE_ONE;
        spin = math_random_int_below(255);
        flash = part_spawn_cloud(position, D_L00_001A8F20_1, 5, 127, 0x207080, spin, size, 0.0f, 1.0f, 0.0f, 1.0f);
        if (flash) {
            flash->texture = *g_part_tex_ground_effect_l00;
        }
        flash = part_spawn_cloud(position, D_L00_001A8F20_1, 5, 127, 0x207080, (spin + 128) & 255, size, 0.0f, 1.0f,
                                0.0f, 1.0f);
        if (flash) {
            flash->texture = *g_part_tex_ground_effect_l00;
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

    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);

    for (i = SPARK_COUNT - 1; i >= 0; i--) {
        speed = math_random_float_range(0.25f, 0.5f);
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f); /* nothing uses this one */
        size_one = PARTICLE_SIZE_ONE;
        pitch = math_random_float_range(0.0f, DEG(80));
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(velocity, speed * PER_SEC(1), yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.075f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.075f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.075f);
        part_spawn_cloud(point, velocity, 15, 127, 0x7F7F7F, spin_speed,
                         math_random_float_range(0.05f, 0.2f) * size_one, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* Makes a moby pulsate: each axis is scaled between 0.2 and 0.5 by an angle of its own. */
void moby_update_pulsating_scale(Moby *moby)
{
    HomingMissileVars *vars; /* 1 to 3 are the three angles */
    float scale_x;
    float scale_y;
    float scale_z;

    vars = moby->pvars;
    euler_rotation_basis(moby->rot_rows, moby->rot);
    scale_x = FastSin(vars->spin_x) * 0.15f + PER_SEC(21);
    scale_y = FastSin(vars->spin_y) * 0.15f + PER_SEC(21);
    scale_z = FastSin(vars->spin_z) * 0.15f + PER_SEC(21);
    FastVecScale(moby->rot_rows[0], moby->rot_rows[0], scale_x);
    FastVecScale(moby->rot_rows[1], moby->rot_rows[1], scale_y);
    FastVecScale(moby->rot_rows[2], moby->rot_rows[2], scale_z);
    vars->spin_x = FastAddRotations(vars->spin_x, 0.5f);
    vars->spin_y = FastAddRotations(vars->spin_y, 0.5f);
    vars->spin_z = FastAddRotations(vars->spin_z, 0.5f);
}

/* Whether a moby outside the special classes has a first value that is not above 0. If that value is its health, it is
   dead, not living (assumed). */
int moby_is_health_empty(Moby *moby)
{
    TargetInfo *health;

    if (moby_is_in_special_class_range(moby) != 0) {
        return 0;
    }
    health = moby_get_target_info(moby);
    if ((float *)health == 0) {
        return 0;
    }
    if (0.0f < health->health) {
        return 0;
    }
    return 1;
}

/* Calls a helper and does nothing more. */
void blast_call_helper_no_args(void)
{
    cam_step_toward_goal_any();
}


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
    LancerVars *vars;
    float size;
    int i;

    vars = moby->pvars;
    {
        float *start = vars->values_14;

        origin[0] = start[0];
        origin[1] = start[1];
        origin[2] = start[2];
    }
    origin[3] = 0.0f;
    FastVecScale(back_offset, moby->rot_rows[1], -0.1f);
    FastVecAdd(origin, origin, back_offset);
    FastVecScale(up_step, moby->rot_rows[2], 0.15f);
    FastVecAdd(origin, origin, up_step);
    FastVecScale(up_step, moby->rot_rows[2], -PER_SEC(2));
    pictures = g_particle_texture_table_l00;
    for (i = 8; i >= 0; i--) {
        point[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        spin_speed = math_random_int_below(255);
        size = 0.2f * PARTICLE_SIZE_ONE;
        part_spawn_gravity_fade(point, &g_zero_vector_l00, 4, 0x808080, spin_speed, 127, 127, size, size, 0.0f, 1);
        size = 1.3f * PARTICLE_SIZE_ONE;
        particle = part_spawn_gravity_fade(origin, &g_zero_vector_l00, 4, 0x406080, spin_speed, 16, 16, size, size,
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

    FastVecSub(to_camera, g_camera_l00.pos, position);
    distance = FastVecLength(to_camera);
    *(VecQuad *)random = 0;
    random[0] = math_random_float_range(-1.0f, 1.0f);
    random[1] = math_random_float_range(-1.0f, 1.0f);
    random[2] = math_random_float_range(-1.0f, 1.0f);
    to_camera[2] += distance * 0.5f;
    vec_copy(velocity, random);
    vec_scale_to_length(velocity, velocity, distance * 0.0033333336f);
    vec_scale_to_length(to_camera, to_camera, (distance + distance) * PER_SEC(1));
    FastVecAdd(velocity, velocity, to_camera);
    clamp_vector_length(velocity, velocity, PER_SEC(10));
    part_spawn_spinning_debris(position, velocity, math_random_int_range(60, 90), 0, 0);
    for (; i >= 0; i--) {
        float pitch, yaw, speed;

        mode = 0;
        pitch = math_random_float_range(DEG_PER_SEC(900), DEG(75));
        yaw = math_random_angle();
        speed = math_random_float_range(8.0f, 12.0f);
        vec_build_spherical_offset(random, speed * PER_SEC(1), yaw, pitch);
        random[2] += PER_SEC(3);
        if ((rand() % divisor) == 0) {
            mode = 1;
        }
        matrix_mul_vec3(random, random, moby->rot_rows);
        part_spawn_spinning_debris(position, random, math_random_int_range(60, 90), mode, 0);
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
            if (fast_dec_word_timer(&record->timer) != 0) {
                if (record->piece_count == 0) {
                    record->owner = 0;
                }
            } else if ((rand() & 1) == 0) {
                AllocateOwnedEffectParticle(record, 0, amount, amount, 0);
                AllocateOwnedEffectParticle(record, 0, amount, amount, 0);
            }
            part_update_owned_effect(record);
        }
        offset += sizeof(BlastRecord);
    } while (i >= 0);
}

/* Draws the sprites of the blast record of this moby. */
void blast_draw_records(Moby *moby)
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
            blast_draw_pieces(record);
        }
        offset += sizeof(BlastRecord);
    } while (i >= 0);
}

/* Draws every sprite that belongs to a blast record. */
void blast_draw_pieces(BlastRecord *record)
{
    BlastPiece *piece;
    int i;

    for (i = 0; i < BLAST_PIECE_COUNT; i++) {
        piece = (BlastPiece *)(i * sizeof(BlastPiece) + (int)g_blast_owned_piece_pool);
        if (piece->owner == record) {
            gfx_draw_camera_facing_sprite_c_any(piece->position, piece->size, piece->color, piece->alpha, 46, piece->angle,
                                piece->unk_70, 0.25f);
        }
    }
}

/* Sets up a quad: two units wide and high, standing up, with the whole texture on it. */
void blast_reset_record(WorldQuad *quad)
{
    quad->clamp = GS_CLAMP_REPEAT;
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
    quad->tex1 = GS_TEX1_SMOOTH;
    quad->corners[1][1] = -1.0f;
    quad->corners[3][3] = 1.0f;
}

/* Multiplies four vectors by a number. */
void vec_scale_four_b(float (*vectors)[4], float scale)
{
    FastVecScale(vectors[0], vectors[0], scale);
    FastVecScale(vectors[1], vectors[1], scale);
    FastVecScale(vectors[2], vectors[2], scale);
    FastVecScale(vectors[3], vectors[3], scale);
}

/* Does nothing. */
void blast_hook_empty(void)
{
}

/* Sets the alpha and the colour of a fading moby. The colour goes to its own from the given one. */
void moby_set_fading_alpha_color(int slot, void *from_color)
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
        wave->angles[0] = FastAddRotations(wave->angles[0], wave->angle_steps[0]);
        wave->angles[1] = FastAddRotations(wave->angles[1], wave->angle_steps[1]);
        wave->angles[2] = FastAddRotations(wave->angles[2], wave->angle_steps[2]);
        wave->angles_2[0] = FastAddRotations(wave->angles_2[0], wave->angle_steps_2[0]);
        wave->angles_2[1] = FastAddRotations(wave->angles_2[1], wave->angle_steps_2[1]);
        wave->angles_2[2] = FastAddRotations(wave->angles_2[2], wave->angle_steps_2[2]);
        wave->offset[0] = FastCos(wave->angles[0]) * wave->radii[0];
        wave->offset[1] = FastSin(wave->angles[1]) * wave->radii[1];
        wave->offset[2] = -FastSin(wave->angles[2]) * wave->radii[2];
        wave->offset_2[0] = FastCos(wave->angles_2[0]) * wave->radii_2[0];
        wave->offset_2[1] = FastSin(wave->angles_2[1]) * wave->radii_2[1];
        wave->offset_2[2] = -FastSin(wave->angles_2[2]) * wave->radii_2[2];
        wave++;
    } while (--remaining != 0);
}

/* Sets points[count - 1] by going on in a straight line, with the same step, from the two points before it. */
void vec_extend_from_neighbours(Vec4f *points, int count)
{
    char step[16];

    FastVecSub(step, &points[count - 2], &points[count - 3]);
    FastVecAdd(&points[count - 1], &points[count - 2], step);
}

/* Draws a flickering glow (texture 44): its angle is random, its alpha is between half of max_alpha and max_alpha, and
   its size between 1.5 and 2 times max_size. */
void part_spawn_random_effect(struct Moby *unused, float *position, int color, int max_alpha, float max_size)
{
    int alpha;
    float size;
    float angle;

    alpha = math_random_int_range(max_alpha >> 1, max_alpha);
    color = color | (alpha << 24);
    size = math_random_float_range(max_size * 0.75f, max_size);
    size = size + size;
    angle = math_random_angle();
    gfx_draw_billboard_quad((void *)position, 44, color, 1, size, 0.08f, angle);
}

/* Sets up a quad: four units wide and high, standing up, with the whole texture on it. The axes of the texture are the
   other way round than in blast_reset_record. */
void blast_reset_record_large(WorldQuad *quad)
{
    quad->clamp = GS_CLAMP_REPEAT;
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
    quad->tex1 = GS_TEX1_SMOOTH;
    quad->corners[1][1] = -2.0f;
    quad->corners[3][1] = 2.0f;
    quad->corners[3][3] = 1.0f;
}
