#include "common.h"
#include "units.h"
#include "structs/impact.h"
#include "pvars/bouncing_debris2.h"
#include "pvars/sweeping_laser.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/gameplay.h"

/* The campaign: call-bearing bodies reproduced by the reconstructed toolchain
   (2.9-ee + refined gas) -- sd saves in 8-byte slots,
   no sibcall, the s32 return prototype determines v0 versus v1, and || chains
   with a shared exit. Measurements and evidence: docs/build/compiler-notes.md. */

/* math_random_int_below : random draw bounded by the argument */
extern s32 rand(void);

extern f32 func_002A7940_5(void);

extern f32 func_002A7878_10(f32, f32);

extern void vec_build_spherical_offset(s32, f32, f32, f32);

extern float Fc3394786_FUN_002A7940(void);

extern float Fc3394786_FUN_00283180(float);

extern float Fc3394786_FUN_00283198(float);

extern f32 FastCos (f32);

typedef struct family_27f9_object {
    unsigned char reserved[248];
    float heading;
} family_27f9_object;

extern float F27f9be8e_FUN_00283BE0(float p, float x);

extern float F27f9be8e_FUN_00282C48(float t);

extern float F27f9be8e_FUN_00283B98(float x, float y);

/* The 16-byte store is written through a volatile quad pointer. Without the
   qualifier the compiler moves the quad store into the return's delay slot,
   which the retail build does not do; the qualifier is what keeps the store
   ahead of the return. The alternative idiom used by the RAC1 corpus is inline
   assembly, which the candidate gate refuses. */
/* The copy itself goes through a 128-bit integer type, not the aggregate:
   the reconstructed 2.9-ee compiler reaches lq/sq only through TImode (the
   aggregate path builds ld/sd pairs or a memcpy call). Same bytes as the
   retail (`lq $v0,0($a3); sq $v0,0($a0)`). */

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;

#ifndef RAC2_T_V4_F5621621C
#define RAC2_T_V4_F5621621C
#endif

extern float F5621621c_FUN_00283248(float a, float b);

extern float F5621621c_FUN_00283180(float a);

extern float F5621621c_FUN_00283198(float a);

extern void F5621621c_FUN_002A8E20(int v, void *rec);

#ifndef RAC2_T_VEC16_F5621621C
#define RAC2_T_VEC16_F5621621C
#endif

#ifndef RAC2_T_NODE_F5621621C
#define RAC2_T_NODE_F5621621C
typedef struct {
    char pad[16];
    float f16;
    float f20;
} Node;
#endif

#ifndef RAC2_T_REC_F5621621C
#define RAC2_T_REC_F5621621C
typedef struct {
    float f0;
    float f4;
    float f8;
    float f12;
    int i16;
    int i20;
    signed char b24;
    signed char b25;
    unsigned short h26;
    float f28;
    int i32;
} Rec_F5621621c;
#endif

extern float Ff454dd77_FUN_00282C48(float a);

#ifndef RAC2_T_OBJ_FF454DD77
#define RAC2_T_OBJ_FF454DD77
#endif

extern void F8cb0f4c0_FUN_002AA198(float *, float);

extern float F8cb0f4c0_FUN_00282C48(float);

#ifndef RAC2_T_V4_FC6BD459E
#define RAC2_T_V4_FC6BD459E
#endif

extern float FastVecLength(float *local);

extern void func_002AA198_2(void *a2, float r, float f1, float f2, float f3);

extern void vec_scale_to_length(float *local, float *local2, float v);

/* Switches a moby to a new state, remembers the previous state and resets its state timer. */
void moby_set_state(Moby *moby,s32 newState,s32 subState) {
 u8 prevState=moby->state;moby->state=(u8)newState;moby->prev_state=prevState;moby->state_time=0;
 moby->pending_flags&=~1;
 if(subState!=-1){moby->behavior=(u8)subState;moby->pending_flags&=~2;}
}

