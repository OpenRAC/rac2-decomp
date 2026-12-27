#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/bobbing_spinning_object.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
#include "globals/snd_indexed_table.h"
#include "globals/explosion_spark_colors.h"

extern ExplosionSparkColors g_explosion_spark_colors, g_explosion_spark_end_colors;
extern float g_explosion_flash_template[];
extern int math_random_int_below(int);
extern char *part_spawn_firework_spark(void *, void *, int, int, float, int, int, float, int, int);
extern char *moby_spawn_template_effect(void *, void *, int, int);

extern float math_shortest_angle_delta (float x, int a1, float y);

extern unsigned int FloatToInt(float x);

extern void Fa5914967_FUN_00282F20(float *a, float *b, float c);

extern void matrix_from_basis_rows(float *, int);

extern void transform_vector(float *, float *, float *);

/* lot14 -- measured bodies with sizes recorded in the catalogue. */

extern void vec_clear_128(char *p);

extern float fast_arc_tan(float a, float b);

extern void euler_to_matrix(char *dst, char *src);

extern void multiply_matrix(char *a, char *b, char *c);

extern void euler_to_matrix_ee(char *dst, char *src);

extern float F500f9762_FUN_00283CE0(int index);

extern int F500f9762_FUN_00283CF0(float value);

extern void F500f9762_FUN_002A04B8(int first, char *a, char *b, char *c);

extern int g_moby_pool_start_l02 __attribute__((sda));

extern float math_random_float_range(float, float);

typedef __attribute__((mode(TI))) int V4_F904cc63b;

extern char *F904cc63b_FUN_002AD0B0(char *p);

extern void F904cc63b_FUN_00283410(V4_F904cc63b *dst, char *src);

extern void F904cc63b_FUN_00282CC0(V4_F904cc63b *dst, V4_F904cc63b *a, char *b);

extern void F904cc63b_FUN_00282CF0(V4_F904cc63b *dst, V4_F904cc63b *a, char *b);

extern void F904cc63b_FUN_00283698(V4_F904cc63b *dst, V4_F904cc63b *src);

extern void F904cc63b_FUN_00283098(V4_F904cc63b *dst, V4_F904cc63b *a, V4_F904cc63b *b);

/* Family 0e7bb6a8908d30dc -- 244 bytes, 28 placements (1 boot + 27 levels). */

extern char *F0e7bb6a8_FUN_002AD0B0(char *a);

extern void F0e7bb6a8_FUN_00283410(char *dst, char *src);

extern void F0e7bb6a8_FUN_00283698(char *dst, char *src);

extern void F0e7bb6a8_FUN_00282CF0(char *dst, char *a, char *b);

extern void F0e7bb6a8_FUN_002830C0(char *a, char *b, char *c);

extern void F0e7bb6a8_FUN_00283788(char *a, char *b, char *c);

extern void F0e7bb6a8_FUN_002AB6D8(char *a, char *b);

extern float FastAddRotations(float x);

extern float FastCos(float);

extern float FastSin(float);

extern float Fb5729173_FUN_00282E48(char *a, char *b);

extern float Fb5729173_FUN_00283248(float x, float y);

extern float Fb5729173_FUN_00283C80(float x, float y);

extern float Fb5729173_FUN_00282E80(char *a, char *b);

extern int Fb5729173_FUN_002ABB78(char *a);

extern void F10bf3d29_FUN_00283698(char *a, char *b);

extern void F10bf3d29_FUN_00283098(char *a, char *b, char *c);

/* Turns the angle at *angle toward target by at most max_step radians in one call. direction is
   passed to math_shortest_angle_delta to choose which way round to go. */
void StepAngleTowardTarget (float *angle, int direction, float target, float max_step)
{
  float step;

  step = math_shortest_angle_delta (target, direction, angle[0]);
  if (max_step < step)
    step = max_step;
  else if (step < -max_step)
    step = -max_step;
  step = ((float (*) (float x, float y))FastAddRotations) (angle[0], step);
  angle[0] = step;
  math_shortest_angle_delta (target, direction, step);
}

extern void math_update_spring_velocity(float *, float, float, float, float);
extern float math_fabs(float);

/* Moves the angle *position toward target with a spring-like velocity and snaps onto it when
   close (within 1% of limit). Direction 2 picks the turning direction from the signs of target
   and position. Returns the remaining difference, or 0 after snapping. */
