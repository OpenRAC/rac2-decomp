#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/save.h"
#include "game/text.h"
#include "game/moby.h"

extern void joint_turn_update(void *, void *, int, float, float);

/* Measured partial C views; original types and object ownership are unknown. */

extern void gravity_get_up_direction(u8 *input, float *output, u64 mode);


extern int g_hollow_world_l00 __attribute__((sda));

extern char g_spherical_world_center_l00[] __attribute__((sda));

extern char g_origin_vector_l00[] __attribute__((sda));

extern void quaternion_to_rotation_basis(void *, void *);

extern void multiply_matrix3x3(void *, void *, void *);

extern int g_spherical_world_l00 __attribute__((sda));

extern u8 g_spent_platinum_bolts;

extern unsigned char D_19B278[];


/* Finds which way gravity pulls at an object's position and stores that direction. */
void gravity_get_dir_at_object(Moby *object, float *direction, u64 mode)
{
    gravity_get_up_direction(object->position, direction, mode);
    return;
}

/* If the linked global word is zero, stores (second_float_field - f) into the first object's float field; otherwise runs a three-call path over a 16-byte local buffer. */
/* Moves a position by a distance along the local gravity direction, or straight down when gravity is flat. */
void gravity_offset_position(void *position, float *result, float *base, float distance)
{
    float gravityDir[4];

    if (g_spherical_world_l00 == 0) {
        result[2] = base[2] - distance;
    } else {
        gravity_get_up_direction(position, gravityDir, 0);
        ((void (*)(float f, void *a, void *b))vec_scale_to_length)(distance, gravityDir, gravityDir);
        FastVecAdd(result, base, gravityDir);
    }
}

/* Same as the position version, but starts from an object's own position. */
void gravity_offset_object_position(Moby *object, float *result, float *base, float distance) {
    gravity_offset_position(object->position, result, base, distance);
}

/* Returns a scaled length when a global flag is set, otherwise refreshes a bound data object and forwards the raw helper result. */
/* Gives how far a position is from the gravity centre, flipped around 100 when the other mode is on. */
float gravity_get_center_distance(char *position)
{
    float height;

    if (g_hollow_world_l00 == 0) {
        height = fast_vec_dist(position, g_spherical_world_center_l00);
    } else {
        height = 100.0f - fast_vec_dist(position, g_origin_vector_l00);
    }
    return height;
}

extern void mat_align_to_dir(void *, void *, void *);

/* Turns a rotation so that it lines up with the opposite of the given direction. */
void mat_align_to_down_dir(void *rotation, void *direction, void *outMatrix) {
    float negated[4];
    FastVecScale(negated, direction, -1.0f);
    mat_align_to_dir(rotation, negated, outMatrix);
}

/* Builds a 4-float value from a unit seed and a 0.5f-scaled blend against a region 32 bytes into the first argument, squares a scalar returned by a fourth callee, stores the negated complement of that square into a fifth word, converts the value into a 48-byte record and copies that record into the third argument when it is non-null. */
/* Turns a rotation so that its up axis lines up with the given direction. */
void mat_align_to_dir(void *rotation, void *direction, void *outMatrix)
{
    float basis[12];
    float axis[4];
    float seed[4];
    float dot;

    vec_scale_to_length(seed, direction, 1.0f);
    FastVecCross(axis, seed, (char *)rotation + 0x20);
    FastVecScale(axis, axis, 0.5f);
    dot = FastVecLength(axis);
    axis[3] = -square_root(1.0f - dot * dot);
    quaternion_to_rotation_basis(axis, basis);
    multiply_matrix3x3(rotation, basis, rotation);
    if (outMatrix != 0)
        mem_copy_aligned(outMatrix, basis, 48);
}

extern void vec_transform_by_object_or_given(char *a0, char *a1, char *a2, char *a3);

/* Works out the heading angle of a vector as seen from an object. */
float vec_get_heading_angle(char *object, float *vector, char *extra)
{
    float localVec[4];

    vec_copy(localVec, vector);
    vec_transform_by_object_or_given(object, (char *)localVec, (char *)localVec, extra);
    return fast_arc_tan(localVec[0], localVec[1]);
}

/* Calls one float-conversion helper on (a0 %% a1) and again on a1, then returns 2*pi times the quotient minus pi. */
/* Turns a step number out of a total into an evenly spaced angle between minus pi and pi. */
float math_get_even_angle(int index, int count)
{
    float part = IntToFloat(index % count);
    float whole = IntToFloat(count);

    return 2.0f * part * PI / whole - PI;
}

/* Fades between two colours using a smooth wave that follows the step number. */
int gfx_blend_colors_by_cycle(int index, int count, int colorA, int colorB)
{
    float phase = math_get_even_angle(index, count);
    phase = FastSin(phase);
    return FastTweenColor(colorA, colorB, phase * 0.5f + 0.5f);
}

extern u8 g_cheat_big_head_enemies __attribute__((sda));

/* Stores the third argument (or 1.0f) in the object's float at 0x70, and, when the fifth argument
   is set and that float differs from the one at 0x20, calls joint_turn_update with the object's two
   first arguments, the fourth argument and the pair 0.03f, 0.3f. */
/* Sets a value on an object and, if asked, starts a short smooth change when it differs from the old value. */
void joint_turn_set_cheat_scale(void *owner, float *state, float value, int param, int startChange)
{
    if (g_cheat_big_head_enemies != 0) {
        state[28] = value;
    } else {
        state[28] = 1.0f;
    }
    if (startChange != 0) {
        if (state[28] != state[8]) {
            joint_turn_update(owner, state, param, 0.03f, 0.3f);
        }
    }
}