/* Measured target: byte-identical across all 27 levels. */
/* Squares a number. */
f32 math_square(f32 value) { return value * value; }

/* Eases a 0 to 1 value so it starts fast and slows down near 1. */
f32 math_ease_out_quad(f32 t) {
 return 1.0f-(1.0f-t)*(1.0f-t);
}

/* Returns a random whole number from 0 up to but not including the limit. */
/* rac1-decomp src/game/moby/mobyutil.c: random_integer_below() */
int math_random_int_below(int count) {
    return ((rand() >> 16) & 0x7FFF) % count;
}

/* Returns a random whole number between low and high, both included. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: random_int_between() */
int math_random_int_range(int lo, int hi) {
    return ((rand() >> 16) & 0x7FFF) % (hi - lo + 1) + lo;
}

/* Returns a random decimal number between low and high. */
/* rac1-decomp src/game/moby/mobyutil.c: random_float_between() */
float math_random_float_range(float a, float b) {
    int v = rand();
    float range = b - a;
    v = (v >> 16) & 0x7FFF;
    return a + (float)v * range * (1.0f / 32768.0f);
}

/* Returns a random decimal number between low and high, randomly made negative half of the time. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: randf_sym() */
float math_random_signed_float_range(float lo, float hi) {
    int v = rand() >> 16;
    float range = hi - lo;
    float value = lo + (float)(v & 4095) * range * (1.0f / 4096.0f);

    if (v & 1) {
        value = -value;
    }
    return value;
}

/* Returns a random angle in radians, roughly between minus pi/2 and plus pi/2. */
f32 math_random_angle(void) {
    return (f32)((rand() >> 16 & 0xfff) - 0x800) * 0.0015339808f;
}

/* draws two bounded random angles and an interval random value from the two float arguments, then forwards the pointer, the interval draw and both angles to a fourth callee */
/* Picks two random angles and a random distance, then passes them to another function along with the target. */
/* rac1-decomp src/game/moby/mobyutil.c: random_spherical_offset() */
void part_spawn_random_direction_effect(void *out, float min, float max) {
    float yaw = func_002A7940_5();
    float pitch = func_002A7940_5();

    vec_build_spherical_offset(out, func_002A7878_10(min, max), yaw, pitch);
}

/* Writes a random direction vector with a random length between low and high. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: random_vector() */
void vec_random_direction(float *out, float lo, float hi) {
    float length = math_random_float_range(lo, hi);
    float yaw = Fc3394786_FUN_002A7940();
    float pitch = Fc3394786_FUN_002A7940();
    out[0] = Fc3394786_FUN_00283180(yaw) * Fc3394786_FUN_00283198(pitch) * length;
    out[1] = Fc3394786_FUN_00283198(yaw) * Fc3394786_FUN_00283198(pitch) * length;
    out[2] = Fc3394786_FUN_00283180(pitch) * length;
}

/* Cubic interpolation from start (t = 0) to end (t = 1), using the neighboring values before and
   after to shape the curve. */
float cubic_hermite_scalar(float before, float start, float end, float after, float t) {
    float cube_coeff = (after - end) - (before - start);
    float square_coeff = (before - start) - cube_coeff;
    float t_squared = t * t;
    float t_cubed = t_squared * t;
    return cube_coeff * t_cubed + square_coeff * t_squared + (end - before) * t + start;
}

/* Copies one 128-bit quadword from src to dst. */

/* Writes the point at t on a smooth cubic curve from start (t = 0) to end (t = 1); before and
   after are the neighboring control points. Only x, y and z are interpolated and w is set to 0,
   except at t = 0 or 1, where the whole quadword is copied. */