float math_approach_with_velocity(float *position, float target, float *velocity,
                   float acceleration, float damping, float limit, int direction)
{
    float delta;
    float remaining;
    if (direction == 2) {
        if ((target > 0.0f && *position < 0.0f) ||
            (target < 0.0f && *position > 0.0f)) {
            direction = 1;
            if (target < 0.0f) direction = -1;
        } else direction = 0;
    }
    delta = math_shortest_angle_delta(target, direction, *position);
    math_update_spring_velocity(velocity, delta, acceleration, damping, limit);
    delta = ((float (*) (float x, float y))FastAddRotations)(*position, *velocity);
    *position = delta;
    remaining = math_shortest_angle_delta(target, direction, delta);
    if (math_fabs(remaining) < limit * 0.01f) {
        *position = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return remaining;
}

/* Packs four color components in the 0..1 range into one word of bytes, red in the low byte and
   alpha in the high byte. */
int gfx_pack_color_floats(float r, float g, float b, float a)
{
    unsigned int red = FloatToInt(r * 255.0f) & 0xff;
    unsigned int green = FloatToInt(g * 255.0f) & 0xff;
    unsigned int blue = FloatToInt(b * 255.0f) & 0xff;
    unsigned int alpha = FloatToInt(a * 255.0f) & 0xff;
    unsigned int packed = red;

    packed |= green << 8;
    packed |= blue << 16;
    packed |= alpha << 24;
    return packed;
}

/* Swaps pairs of three words as selected by mask: bit 0 swaps the first two, bit 1 the last two,
   bit 2 the first and last, applied in that order. */
void swap_color_channel_words(int *first, int *second, int *third, int mask) {
    int x, y;
    if (mask & 1) { x = *second; y = *first; *first = x; *second = y; }
    if (mask & 2) { x = *third; y = *second; *second = x; *third = y; }
    if (mask & 4) { x = *first; y = *third; *third = x; *first = y; }
}

/* Scales four float arguments by 255, converts each through the same routine, masks each result to a byte and packs the four bytes into one word, low byte first. */

/* Shuffles the red, green and blue parts of a packed color according to a mask and keeps the alpha part. */
int gfx_swap_packed_color_channels(unsigned int color, int mask)
{
    int tmp[3];
    int mid;
    unsigned int alpha;
    int result;

    if (mask == 0)
        return color;

    tmp[0] = color & 0xFF;
    mid = color & 0xFF00;
    tmp[1] = mid >> 8;
    tmp[2] = (color >> 16) & 0xFF;
    alpha = color >> 24;
    swap_color_channel_words(tmp, tmp + 1, tmp + 2, mask);
    result = alpha << 24;
    result |= tmp[2] << 16;
    result |= tmp[1] << 8;
    result |= tmp[0];
    return result;
}

/* Makes each of the three columns of a matrix have length one. */
void mat_normalize_columns(float (*matrix)[4])
{
    int column;
    int i;
    float vec[4];

    for (column = 0; column < 3; column++) {
        vec[3] = 0.0f;
        for (i = 0; i < 3; i++)
            vec[i] = matrix[i][column];
        Fa5914967_FUN_00282F20(vec, vec, 1.0f);
        for (i = 0; i < 3; i++)
            matrix[i][column] = vec[i];
    }
}

/* Returns one component (chosen by index) of the offset from origin to point, expressed in the
   local axes of the given rotation matrix. */
float mat_get_product_element(int origin, int matrix, int point, int index)
{
	float workspace[24];
	float *local = workspace + 4;

	FastVecSub(workspace, point, origin);
	matrix_from_basis_rows(workspace + 8, matrix);
	transform_vector(local, workspace, workspace + 8);
	return local[index];
}

extern void vec_scale_to_length(float *, float *, float);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);

/* Writes to out the vector minus amount times its component along axis. An amount of 1 flattens
   it onto the plane across the axis, 2 reflects it. */
void vec_add_along_axis(float *out, float *vector, float *axis, float amount)
{
    float along_axis[4];
    float unit_axis[4];
    float dot;
    vec_scale_to_length(unit_axis, axis, 1.0f);
    dot = FastVecDot(unit_axis, vector);
    FastVecScale(along_axis, unit_axis, dot * amount);
    FastVecSub(out, vector, along_axis);
}

/* Returns the first value stored in the object's private data, or 0 if it has none. */
TargetInfo *moby_get_target_info(Moby *moby) {
 if(moby==0) return 0;
 if((moby->flags&0x20)!=0) return (((s32 *)moby->pvars))[0];
 return 0;
}

/* Returns the fifth value stored in the object's private data, or 0 if it has none. */
HitReaction *moby_get_hit_reaction(Moby *moby) {
 if(moby==0) return 0;
 if((moby->flags&0x20)!=0) return (((s32 *)moby->pvars))[4];
 return 0;
}

extern float math_random_angle(void);
extern int math_random_int_range(int, int);
extern void vec_build_spherical_offset(float *, float, float, float);

/* Spawns glowing sparks at up to 20 points scattered over a moby's shapes, each drifting in a
   random direction with base_velocity added and a slight upward push. */
void part_spawn_sparks_around_moby(void *moby, char *base_velocity, void *shape_mask)
{
    char points[320];
    float velocity[4];
    char *spawn_point;
    float *velocity_ptr;
    int remaining;
    int point_count;
    int first;
    float yaw;
    point_count = coll_scatter_points_in_shapes(moby, 20, points, shape_mask, 14.0f);
    if (point_count == 0)
        return;
    if (point_count > 0) {
        velocity_ptr = velocity;
        spawn_point = points;
        remaining = point_count;
        do {
            yaw = math_random_angle();
            vec_build_spherical_offset(velocity_ptr, PER_SEC(1.8f), yaw, math_random_angle());
            F904cc63b_FUN_00282CC0((V4_F904cc63b *)velocity_ptr, (V4_F904cc63b *)velocity_ptr, base_velocity);
            velocity[2] += PER_SEC(0.9f);
            first = math_random_int_range(20, 35);
            part_spawn_scaling(spawn_point, velocity_ptr, 0x7000A0FF, 255, first, 30, math_random_int_range(40, 60), 1);
            spawn_point += 16;
        } while (--remaining != 0);
    }
}