/* Looks up an entry by index and passes it on with one more value. */
void msg_box_show_short_text_id(int first, int second)
{
    resident_msg_box_init_short_alt(GetLocalizedString(first), second);
}

/* Passes three values on to another routine. */
void msg_box_show_localized(int first, int second, int third) {
    msg_box_show_text_id(first, second, third);
}

/* Walks selected mask bits, evaluates three stored curve components, optionally transforms the vector, and dispatches one object operation per selected bit. */
/* Throws out small pieces in random directions for each selected part of an object. */
void part_spawn_masked_debris(Moby *moby, int partMask, float *baseVelocity,
                                        unsigned char flags,
                                        float speedMinXY, float speedMaxXY, float speedMinZ, float speedMaxZ)
{
    /* Vector primitives read/write all 16 bytes; retail initializes only xyz. */
    float velocity[4] __attribute__((aligned(16)));
    float angle;
    float speed;
    float randomA;
    float randomB;
    int i;

    for (i = 0; i < 15; i++) {
        if (((partMask >> i) ^ 1) & 1)
            continue;
        angle = math_random_angle();
        speed = math_random_float_range(speedMinXY, speedMaxXY) * (1.0f / 60.0f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = 0.0f;
        velocity[2] = math_random_float_range(speedMinZ, speedMaxZ) * (1.0f / 60.0f);
        if (g_spherical_world_l00 != 0)
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
        FastVecAdd(velocity, velocity, baseVelocity);
        randomA = math_random_float_range(90.0f, 270.0f);
        randomB = math_random_float_range(10.0f, 20.0f);
        cam_moby_create(moby, 2, moby->oclass, i, moby->position, moby->rot,
                velocity, flags, randomA, randomB);
    }
}

/* Returns a saved count byte used as a starting value. */
s32 count_spent_platinum_bolts(void) { return g_spent_platinum_bolts; }

/* Counts the platinum bolts that were found: up to four on a level, 40 in all. */
int count_platinum_bolts(void)
{
    int filled = 0;
    int i;

    for (i = 0; i < 0x1C; i++) {
        int j;

        for (j = 0; j < 4; j++) {
            if (D_19B278[i * 4 + j] != 0)
                filled++;
        }
    }
    if (filled < 0)
        filled = 0;
    if (filled > 0x28)
        filled = 0x28;
    return filled;
}

/* Counts the entries of a 56-byte table whose scaled entry in a second table is at least 2, and
   clamps the count to 0..20. */
int save_count_entries_above_threshold(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 56; i++) {
        u8 v = g_item_slot_to_record[i];
        u8 *p = (unsigned char *)&g_weapon_table[v].is_weapon;
        int x = p[4];

        if (x >= 2) {
            count++;
        }
    }
    if (count < 0) {
        count = 0;
    }
    if (count > 20) {
        count = 20;
    }
    return count;
}

extern u8 g_skill_points[] __attribute__((sda));

/* Counts the non-zero bytes of a 32-byte table, and clamps the count to 0..30. */
int count_skill_points(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if (g_skill_points[i] != 0) {
            count++;
        }
    }
    if (count < 0) {
        count = 0;
    }
    if (count > 30) {
        count = 30;
    }
    return count;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 out_e;
    /* 0x1C */ f32 out_f;
} MobyPickRandomMatchingEntry;

/* Picks a random entry of the given kind from an owner's list and gives back its scaled values. */
int moby_pick_random_matching(Moby *owner, int kind, int *outIndex,
                                       float *outA, float *outB, float *outC, float *outD,
                                       float *outE, float *outF, float *outG)
{
    int matches;
    int count;
    int i;
    int pick;
    int remaining;
    u8 *entry;

    matches = 0;
    count = owner->pclass->seq_count;
    if (count != 0) {
        int *slot = (int *)(owner->pclass->seqs);
        u8 *info;
        remaining = count;
        do {
            info = *(u8 **)(*slot + 20);
            if (info != 0 && *info == kind)
                matches++;
            slot++;
            remaining--;
        } while (remaining != 0);
    }

    if (matches != 0)
        goto second;

    return 0;

found:
    *outA = ((MobyPickRandomMatchingEntry *)entry)->unk_08 * 0.016666668f;
    *outB = ((MobyPickRandomMatchingEntry *)entry)->unk_0C * 0.016666668f;
    *outC = ((MobyPickRandomMatchingEntry *)entry)->unk_10 * 0.00027777778f;
    *outD = ((MobyPickRandomMatchingEntry *)entry)->unk_14 * 0.00027777778f;
    *outG = ((MobyPickRandomMatchingEntry *)entry)->unk_04 * 0.00027777778f;
    *outE = ((MobyPickRandomMatchingEntry *)entry)->out_e;
    *outF = ((MobyPickRandomMatchingEntry *)entry)->out_f;
    *outIndex = i;
    return 1;

second:
    pick = math_random_int_below(matches);
    for (i = 0; i < owner->pclass->seq_count; i++) {
        char *table = (char *)(owner->pclass->seqs);
        char *slotEntry = *(char **)(table + i * 4);
        entry = *(u8 **)(slotEntry + 0x14);
        if (entry == 0 || *entry != kind)
            continue;
        if (pick == 0)
            goto found;
        pick--;
    }
    return 0;
}