void vec_catmull_rom(f32 *out, f32 *start, f32 *end, f32 *before, f32 *after, float t)
{
    f32 t_squared;
    f32 t_cubed;
    f32 linear_coeff, square_coeff, cube_coeff;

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
    cube_coeff = (after[0] - end[0]) - (before[0] - start[0]);
    square_coeff = (before[0] - start[0]) - cube_coeff;
    linear_coeff = end[0] - before[0];
    out[0] = cube_coeff * t_cubed + square_coeff * t_squared + linear_coeff * t + start[0];
    cube_coeff = (after[1] - end[1]) - (before[1] - start[1]);
    square_coeff = (before[1] - start[1]) - cube_coeff;
    linear_coeff = end[1] - before[1];
    out[1] = cube_coeff * t_cubed + square_coeff * t_squared + linear_coeff * t + start[1];
    cube_coeff = (after[2] - end[2]) - (before[2] - start[2]);
    square_coeff = (before[2] - start[2]) - cube_coeff;
    linear_coeff = end[2] - before[2];
    out[2] = cube_coeff * t_cubed + square_coeff * t_squared + linear_coeff * t + start[2];
    out[3] = 0.0f;
}

/* Eased scalar interpolation between a and b: returns a for t==0.0, b for t==1.0, otherwise a + (b-a)*((1-cos(t*pi))*0.5). */
/* Smoothly blends between two numbers, starting and ending gently. */
f32 math_cosine_blend (f32 start, f32 end, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return start;
  if (t == 1.0f)
    return end;
  weight = (1.0f - FastCos (t * PI)) * 0.5f;
  return start + (end - start) * weight;
}

/* Turns the moby's heading toward target_angle with a damped spring whose speed is kept in
   *velocity. The drive saturates once the error reaches pi/20, max_speed of 0 means no speed
   limit, and the speed never exceeds the remaining angle. Returns the new heading. */
float MobySpringTurn(family_27f9_object *moby,
                                         Moby *velocity,
                                         float target_angle, float acceleration, float damping, float max_speed)
{
    float angle_error;
    float drive;
    float old_velocity;
    float heading;

    angle_error = F27f9be8e_FUN_00283BE0(target_angle, moby->heading);
    drive = angle_error * 6.366197f;
    if (drive > 1.0f) {
        drive = 1.0f;
    } else {
        if (drive < -1.0f) {
            drive = -1.0f;
        }
    }
    old_velocity = velocity->bsphere[0];
    velocity->bsphere[0] = old_velocity + (acceleration * drive - damping * old_velocity);
    if (max_speed != 0.0f) {
        if (velocity->bsphere[0] > max_speed) {
            velocity->bsphere[0] = max_speed;
        } else {
            if (velocity->bsphere[0] < -max_speed) {
                velocity->bsphere[0] = -max_speed;
            }
        }
    }
    if (F27f9be8e_FUN_00282C48(angle_error) < velocity->bsphere[0]) {
        velocity->bsphere[0] = F27f9be8e_FUN_00282C48(angle_error);
    } else {
        if (velocity->bsphere[0] < -F27f9be8e_FUN_00282C48(angle_error)) {
            velocity->bsphere[0] = -F27f9be8e_FUN_00282C48(angle_error);
        }
    }
    heading = F27f9be8e_FUN_00283B98(moby->heading, velocity->bsphere[0]);
    moby->heading = heading;
    return heading;
}

extern float fast_arc_tan(float, float);
/* Turns an object toward a target position using the spring turning function. */
float moby_turn_toward_position(family_27f9_object *object, float *target, float *value,
                   float speed, float damping, float limit)
{
    float angle = fast_arc_tan(target[4] - ((float *)object)[4],
                               target[5] - ((float *)object)[5]);
    return MobySpringTurn(object, value, angle, speed, damping, limit);
}

extern unsigned short *g_moby_group_lists[];
extern char *g_moby_pool_start __attribute__((sda));

/* Counts the entries of the 0x7FFF-masked id list at table[index] whose class
   byte (0x20) is not value; an entry with the high bit of the id set ends the
   list, and value -1 counts every entry with a class byte below 0x80. */