extern void copy_matrix_rotation(void *, void *);
extern void mat_to_quaternion(void *, void *);
extern void copy_matrix3x4(void *, void *);

/* Converts the rotation part of matrix into a quaternion in quaternion, then writes the working
   copy used for that back over matrix. */
void mat_transform_via_copy(void *quaternion, void *matrix) {
    unsigned char copy[0x40];
    copy_matrix_rotation(copy, matrix);
    mat_to_quaternion(quaternion, copy);
    copy_matrix3x4(matrix, copy);
}

/* Copies the 8 bytes at offset 0x38 of the hero's moby into the same place in another moby. */
void moby_copy_hero_light(Moby *moby) {
    Moby *hero_moby = g_hero.moby;
    moby->light = hero_moby->light;
}

/* Vector / Quaternion aliases used in Wrench headers */
typedef struct vec4f {
    float x;
    float y;
    float z;
    float w;
} vec4f;
typedef vec4f quat;

/* Builds a rotation quaternion from an axis and an angle in radians: the axis times sin(angle /
   2), with cos(angle / 2) in the fourth slot. */
/* rac1-decomp src/game/moby/mobyutil.c: build_quaternion_from_axis_angle() */
void math_build_axis_angle_quat(float *quat, void *axis, float angle) {
    float half = angle * 0.5f;

    FastVecScale(quat, axis, FastSin(half));
    quat[3] = FastCos(half);
}

/* Splits a rotation matrix into three angles and writes them to angles (x, y, z), peeling off
   the z and then the y rotation before reading the x one. */
void mat_get_euler_angles(float *source, float *angles)
{
    VecQuad unrotate[4];
    float work[16];
    float step_angles[4];
    float angle_z, angle_y, angle_x;

    vec_copy(work, source);
    vec_copy(work + 4, source + 4);
    vec_copy(work + 8, source + 8);
    vec_copy(work + 0xC, source + 0xC);
    vec_clear_128((char *)(work + 12));
    work[15] = 1.0f;
    angle_z = fast_arc_tan(work[0], work[1]);
    step_angles[0] = 0.0f;
    step_angles[1] = 0.0f;
    step_angles[2] = -angle_z;
    euler_to_matrix((char *)unrotate, (char *)step_angles);
    multiply_matrix((char *)work, (char *)unrotate, (char *)work);
    angle_y = fast_arc_tan(work[0], -work[2]);
    step_angles[0] = 0.0f;
    step_angles[2] = 0.0f;
    step_angles[1] = -angle_y;
    euler_to_matrix_ee((char *)unrotate, (char *)step_angles);
    multiply_matrix((char *)work, (char *)unrotate, (char *)work);
    angle_x = fast_arc_tan(work[5], work[6]);
    angles[2] = angle_z;
    angles[1] = angle_y;
    angles[0] = angle_x;
    step_angles[1] = 0.0f;
    step_angles[0] = -angle_x;
    step_angles[2] = 0.0f;
}

/* Starts a flash of an object's light color. It does nothing while a flash is still fading in;
   if one is fading back out, it turns around at about the same brightness. Otherwise the current
   color is saved as the base. */
void gfx_start_color_fade(int owner, char *fade)
{
    ColorFade *state = fade;
    short old_timer = state->timer;
    unsigned short fade_in_frames;
    float fade_out_frames;
    int new_timer;

    if (old_timer != 0 && state->goes_back == 0)
        return;
    fade_in_frames = (unsigned short)state->in_frames;
    state->goes_back = 0;
    state->timer = fade_in_frames;
    if (old_timer != 0) {
        fade_out_frames = F500f9762_FUN_00283CE0(state->out_frames);
        new_timer = F500f9762_FUN_00283CF0((float)state->in_frames * ((float)old_timer / fade_out_frames));
        state->timer = (short)new_timer;
        if ((short)new_timer <= 0)
            state->timer = 1;
    } else {
        int red, green, blue;
        F500f9762_FUN_002A04B8(owner, (char *)&red, (char *)&green, (char *)&blue);
        state->normal[0] = (unsigned char)red;
        state->normal[1] = (unsigned char)green;
        state->normal[2] = (unsigned char)blue;
    }
}

extern int F500f9762_FUN_00282978(char *a0);

extern void F500f9762_FUN_002A0488(void *a, int b, int c, int d);

/* Advances a light color flash by one frame and sets the owner's color: first from the base
   color toward the target color, then back again. A target channel of 0 keeps that channel at
   its base value. */
void gfx_update_color_fade(void *owner, ColorFade *fade)
{
    int red, green, blue;
    float duration, blend;

    if (*(short *)fade == 0)
        return;

    if (F500f9762_FUN_00282978((char *)fade) != 0) {
        if (fade->goes_back != 0) {
            F500f9762_FUN_002A0488(owner, fade->normal[0], fade->normal[1], fade->normal[2]);
            return;
        }
        fade->goes_back = 1;
        *(short *)fade = (unsigned short)fade->out_frames;
    }

    if (fade->goes_back == 0) {
        duration = F500f9762_FUN_00283CE0(fade->in_frames);
        blend = (duration - (float)*(short *)fade) / duration;
        red = fade->color[0] ? F500f9762_FUN_00283CF0((float)fade->normal[0] + (float)(fade->color[0] - fade->normal[0]) * blend) : fade->normal[0];
        green = fade->color[1] ? F500f9762_FUN_00283CF0((float)fade->normal[1] + (float)(fade->color[1] - fade->normal[1]) * blend) : fade->normal[1];
        blue = fade->color[2] ? F500f9762_FUN_00283CF0((float)fade->normal[2] + (float)(fade->color[2] - fade->normal[2]) * blend) : fade->normal[2];
    } else {
        duration = F500f9762_FUN_00283CE0(fade->out_frames);
        blend = (duration - (float)*(short *)fade) / duration;
        red = fade->color[0] ? F500f9762_FUN_00283CF0((float)fade->color[0] + (float)(fade->normal[0] - fade->color[0]) * blend) : fade->normal[0];
        green = fade->color[1] ? F500f9762_FUN_00283CF0((float)fade->color[1] + (float)(fade->normal[1] - fade->color[1]) * blend) : fade->normal[1];
        blue = fade->color[2] ? F500f9762_FUN_00283CF0((float)fade->color[2] + (float)(fade->normal[2] - fade->color[2]) * blend) : fade->normal[2];
    }

    F500f9762_FUN_002A0488(owner, red, green, blue);
}

extern char *g_mobyTableBase __attribute__((sda));
extern char *g_mobyTableEnd __attribute__((sda));

/* Returns true if the pointer is a valid object in the object table and its class is one of a small group of classes. */
int moby_is_in_special_class_range(Moby *moby)
{
    if (moby != 0)
        goto check;
fail:
    return 0;
check:
    if ((unsigned int)moby < (unsigned int)g_mobyTableBase)
        goto fail;
    if ((unsigned int)g_mobyTableEnd < (unsigned int)moby)
        goto fail;
    return (unsigned int)((u16)moby->oclass - 500) < 41;
}

/* Creates an explosion at a position: three firework sparks and, if a moby is given, two
   shockwave rings and a sound. A nonzero effect_size also spawns a template effect of that size,
   using 13 when it is negative. */
void part_spawn_explosion_with_sparks(Moby *moby, void *position, int sound, float scale, float effect_size)
{
    float zero_velocity[4];
    ExplosionSparkColors color_choices, end_color_choices;
    float burst_speed, spark_size;
    int i, spark_life;
    int *color, *end_color;
    vec_clear_128((char *)zero_velocity);
    for (i=2;i>=0;i--) {
        burst_speed = math_random_float_range(8.0f,10.0f) * PER_SEC(1);
        spark_size = scale * 400000.0f;
        color_choices = g_explosion_spark_colors;
        end_color_choices = g_explosion_spark_end_colors;
        color = &color_choices.colors[math_random_int_below(6)];
        end_color = &end_color_choices.colors[math_random_int_below(6)];
        spark_life = math_random_int_range(15,20);
        part_spawn_firework_spark(position,zero_velocity,*color,*end_color,spark_size,spark_life,math_random_int_range(25,30),burst_speed*scale,0,0);
    }
    if (moby) {
        part_spawn_shockwave_ring(moby,position,zero_velocity,20,127,64,0,48,scale*4.0f);
        part_spawn_shockwave_ring(moby,position,zero_velocity,29,96,32,0,32,scale*3.0f);
        if (moby->state != 0xfe)
            if (moby->state != 0xfd)
                if (sound != -1) PlayMobySound(sound,0,moby);
    }
    if (effect_size != 0.0f) {
        if (effect_size > 0.0f) {
            g_explosion_flash_template[9]=effect_size;
            g_explosion_flash_template[10]=effect_size;
            g_explosion_flash_template[8]=effect_size;
        } else {
            g_explosion_flash_template[9]=13.0f;
            g_explosion_flash_template[10]=13.0f;
            g_explosion_flash_template[8]=13.0f;
        }
        moby_spawn_template_effect(g_explosion_flash_template,position,0,0);
    }
}

extern void vec_scale_to_length(float *, float *, float);
extern float FastVecLength(float *);
/* Shortens a vector to the given length if it is longer than that. */
void vec_clamp_length(float *vector, float max_length) { if (max_length < FastVecLength(vector)) vec_scale_to_length(vector, vector, max_length); }

extern int g_moby_pool_start_l02;

/* Adds a moby, stored as its slot number in the moby table, to a list whose first element is the
   count. Does nothing if it is already listed or the list is full. */
void AddMobyToIndexList(int moby, short *list, short capacity)
{
    int i;

    moby = (moby - g_moby_pool_start_l02) << 8 >> 16;
    for (i = 1; i <= list[0]; i++) {
        if (list[i] == moby) return;
    }
    if (list[0] < capacity) {
        list[0] = list[0] + 1;
        list[list[0]] = moby;
    }
}

/* Removes a moby from a count-prefixed list of moby slot numbers by moving the last entry into
   its place. */
void RemoveMobyFromIndexList(int moby, unsigned short *list)
{
    int i;

    for (i = 1; i <= (short)list[0]; i++) {
        if (g_moby_pool_start_l02 + ((short)list[i] << 8) == moby) {
            list[i] = list[(short)list[0]];
            list[0] = list[0] - 1;
            return;
        }
    }
}