/* Counts the moby entries in a group list whose state differs from a given value. */
int moby_count_group_not_in_state(int index, int value) {
    unsigned short *list;
    unsigned short *entry;
    short key;
    char *object;
    int count;
    if (index == -1)
        return 0;
    list = g_moby_group_lists[index];
    count = 0;
    if (list == 0)
        return 0;
    entry = list;
    do {
        object = (char *)(((*entry & 0x7FFF) << 8) + (unsigned int)g_moby_pool_start);
        if (object[0x20] >= 0) {
            if (value == -1 || (unsigned char)object[0x20] != value)
                count++;
        }
        key = *entry++;
    } while (key >= 0);
    return count;
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern unsigned short *r1_D_L01_001ABFC0[];

extern char *r1_D_L01_00160058 MACRO_ADDR;

/* rac1-decomp src/overlays/shared/mobyutil_0026E8E0.c: func_L01_0026F040 */
// Set byte 0xBC of each entry in a negative-terminated index list.
/* Sets one byte on every moby in a group list. */
/* rac1-decomp src/overlays/shared/move_control_and_clear_path.c: set_group_command() */
void moby_set_byte_on_group(int group, int command) {
    unsigned short *list = r1_D_L01_001ABFC0[group];
    unsigned short *number;
    if (list != 0) {
        number = list;
        do {
            ((Moby *)r1_D_L01_00160058)[*number & 0x7FFF].command = command;
        } while (*(short *)number++ >= 0);
    }
}

extern unsigned char *g_moby_group_current MACRO_ADDR;
extern unsigned short *g_moby_group_cursor MACRO_ADDR;
extern short g_moby_group_index MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern int GetNextMobyInGroup(int *out, unsigned char *m, int includeInactive, int onlyInactive);

/* rac1-decomp src/overlays/shared/moby_ground_collision.c: get_first_moby_in_group */
// Starts the group cursor at the first moby of a group; when the state filter
// rejects it, advances to the next accepted moby.
/* Starts looping over the mobys of a group and returns the first one that passes the filter. */
int GetFirstMobyInGroup(int *out, int group, int includeInactive, int onlyInactive) {
    unsigned short *entry;
    unsigned char *m;
    int index;
    int inactive;

    if (group < 0 || g_moby_group_count < group) {
        *out = 0;
        return -1;
    }
    *out = 0;
    g_moby_group_current = 0;
    entry = g_moby_group_lists[group];
    g_moby_group_cursor = entry;
    if (entry == 0) {
        return -1;
    }
    index = *entry & 0x7FFF;
    g_moby_group_index = index;
    m = (unsigned char *)g_moby_pool_start + (index << 8);
    g_moby_group_current = m;
    *out = (int)m;
    inactive = (signed char)g_moby_group_current[0x20] < 0;
    if (!includeInactive) {
        if (!onlyInactive && !inactive) goto found;
    } else if (!onlyInactive || inactive) {
        return 0;
    }
    return GetNextMobyInGroup(out, g_moby_group_current, includeInactive, onlyInactive);
found:
    return 0;
}

/* Subtracts from the top byte of a packed number, stopping at 0, and says whether it reached 0. */
int color_decrease_alpha(int *packed, int amount) {
    int word = *packed;
    int count = (word >> 24) - amount;
    if (count < 0) count = 0;
    *packed = (word & 0xFFFFFF) | (count << 24);
    return count == 0;
}

extern float coll_probe_ground_height_below(void *, int, float);

/* Looks up the ground height under an object. */
float coll_get_ground_height_under_object(void *object) {
    return coll_probe_ground_height_below(object, 32, 0.5f);
}

/* Checks a point against a convex shape and returns the number of the first edge it lies outside, or 0 if inside. */
/* rac1-decomp src/overlays/l04_eudora/polygon_segment_xy.c: find_edge_left_of_point() */
int coll_find_outside_edge_index(Vec4 *point, Vec4 *corners, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if ((corners[(i + 1) % count].f[0] - corners[i].f[0]) * (point->f[1] - corners[i].f[1]) -
                (corners[(i + 1) % count].f[1] - corners[i].f[1]) * (point->f[0] - corners[i].f[0]) >
            0.0f) {
            return i + 1;
        }
    }
    return 0;
}