/* Adds a separate random value between -scale and scale to each of a vector's three components. */
void vec_add_random_offset(float *vector, float scale)
{
    float min_offset = -scale;

    vector[0] = vector[0] + math_random_float_range(min_offset, scale);
    vector[1] = vector[1] + math_random_float_range(min_offset, scale);
    vector[2] = vector[2] + math_random_float_range(min_offset, scale);
}

extern Cuboid *g_cuboids __attribute__((sda));
extern void matrix_mul_vec3(char *, char *, char *);

/* Returns 1 if the point lies inside the cuboid with the given index, testing it in the cuboid's
   own space. An index of -1 is never inside. */
int IsPointInCuboid(void *point, int cuboid_index)
{
    float offset[4];
    float local_point[4];
    Cuboid *cuboid;

    if (cuboid_index != -1) {
        cuboid = &g_cuboids[cuboid_index];
        FastVecSub(offset, point, cuboid->position);
        offset[3] = 0.0f;
        matrix_mul_vec3((char *)local_point, (char *)offset, cuboid->inverse);
        if (local_point[0] >= -1.0f && local_point[0] <= 1.0f &&
            local_point[1] >= -1.0f && local_point[1] <= 1.0f &&
            local_point[2] >= -1.0f && local_point[2] <= 1.0f)
            return 1;
    }
    return 0;
}

extern Cuboid *g_spheres __attribute__((sda));

/* A box of the level (level_cuboids), or a place with a direction. */
typedef struct LevelCuboid {
    Vec4 axis[3]; /* 0x00 half of each side */
    Vec4 pos; /* 0x30 of its middle */
    u8 inverse[48]; /* 0x40 from a place in the level to one in the box */
    Vec4 rot; /* 0x70 */
} LevelCuboid;

/* Transforms a point by the record of its index and returns whether the result lies inside the unit sphere. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: is_point_in_sphere() */
int coll_is_point_inside_unit_sphere(void *pos, int number)
{
    float offset[4] __attribute__((aligned(16)));
    float in_shape[4] __attribute__((aligned(16)));
    LevelCuboid *shape;
    if (number >= 0) {
        shape = (char *)g_spheres + number * sizeof(LevelCuboid);
        FastVecSub(offset, pos, &shape->pos);
        offset[3] = 0;
        matrix_mul_vec3(in_shape, offset, shape->inverse);
        if (FastVecLength(in_shape) < 1.0f)
            return 1;
    }
    return 0;
}

typedef struct { int selected, reserved04, reserved08, count; } MatchRange;
extern MatchRange g_zone_selection;
extern float g_zone_test_vectors[][4];
extern int vec_fast_helper_f(void *, void *, void *);
/* Finds which saved zone contains the object, numbered from 1 with 0 for none, and returns
   whether that is the selected one. */
int moby_is_in_selected_zone(void *object)
{
    int zone = 0;
    int i;
    for (i = g_zone_selection.count - 1; i >= 0; i--) {
        if (vec_fast_helper_f(object, g_zone_test_vectors[i], g_zone_test_vectors[i + 2])) {
            zone = i + 1;
            break;
        }
    }
    return zone == g_zone_selection.selected;
}

extern void vec_scale_to_length(float *dst, float *src, float scale);
extern float square_root(float x);

/* Writes a vector of the given length along dir and puts sqrt(1 - length^2) in the fourth slot,
   as in a quaternion whose x, y, z part has that length. */
void vec_set_direction_with_complement(float *out, float *dir, float length) { vec_scale_to_length(out, dir, length); out[3] = square_root(1.0f - length * length); }

/* Returns the third value stored in the object's private data, or 0 if it has none. */
MobyRide *moby_get_ride(Moby *moby) {
 if(moby==0) return 0;
 if((moby->flags&0x20)==0) return 0;
 return (((s32 *)moby->pvars))[2];
}

/* Computes how far a point riding on a platform moby moves with it, using the movement record in
   the platform's private data, and writes the displacement to delta. Returns 0 and a zero
   displacement if there is no record. */
int moby_transform_point_by_attachment(char *unused, Moby *platform, char *point, char *delta)
{
    V4_F904cc63b delta_rotation[4];
    V4_F904cc63b moved[1];
    V4_F904cc63b previous_inverse[4];
    V4_F904cc63b previous_rotation[4];
    char *motion;

    motion = F904cc63b_FUN_002AD0B0(platform);
    if (motion == 0)
    {
        *(V4_F904cc63b *)delta = 0;
        return 0;
    }
    F904cc63b_FUN_00283410(delta_rotation, motion);
    F904cc63b_FUN_00282CC0(moved, (V4_F904cc63b *)point, motion + 16);
    F904cc63b_FUN_00282CF0(moved, moved, platform->position);
    if (*(int *)(motion + 0x3C) & 2)
    {
        F904cc63b_FUN_00283410(previous_rotation, motion + 32);
        F904cc63b_FUN_00283698(previous_inverse, previous_rotation);
        F904cc63b_FUN_00283098(moved, moved, previous_inverse);
        F904cc63b_FUN_00283098(moved, moved, (V4_F904cc63b *)platform->rot_rows);
    }
    else
    {
        F904cc63b_FUN_00283098(moved, moved, delta_rotation);
    }
    F904cc63b_FUN_00282CC0(moved, moved, platform->position);
    F904cc63b_FUN_00282CF0((V4_F904cc63b *)delta, moved, point);
    return 1;
}