/* Tells whether a point lies inside a flat polygon. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: point_in_path_xy() */
int point_in_path_xy(float *pos, float *points, int n) {
    int inside = 0;
    int next = 0;
    int here;
    for (here = 0; here < n; here++) {
        float y = points[here * 4 + 1];
        next++;
        if (next == n)
            next = 0;
        if ((y < pos[1] && pos[1] <= points[next * 4 + 1]) || (points[next * 4 + 1] < pos[1] && pos[1] <= y)) {
            if (points[here * 4] + (pos[1] - points[here * 4 + 1]) / (points[next * 4 + 1] - points[here * 4 + 1]) *
                                       (points[next * 4] - points[here * 4]) <
                pos[0]) {
                inside = !inside;
            }
        }
    }
    return inside;
}

/* Fills in an effect record with two numbers and a scale, then resets it. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: initialize_hit_descriptor() */
void part_init_effect_record(HitInfo *hit, Moby *source, int flags, float damage) {
    hit->source = source;
    hit->flags = flags;
    hit->damage = damage;
    hit->has_push = 0;
    vec_clear_128(&hit->push);
}

/* Fills in an effect record with two numbers, a scale and a position copied from a source. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: make_hit_descriptor() */
void make_hit_descriptor(HitInfo *hit, Moby *source, int flags, void *push, float damage) {
    hit->source = source;
    hit->flags = flags;
    hit->damage = damage;
    hit->has_push = 1;
    qcopy(&hit->push, push);
}

extern int coll_sweep_from_object(void *, float *, float, int, float, float, int, int, int);

/* Reads the position of a bone on an object and uses it to run a hit test. */
int coll_test_hit_at_bone(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third)
{
    float vector[4];
    moby_transform_joint_to_world(object, bone, vector);
    return coll_sweep_from_object(object, vector, x, mode, y, z, first, second, third);
}

extern void vec_clear_128(void *);
extern s32 g_collision_hit[];
extern Impact g_impact_queue[];

/* Adds a hit effect to the queue for a moby, merging with its existing one if it is stronger. */
void QueueMobyImpact(Moby *moby, HitInfo *request)
{
    s32 idx = g_collision_hit[5];
    s32 flags = 0;
    Impact *entry;

    if (moby->hit_slot != MOBY_NO_HIT) {
        Impact *oldEntry = &g_impact_queue[moby->hit_slot];

        if (oldEntry->target == moby) {
            if (oldEntry->damage > request->damage) {
                oldEntry->flags = oldEntry->flags | request->flags;
                return;
            }
            flags = oldEntry->flags;
        }
    }
    entry = &g_impact_queue[idx];
    vec_clear_128(entry);
    qcopy(g_impact_queue[idx].push, request->push.f);
    entry->flags = request->flags | flags;
    entry->source = (s32)request->source;
    entry->kind = request->kind;
    entry->strength = request->strength;
    entry->source_class = request->source_class;
    entry->damage = request->damage;
    entry->second_damage = request->second_damage;
    entry->has_push = request->has_push;
    entry->target = moby;
    entry->unk_3C = 0;
    moby->hit_slot = idx;
    g_collision_hit[5] = (idx + 1) & 0x3F;
}

extern int g_surface_box_count __attribute__((sda));
extern int g_height_plane_active __attribute__((sda));

extern Vec4f g_height_plane __attribute__((sda));
extern int SampleSurfaceHeightMap(float *, float, float, float);
extern float math_fabs(float);
extern float vec_distance_xy(void *, void *);

/* Finds the ground height at a position, using the level floor or a special flat area. */
float coll_get_ground_height_at_position(float *position, void *direction)
{
    float result;
    if (g_surface_box_count != 0) {
        result = position[2];
        if (SampleSurfaceHeightMap(&result, position[0], position[1], position[2]) != 0)
            return result;
    }
    if (g_height_plane_active != 0 && math_fabs(position[2] - g_height_plane.z) < 0.5f &&
        vec_distance_xy(position, &g_height_plane) < g_height_plane.w) {
        if (direction != 0)
            set_vector_unit_z(direction);
        return g_height_plane.z;
    }
    if (direction != 0)
        set_vector_unit_z(direction);
    return position[2];
}

extern void multiply_quaternions(void *, void *, void *);

/* Builds a rotation from three axis angles and combines them into one. */
void mat_build_rotation_from_angles(void *out, float *angles) {
    float rotZ[4];
    float rotY[4];
    float rotX[4];
    build_axis_rotation_quaternion(rotX, 0, angles[0]);
    build_axis_rotation_quaternion(rotY, 1, angles[1]);
    build_axis_rotation_quaternion(rotZ, 2, angles[2]);
    multiply_quaternions(out, rotX, rotY);
    multiply_quaternions(out, out, rotZ);
}

extern int g_ground_check_inhibit[] __attribute__((sda));
extern float g_coll_hit_position[];
extern float g_coll_ground_height;
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern int CollLine(void *, void *, int, void *, void *);

/* Checks the ground below a moby and sets its ground height and slide values. */
void moby_update_ground_check(Moby *moby)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));

    if (g_ground_check_inhibit[0] == 0) {
        if (moby->rot_rows[2][2] < 0.9f) {
            moby->height_min = 0.0f;
            moby->height_max = 0.0f;
            return;
        }
        qcopy(start, moby->position);
        start[2] = start[2] - 16.0f;
        if (start[2] < 0.5f)
            start[2] = 0.5f;
        qcopy(end, moby->position);
        end[2] = end[2] + 0.5f;
        if (CollLine(end, start, 0x22, 0, 0) != 0) {
            moby->height_min = g_coll_ground_height - moby->position[2];
            moby->height_max = moby->bsphere[3] * 0.00024414062f;
        } else {
            moby->height_min = 0.0f;
            moby->height_max = 0.0f;
        }
    } else {
        scale_vector(start, moby, 0.0009765625f);
        FastVecScale(end, moby->rot_rows[2], -8.0f);
        FastVecAdd(end, start, end);
        if (CollLine(start, end, 0x22, 0, 0) != 0) {
            FastVecSub(normal, g_coll_hit_position, moby->position);
            moby->height_min = FastVecDot(normal, moby->rot_rows[2]);
            moby->height_max = 0.2f;
            moby->shadow_light = 0xFF;
        } else {
            moby->height_min = 0.0f;
            moby->height_max = 0.0f;
        }
    }
}

/* Runs the ground check for an object. */
void moby_run_ground_check(void *object) {
    moby_update_ground_check(object);
}

extern int FastTweenColor(int, int, float);

/* Calls another function with two values and an amount and returns its result. */
int color_tween(int first, int second, float amount) {
    return FastTweenColor(first, second, amount);
}

typedef struct RecordView {
    char pad0[4];
    short s4;
    char pad6[0x11];
    u8 b17;
    u8 *p18;
    short s1C;
} RecordView;

typedef struct SourceView {
    char pad0[0x20];
    u8 *p20;
    int f24;
    u8 b28;
    float f2C;
} SourceView;

extern RecordView *moby_get_target_info(s32);
extern char *moby_get_hit_reaction(s32);
extern u8 moby_get_kind_slot(u8 *);