/* Converts a world position and rotation angles into the local frame of a platform moby that has
   a movement record. Returns 0 without writing anything if it has none. */
int moby_get_attachment_rotation_angles(char *unused, Moby *platform, char *world_position, char *world_angles, char *local_position, char *local_angles)
{
    char inverse[64];
    char offset[16];
    char rotation[64];
    char *motion;

    motion = F0e7bb6a8_FUN_002AD0B0(platform);
    if (motion == 0)
        return 0;
    if (*(int *)(motion + 0x3C) & 0x40) {
        F0e7bb6a8_FUN_00283410(inverse, platform->rot);
        F0e7bb6a8_FUN_00283698(inverse, inverse);
    } else {
        F0e7bb6a8_FUN_00283698(inverse, platform->rot_rows);
    }
    F0e7bb6a8_FUN_00282CF0(offset, world_position, platform->position);
    F0e7bb6a8_FUN_002830C0(local_position, offset, inverse);
    F0e7bb6a8_FUN_00283410(rotation, world_angles);
    F0e7bb6a8_FUN_00283788(rotation, inverse, rotation);
    F0e7bb6a8_FUN_002AB6D8(rotation, local_angles);
    return 1;
}

extern u8 g_map_visited_flags[] __attribute__((sda));
extern int g_menu_entry_ids[];

/* Sets the byte flag of `index` once and, for indices below 0x15 and index 24, appends it to
   the 28-entry list. The sum over the set flags is never read: flow deletes it after the
   loop pass, which leaves retail's empty ascending loop. */
void moby_mark_flag_and_append_to_list(int index)
{
    int i;
    int j;
    int sum;
    int count;

    if (g_map_visited_flags[index] != 0)
        return;
    sum = 0;
    for (j = 0; j < 28; j++)
        if (g_map_visited_flags[j] != 0)
            sum += j;
    g_map_visited_flags[index] = 1;
    if (index >= 0x15 && index != 24)
        return;
    count = 0;
    for (i = 0; i < 28; i++)
        if (g_menu_entry_ids[i] != 0)
            count++;
    g_menu_entry_ids[count] = index;
}

/* Works out which kind slot an object belongs to from its class, or 255 if none matches. */
s32 moby_get_kind_slot(Moby *moby) {
    s32 i;

    switch (moby->oclass) {
    case 0xA66: /* moby class 2662 */
    case MOBY_CLASS_TARGET_SEEKING_PROJECTILE: /* moby class 2690 */
        return 0x29;
    case MOBY_CLASS_MINI_NUKE_PROJECTILE: /* Mini Nuke Projectile */
    case MOBY_CLASS_GRAVITY_BOMB_PROJECTILE: /* moby class 3300 */
    case MOBY_CLASS_BLAST: /* moby class 3301 */
        return 0x2A;
    case MOBY_CLASS_GUIDED_ROCKET: /* moby class 2170 */
        return 0x16;
    case MOBY_CLASS_HOMING_PROJECTILE: /* moby class 3329 */
        return 0x18;
    case 0xB2E: /* moby class 2862 */
        return 0x1D;
    case MOBY_CLASS_BOUNCING_SHOT: /* moby class 3684 */
    case MOBY_CLASS_BOUNCING_BLAST_PROJECTILE: /* moby class 3790 */
        return 0x25;
    case 0x5DA: /* moby class 1498 */
        return 0x1B;
    case MOBY_CLASS_MOVING_EFFECT_STATE: /* moby class 2473 */
    case MOBY_CLASS_THROWN_SHOT: /* moby class 2715 */
        return 0x1C;
    case MOBY_CLASS_SPIDER_BOT: /* Spider Bot */
    case MOBY_CLASS_TURRET_SPIDER_BOT: /* Turret Spider Bot */
        return 0x20;
    case MOBY_CLASS_BOMB: /* moby class 121 */
        return 0xC;
    case MOBY_CLASS_VISIBOMB_MISSILE: /* Visibomb Missile */
        return 0xE;
    }

    if (moby == g_hero.items[0].moby) {
        return g_hero.items[0].item_id;
    }
    if (moby->parent != 0 && moby->parent == g_hero.items[0].moby) {
        return g_hero.items[0].item_id;
    }
    for (i = 0; i < 0x38; i++) {
        WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
        s32 type = record->moby_class[0];

        if (moby->oclass == type) {
            return i;
        }
        if (moby->parent != 0 && moby->parent->oclass == type) {
            return i;
        }
    }
    return 0xFF;
}

extern int FastVectorToPackedChars(float *);

/* Scales a direction vector into the 0..255 range around 127 and packs it.
   The unit needs "-g -ffast-math": the two max.s words need the fast-math fold of
   the float ternary, and the two nops in front of the division need the line label
   that -g puts before it (config/cflags.txt). */
/* The packed word is delivered through out, as in RAC1's
   pack_vector_xyz_with_shared_scale. The final pack call leaves its value
   in v0, but the observed callers consume the output word, not that register. */