/* Tracks which target the player is aiming at and returns an updated strength value, with a short delay before switching. */
f32 moby_update_aim_target_strength(s32 id, SourceView *src) {
    RecordView *rec = moby_get_target_info(id);
    f32 result = 0.0f;
    if (rec != 0) {
        u8 *target = rec->p18;
        if (target != 0) {
            u8 targetState = target[0x20];
            if (targetState != 0xFE) {
                if (targetState == 0xFD) {
                    rec->s1C = 0;
                    rec->p18 = 0;
                }
            } else {
                rec->s1C = 0;
                rec->p18 = 0;
            }
        }
        {
            short timer = rec->s1C;
            if (timer != 0) {
                rec->s1C = (unsigned short)rec->s1C + 1;
                if (timer >= 0x79) {
                    rec->p18 = 0;
                    rec->s1C = 0;
                }
            }
        }
        if (src != 0) {
            u8 *newTarget = src->p20;
            result = src->f2C;
            if (newTarget != 0) {
                if (rec->p18 != newTarget) {
                    rec->p18 = newTarget;
                    rec->b17 = moby_get_kind_slot(src->p20);
                    rec->s1C = 1;
                } else {
                    if (src->b28 == 9) {
                        if (rec->s1C < 0x3C) result = 0.0f;
                        else rec->s1C = 1;
                    } else {
                        if (rec->s1C < 10) result = 0.0f;
                        rec->s1C = 1;
                    }
                }
            }
            if ((f32)rec->s4 <= 1.0f && result > 0.0f && result < 1.0f) result = 1.0f;
            if (src->f24 & 0x100000) {
                u8 *slot = moby_get_hit_reaction(id);
                if (slot != 0) slot[0x18] = 1;
            } else {
                u8 *slot = moby_get_hit_reaction(id);
                if (slot != 0) slot[0x18] = 0;
            }
        }
    }
    return result;
}

/* Queues a hit on every moby in a list except skip_moby, with a knockback vector pointing away
   from center: push_speed horizontally and lift_speed upward. */
void moby_queue_knockback_for_nodes(Moby *attacker, Vec4f *center, int *targets, int count,
                                        int skip_moby, int hit_flags, int t2, int t3,
                                        float damage, float push_speed, float lift_speed)
{
    Vec4f center_copy;
    Vec4f *center_ptr = &center_copy;
    Rec_F5621621c hit;
    int i;
    int *target_ptr;

    vec_copy(&center_copy, center);
    if (count <= 0) return;
    for (target_ptr = targets, i = count; i != 0; i--, target_ptr++) {
        Node *target = (Node *)*target_ptr;
        float angle;
        if ((int)*target_ptr == skip_moby) continue;
        hit.i16 = (int)attacker;
        hit.h26 = (unsigned short)attacker->oclass;
        hit.i20 = hit_flags;
        hit.f28 = damage;
        hit.i32 = hit_flags;
        hit.b24 = t2;
        hit.b25 = t3;
        angle = F5621621c_FUN_00283248(target->f16 - center_ptr->x, target->f20 - center_ptr->y);
        hit.f0 = F5621621c_FUN_00283180(angle) * push_speed;
        hit.f4 = F5621621c_FUN_00283198(angle) * push_speed;
        hit.f8 = lift_speed;
        hit.f12 = 5627.925f;
        F5621621c_FUN_002A8E20(*target_ptr, &hit);
    }
}

/* Blends linearly between two numbers. */
f32 math_lerp_float(f32 start, f32 end, f32 t) { return start + (end - start) * t; }

/* Moves an angle part of the way toward a target angle. */
float math_move_angle_toward_target(float angle, float target, float factor)
{
    return F27f9be8e_FUN_00283B98(angle,
            F27f9be8e_FUN_00283BE0(target, angle) * factor);
}

/* Advances the speed of a damped spring by one step, given the remaining distance to the goal.
   The speed is kept within max_speed (if positive) and never exceeds that distance. */