void vec_pack_to_word(float *direction, int *packed_out)
{
    float abs_x = math_fabs(direction[0]);
    float abs_y = math_fabs(direction[1]);
    float max_abs = math_fabs(direction[2]);
    float max_xy;
    float scale;
    int range_code;
    float biased[4];
    int packed;

    max_xy = (abs_x > abs_y) ? abs_x : abs_y;
    max_abs = (max_xy > max_abs) ? max_xy : max_abs;
    range_code = FloatToInt(max_abs * 158.73016f);
    range_code = (range_code < 256) ? range_code : 255;
    range_code = (range_code > 0) ? range_code : 1;
    biased[3] = (float)range_code;
    scale = 1.0f / ((float)range_code * 1.0e-04f);
    biased[0] = direction[0] * scale + 127.0f;
    biased[1] = direction[1] * scale + 127.0f;
    biased[2] = direction[2] * scale + 127.0f;
    packed = FastVectorToPackedChars(biased);
    *packed_out = packed;
    return;
}

extern float moby_get_anim_value(void *);
extern float math_round_to_decimal_places(int, float);
/* Returns true when the moby's animation value has reached mark but is less than one frame's
   step past it, so it probably fires once as the animation passes that point. */
int math_is_value_within_step(Moby *moby, float mark)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(moby));
    float overshoot = current - mark;
    float step = math_round_to_decimal_places(4, moby->anim_speed * moby->blend_rate);
    if (mark <= current)
        return overshoot < step;
    return 0;
}

/* Sets the light color of an object from a packed color. */
void moby_set_light_color(void *moby, int color) { extern void set_moby_color(void *, unsigned char, unsigned char, unsigned char); int blue = color >> 16; int green = color >> 8; set_moby_color(moby, (unsigned char)color, (unsigned char)green, (unsigned char)blue); }

extern void moby_detach_manipulator(char *list, unsigned char *node);
extern void AttachManipulator(char *a0, char *a1, unsigned char *a2);
extern void mat_build_rotation_from_angles(unsigned char *a0, unsigned char *a1);
extern float math_approach_with_velocity(float *position, float target, float *velocity,
                           float acceleration, float damping, float limit, int direction);

/* Eases a joint manipulator's rotation and scale toward the values requested this frame,
   attaching it to the moby's joint while it has something to do and detaching it once it is back
   at rest. The requests are cleared afterwards. */
void joint_turn_update(char *moby, JointTurn *manipulator, char *joint, float acceleration, float damping)
{
    Moby *attached_moby = manipulator->moby;
    float scale;

    if (attached_moby == 0) {
        manipulator->moby = moby;
    } else if (attached_moby != moby) {
        if (manipulator->manip.attached != 0 && (unsigned char)(char)attached_moby->state < 0x7F)
            moby_detach_manipulator(attached_moby, manipulator);
        manipulator->manip.attached = 0;
        manipulator->moby = moby;
    }
    if (manipulator->goal[0] == 0.0f && manipulator->goal[1] == 0.0f &&
        manipulator->goal[2] == 0.0f && manipulator->scale == 1.0f) {
        if (math_fabs(manipulator->rot[0]) < 0.005f && math_fabs(manipulator->rot[1]) < 0.005f &&
            math_fabs(manipulator->rot[2]) < 0.005f) {
            if (manipulator->manip.attached != 0)
                moby_detach_manipulator(moby, manipulator);
            return;
        }
    }
    math_approach_with_velocity(manipulator->rot, manipulator->goal[0], manipulator->velocity, acceleration, damping, 0.0f, 0);
    math_approach_with_velocity(&manipulator->rot[1], manipulator->goal[1], &manipulator->velocity[1], acceleration, damping, 0.0f, 0);
    math_approach_with_velocity(&manipulator->rot[2], manipulator->goal[2], &manipulator->velocity[2], acceleration, damping, 0.0f, 0);
    if (manipulator->manip.attached == 0)
        AttachManipulator(moby, joint, manipulator);
    mat_build_rotation_from_angles(manipulator->manip.quat.f, manipulator->rot);
    scale = manipulator->scale;
    manipulator->manip.scale.f[0] = scale;
    manipulator->manip.scale.f[1] = scale;
    manipulator->manip.scale.f[2] = scale;
    vec_clear_128(manipulator->goal);
    manipulator->scale = 1.0f;
}

/* Advances a bobbing phase by phase_step and applies sin(phase) * amplitude to the moby's
   height. With a positive base_height the height is set from it; otherwise the previous offset
   is removed and the new one added. */
void moby_bob(Moby *moby_words, BobbingSpinningObjectVars *phase, float *previous_offset,
                                        float amplitude, float phase_step, float base_height)
{
    if (base_height > 0.0f) {
        float new_phase = FastAddRotations(phase->phase);

        phase->phase = new_phase;
        moby_words->position[2] = FastSin(new_phase) * amplitude + base_height;
    } else {
        float new_phase = FastAddRotations(phase->phase);

        phase->phase = new_phase;
        moby_words->position[2] = moby_words->position[2] - *previous_offset;
        *previous_offset = FastSin(phase->phase) * amplitude;
        moby_words->position[2] = moby_words->position[2] + *previous_offset;
    }
}

/* Sets a moby's x and y rotation to a wobble of the given amplitude from two phase angles, then
   advances each phase by its step. */
void moby_wobble(Moby *moby_words, float *tilt_phase, Moby *turn_phase,
                                        float amplitude, float tilt_step, float turn_step)
{
    moby_words->rot[0] = amplitude * FastSin(*tilt_phase) * FastSin(turn_phase->bsphere[0]);
    moby_words->rot[1] = amplitude * FastSin(*tilt_phase) * FastCos(turn_phase->bsphere[0]);
    *tilt_phase = ((float (*)(float x, float y))FastAddRotations)(*tilt_phase, tilt_step);
    turn_phase->bsphere[0] = ((float (*)(float x, float y))FastAddRotations)(turn_phase->bsphere[0], turn_step);
}

/* Writes the vector of length radius pointing in the direction given by a yaw and a pitch angle. */
void vec_build_spherical_offset(float *out, float radius, float yaw, float pitch)
{
    out[0] = FastCos(yaw) * radius * FastCos(pitch);
    out[1] = FastSin(yaw) * radius * FastCos(pitch);
    out[2] = FastSin(pitch) * radius;
}

extern const SndIndexedTable g_snd_indexed_table;

extern void msg_box_show_short_text_id(int, int);

extern int ForceClaimNotice(int, int, int);

/* Plays the entry of the 21-entry table the clamped index picks; entry 3 goes through the
   other player. */
void snd_play_indexed(int index)
{
    SndIndexedTable sounds = g_snd_indexed_table;

    if (index < 0)
        index = 0;
    if (index > 20)
        index = 20;
    if (index == 3)
        msg_box_show_short_text_id(sounds.items[3], 0xF0);
    else
        ForceClaimNotice(8, sounds.items[index], 0xB4);
}

/* Scores a moby as a target seen from origin facing facing_yaw: distance * (1 + yaw error), plus
   8 for the special class range; lower is probably better. Sets *out_of_range if it is too far,
   too far off to the side, or too steeply above or below. */
float moby_measure_target_reach(char *origin, Moby *target, int *out_of_range,
                                       float facing_yaw, float max_distance, float max_yaw, float max_pitch)
{
    float pitch_limit = max_pitch;
    float yaw_limit = max_yaw;
    float yaw_error;
    float score = max_distance;
    float distance;
    float horizontal_distance;
    float pitch;

    *out_of_range = 0;
    distance = Fb5729173_FUN_00282E48(origin, target->position);
    if (score < distance) {
        *out_of_range = 1;
    }

    /* From here the same variable is reused: zero for the limit test, then the returned score. */
    score = 0.0f;
    yaw_error = Fb5729173_FUN_00283C80(Fb5729173_FUN_00283248(target->position[0] - ((float *)origin)[0],
                             target->position[1] - ((float *)origin)[1]), facing_yaw);
    horizontal_distance = Fb5729173_FUN_00282E80(origin, target->position);
    pitch = Fb5729173_FUN_00283C80(Fb5729173_FUN_00283248(horizontal_distance, target->position[2] - ((float *)origin)[2]), 0.0f);

    if (score < yaw_limit) {
        if (yaw_limit < yaw_error) {
            *out_of_range = 1;
        }
    }
    if (0.0f < pitch_limit) {
        if (pitch_limit < pitch) {
            *out_of_range = 1;
        }
    }

    score = distance + yaw_error * distance;
    if (Fb5729173_FUN_002ABB78(target) != 0) {
        score = score + 8.0f;
    }
    return score;
}

/* Rotates the offset (x, y, z) by the object's matrix and adds the result to out. */
void vec_add_transformed_point(float x, float y, float z, Moby *object, char *out)
{
    float offset[3];
    offset[0] = x;
    offset[1] = y;
    offset[2] = z;
    F10bf3d29_FUN_00283098((char *)offset, (char *)offset, object->rot_rows);
    F904cc63b_FUN_00282CC0((V4_F904cc63b *)out, (V4_F904cc63b *)out, (char *)offset);
}

/* Transforms a vector by the given matrix, or, when there is none, by the inverse of the
   object's rotation so that it ends up in the object's local axes. */
void vec_transform_by_object_or_given(Moby *object, char *out, char *vector, char *matrix)
{
    char inverse[64];

    if (matrix == 0) {
        F10bf3d29_FUN_00283698(inverse, object->rot_rows);
        F10bf3d29_FUN_00283098(out, vector, inverse);
    } else {
        F10bf3d29_FUN_00283098(out, vector, matrix);
    }
}

extern void vec_set_length_xy(char *, char *, float);
extern void matrix_mul_vec3(char *, char *, char *);

/* Takes a vector into local axes, resizes it to the given length and rotates it back by the
   object's matrix. */
void vec_transform_and_scale(Moby *object, char *out, char *vector, char *matrix, float length)
{
    vec_transform_by_object_or_given(object, out, vector, matrix);
    vec_set_length_xy(out, out, length);
    matrix_mul_vec3(out, out, object->rot_rows);
}

/* Takes a vector into local axes, replaces its local z with the given value and rotates it back
   by the object's matrix. */
void vec_transform_and_set_height(Moby *object, char *out, char *vector, char *matrix, float z)
{
    vec_transform_by_object_or_given(object, out, vector, matrix);
    *(float *)(out + 8) = z;
    matrix_mul_vec3(out, out, object->rot_rows);
}