void math_update_spring_velocity(float *velocity, float error, float acceleration, float damping, float max_speed)
{
    if (Ff454dd77_FUN_00282C48(error) < *velocity)
        *velocity = Ff454dd77_FUN_00282C48(error);
    else if (*velocity < -Ff454dd77_FUN_00282C48(error))
        *velocity = -Ff454dd77_FUN_00282C48(error);

    *velocity = *velocity + (acceleration * error - damping * *velocity);
    if (0.0f < max_speed) {
        if (max_speed < *velocity)
            *velocity = max_speed;
        else if (*velocity < -max_speed)
            *velocity = -max_speed;
    }

    if (Ff454dd77_FUN_00282C48(error) < *velocity)
        *velocity = Ff454dd77_FUN_00282C48(error);
    else if (*velocity < -Ff454dd77_FUN_00282C48(error))
        *velocity = -Ff454dd77_FUN_00282C48(error);
}

/* Moves a number toward a target by at most one step and returns the remaining distance. */
/* rac1-decomp src/game/moby/mobyutil.c: ApproachValue() */
float ApproachValue(float *value, float goal, float step) {
    float change = goal - *value;
    if (step < change) {
        change = step;
    } else if (change < -step) {
        change = -step;
    }
    *value = *value + change;
    return Ff454dd77_FUN_00282C48(goal - *value);
}

/* Moves a whole number toward a target by at most one step and returns the remaining distance. */
f32 math_step_int_toward_target(s32 *number, s32 target, s32 maxStep)
{
    s32 value;
    s32 step = target - *number;
    if (maxStep < step)
        step = maxStep;
    else if (step < -maxStep)
        step = -maxStep;
    value = *(s32 *)number + step;
    *number = value;
    return (f32)subtract_integer_with_clamp(target - value);
}

/* Moves *value toward the goal with a damped spring whose speed is in *velocity. Once within 1%
   of max_speed of the goal it snaps there, zeroes the speed and returns 0; otherwise it returns
   the remaining distance. */
float math_spring_float_to_goal(float *value, float *velocity, float target_value, float acceleration,
                                         float damping, float max_speed)
{
    float goal = target_value;
    float threshold = max_speed;
    float error;
    float abs_error;

    /* Acceleration, damping and max_speed stay in their registers and reach the spring update
       unchanged. */
    F8cb0f4c0_FUN_002AA198(velocity, goal - value[0]);
    error = goal - (value[0] + velocity[0]);
    value[0] = value[0] + velocity[0];
    abs_error = F8cb0f4c0_FUN_00282C48(error);
    threshold = threshold * 0.01f;
    if (abs_error < threshold) {
        value[0] = goal;
        velocity[0] = 0.0f;
        return velocity[0];
    }
    return error;
}

/* Moves a position toward a target point with a damped spring whose speed along that line is in
   *speed. Once within 1% of max_speed it snaps to the target, zeroes the speed and returns 0;
   otherwise it returns the remaining distance. */
float vec_spring_to_target(void *pos, SweepingLaserVars *target, void *speed, float acceleration, float damping, float max_speed)
{
    float delta[4];
    float distance;
    float abs_distance;

    FastVecSub(delta, target, pos);
    distance = FastVecLength(delta);
    func_002AA198_2(speed, distance, acceleration, damping, max_speed);
    vec_scale_to_length(delta, delta, *(float *)speed);
    FastVecAdd(pos, pos, delta);
    distance = distance - *(float *)speed;
    abs_distance = math_fabs(distance);
    if (!(abs_distance < max_speed * 0.01f))
        return distance;
    vec_copy(pos, target->start_position);
    *(float *)speed = 0.0f;
    return *(float *)speed;
}

extern float fast_subtract_rotations(float, float);
extern float math_fabs(float);

/* Gives the shortest turn between two angles, going a chosen direction when asked. */
f32 math_shortest_angle_delta(float from, s32 direction, float to)
{
    f32 base = fast_subtract_rotations(from, to);

    if (direction == 0 || base * (f32)direction > 0.0f)
        return base;
    {

        if (math_fabs(base) <= DEG_PER_SEC(6))
            return 0.0f;
        if (base > 0.0f)
            return base - DEG(360);
        return base + DEG(360);
    }
}
