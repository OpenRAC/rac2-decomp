#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyAimVars {
    /* 0x00 */ u8 pad_00[0x2A4];
    /* 0x2A4 */ f32 pitch_2A4;
    /* 0x2A8 */ f32 yaw_2A8;
    /* 0x2AC */ u8 pad_2AC[0x78];
    /* 0x324 */ f32 pitch_324;
    /* 0x328 */ f32 yaw_328;
} MobyAimVars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobyTurnVars {
    /* 0x00 */ u8 pad_00[0x194];
    /* 0x194 */ void *target;
    /* 0x198 */ u8 pad_198[0x18];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ u8 pad_1C0[0x60];
    /* 0x220 */ void *unk_220;
} MobyTurnVars;

/* Big level-side array: keep the absolute materialisation (`lui+addiu`), never $gp. */
extern unsigned char g_hero_l03_state_block[] __attribute__((nosda));

extern float g_point_ahead_distance __attribute__((sda));

extern int g_frame_l03_counter;
extern int g_frame_moby_id_frame;
extern int g_frame_moby_id_count;
extern int g_moby_frame_id_list[] __attribute__((nosda));

extern void func_2EF020(unsigned char *, unsigned char *, float);

extern void func_2EEFB0(unsigned char *, unsigned char *, unsigned char *);

/* Finds a point in front of an object: its facing direction scaled by a level constant, added to its position. */
void moby_compute_point_ahead(unsigned char *object, unsigned char *outPoint) {
    unsigned char *point = outPoint;
    unsigned char *self = object;

    func_2EF020(point, self + 0xC0, g_point_ahead_distance);
    func_2EEFB0(point, point, self + 0x10);
}

extern int g_random_vector_frame __attribute__((sda));

extern float g_random_vector_table[] __attribute__((nosda));

extern float func_31BAE8(float, float);

/* Once per frame, refills a table of 16 random vectors. */
void math_refresh_random_vector_table(void) {
    float *vectors;
    int i;

    if (g_random_vector_frame >= g_frame_l03_counter)
        return;
    vectors = g_random_vector_table;
    for (i = 15; i >= 0; i--) {
        vectors[0] = func_31BAE8(0.0f, 1.0f);
        vectors[1] = func_31BAE8(0.0f, 1.0f);
        vectors[2] = func_31BAE8(0.0f, 1.0f);
        vectors[3] = 1.0f;
        vectors += 4;
    }
    g_random_vector_frame = g_frame_l03_counter;
}

/* Remembers an id in a list of up to 32 entries. The list starts over when the frame number changes. */
void moby_add_id_to_frame_list(int value) {
    if (g_frame_l03_counter != g_frame_moby_id_frame) {
        g_frame_moby_id_frame = g_frame_l03_counter;
        g_frame_moby_id_count = 0;
    }
    if (g_frame_moby_id_count < 0x20) {
        g_moby_frame_id_list[g_frame_moby_id_count] = value;
        g_frame_moby_id_count = g_frame_moby_id_count + 1;
    }
}

/* A 16-byte vector: the engine's VU0 helpers take and return these. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern void FastVecSub(void *, void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);

extern float g_aim_height_offset_a __attribute__((sda));
extern float g_aim_height_offset_b __attribute__((sda));
extern float g_aim_height_offset_c __attribute__((sda));
extern float g_aim_height_offset_d __attribute__((sda));

/* Builds a vector with the engine's VU0 helpers, trims its z by the constant the state at
   0xAA names, and stores the two clamped, halved angles in the moby at 0x68. */
void moby_aim_body_toward_point(Moby *object, void *target) {
    Vec4 toTarget;
    Vec4 inverseFrame[4];
    float pitch;
    float yaw;
    MobyAimVars *vars;

    if (object->oclass == 0x93C /* moby class 2364 */) {
        if (object->next_seq == 1)
            return;
    }

    vars = object->pvars;

    FastVecSub(&toTarget, target, object->position);
    matrix_from_basis_rows(inverseFrame, object->rot_rows);
    matrix_mul_vec3(&toTarget, &toTarget, inverseFrame);

    switch (object->oclass) {
    case MOBY_CLASS_GADGEBOT:
        toTarget.z -= g_aim_height_offset_a;
        break;
    case 0x93C /* moby class 2364 */:
        toTarget.z -= g_aim_height_offset_b;
        break;
    case MOBY_CLASS_BRIDGEBOT:
        toTarget.z -= g_aim_height_offset_c;
        break;
    case 0xA59 /* moby class 2649 */:
        toTarget.z -= g_aim_height_offset_d;
        break;
    }

    yaw = fast_arc_tan(toTarget.x, toTarget.y);
    pitch = -fast_arc_tan(vec_length_xy(&toTarget), toTarget.z);

    if (yaw > 1.5707964f)
        yaw = 1.5707964f;
    else if (yaw < -1.5707964f)
        yaw = -1.5707964f;
    if (pitch > 0.7853982f)
        pitch = 0.7853982f;
    else if (pitch < -0.7853982f)
        pitch = -0.7853982f;

    yaw = yaw * 0.5f;
    pitch = pitch * 0.5f;

    vars->yaw_2A8 = yaw;
    vars->pitch_2A4 = pitch;
    vars->pitch_324 = pitch;
    vars->yaw_328 = yaw;
}

/* The group count is read through $gp here; the group table is absolute and the entity base is
   the bare `lui`/`lw` pair (`sda` sized over 8 bytes in a -G8 unit). */
extern int g_object_group_count __attribute__((sda));

extern unsigned char *g_moby_record_base[3] __attribute__((sda));

extern unsigned short *g_entity_id_lists[];

extern void vec_clear_128(void *);

extern void euler_to_matrix(void *, void *);

/* Walks the entities of the object's group (the others of its team at +0x95, not in state 0xFE or
   0xFD), puts each one's offset from the object into the frame that faces the point a1, and
   counts -1 when its y is then positive, +1 otherwise; returns the sum clamped to -5..5. */
int moby_count_teammates_by_side(Moby *object, float *point) {
    float angles[4];
    float offset[4];
    float frame[16];
    int score;
    unsigned short *entryList;
    Moby *other;

    if (object->group == 0xFF)
        return 0;
    vec_clear_128(angles);
    score = 0;
    angles[2] = fast_arc_tan(point[0] - object->position[0], point[1] - object->position[1]);
    euler_to_matrix(frame, angles);
    matrix_from_basis_rows(frame, frame);
    for (entryList = g_entity_id_lists[object->group];
         object->group != 0xFF && object->group <= g_object_group_count && entryList != 0 &&
         ((entryList != 0 && (short)entryList[-1] >= 0) || entryList == g_entity_id_lists[object->group]);
         entryList++) {
        other = g_moby_record_base[0] + ((*entryList & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->state == 0xFE)
            continue;
        if (other->state == 0xFD)
            continue;
        if (other == object)
            continue;
        if (other->behavior != object->behavior)
            continue;
        FastVecSub(offset, other->position, object->position);
        matrix_mul_vec3(offset, offset, frame);
        if (offset[1] > 0.0f)
            score--;
        else
            score++;
    }
    if (score >= 6)
        score = 5;
    else if (score <= -6)
        score = -5;
    return score;
}

extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void part_spawn_at_attachment_points(unsigned char *);

/* This function is in levels 3 and 14, which keep the data it reads at other addresses: none of
   it is named by an address. _00 is the level's jump table for the object kind (nine words), _01
   to _18 the pairs of ids and the scales of the kinds, _19 the frame counter, _20 to _22 the group
   walk's tables. */
extern void *g_pulse_tint_kind_jump_table[];
extern int g_pulse_tint_kind_1_7_color_a __attribute__((sda));
extern int g_pulse_tint_kind_1_7_color_b[3] __attribute__((sda));
extern float g_pulse_tint_kind_1_7_speed __attribute__((sda));
extern int g_pulse_tint_kind_2_8_color_a __attribute__((sda));
extern int g_pulse_tint_kind_2_8_color_b[3] __attribute__((sda));
extern float g_pulse_tint_kind_8_speed __attribute__((sda));
extern float g_pulse_tint_kind_2_6_speed __attribute__((sda));
extern int g_pulse_tint_kind_3_color_a __attribute__((sda));
extern int g_pulse_tint_kind_3_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_4_color_a __attribute__((sda));
extern int g_pulse_tint_kind_4_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_5_color_a __attribute__((sda));
extern int g_pulse_tint_kind_5_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_6_color_a __attribute__((sda));
extern int g_pulse_tint_kind_6_color_b[3] __attribute__((sda));
extern int g_pulse_tint_default_color_a __attribute__((sda));
extern int g_pulse_tint_default_color_b[3] __attribute__((sda));
extern float g_pulse_tint_default_speed __attribute__((sda));
extern int g_pulse_tint_frame_counter;
extern unsigned short *g_pulse_tint_group_id_lists[];
extern int g_pulse_tint_group_count __attribute__((sda));
extern unsigned char *g_pulse_tint_moby_base[3] __attribute__((sda));

/* The parts of the object and of its state block (at +0x68) that this function reads. */
typedef struct {
    unsigned char pad0[0x35C];
    float phase;
    unsigned char pad1[0x378 - 0x360];
    int stamp;
} L03State;

typedef struct {
    unsigned char pad0[0x21];
    unsigned char group;
    unsigned char pad1[0x31 - 0x22];
    unsigned char live;
    unsigned char pad2[0x68 - 0x32];
    L03State *state;
    unsigned char pad3[0x78 - 0x6C];
    int tint;
    unsigned char pad4[0x95 - 0x7C];
    unsigned char kind;
} L03Obj;

/* Per object kind (a0->kind: 1 and 7, 8, 2..6, else) it picks a pair of ids and a scale, turns
   the object's phase (the float at 0x35C of its state) by that scale, stores the result of
   func_00283D38 on the pair in a0->tint, and, when the state's stamp is not the frame counter,
   stamps the counter into the state of every entity of its group and registers
   func_L03_003C4800 for the object with func_L00_002E6CF0. The kind selects its arm through the
   level's jump table; `cases` only keeps the labels alive, and the labels are named after the
   kind that reaches them. */
void moby_pulse_tint(L03Obj *moby) {
    static void *cases[9] = {&&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c1, &&c8};
    L03State *vars = moby->state;
    int tint_colors[2];
    float phase_step;
    float new_phase;
    float wave;
    unsigned short *entry;
    L03Obj *other;
    unsigned int kind;

    if (moby->live != 0) {
        kind = moby->kind;
        if (kind < 9)
            goto *g_pulse_tint_kind_jump_table[kind];
        goto c0;
c1:
        tint_colors[0] = g_pulse_tint_kind_1_7_color_a;
        tint_colors[1] = g_pulse_tint_kind_1_7_color_b[0];
        phase_step = g_pulse_tint_kind_1_7_speed * 0.00029088825f;
        goto join;
c8:
        tint_colors[0] = g_pulse_tint_kind_2_8_color_a;
        tint_colors[1] = g_pulse_tint_kind_2_8_color_b[0];
        phase_step = g_pulse_tint_kind_8_speed * 0.00029088825f;
        goto join;
c2:
        tint_colors[0] = g_pulse_tint_kind_2_8_color_a;
        tint_colors[1] = g_pulse_tint_kind_2_8_color_b[0];
        phase_step = g_pulse_tint_kind_2_6_speed * 0.00029088825f;
        goto join;
c3:
        tint_colors[0] = g_pulse_tint_kind_3_color_a;
        tint_colors[1] = g_pulse_tint_kind_3_color_b[0];
        phase_step = g_pulse_tint_kind_2_6_speed * 0.00029088825f;
        goto join;
c4:
        tint_colors[0] = g_pulse_tint_kind_4_color_a;
        tint_colors[1] = g_pulse_tint_kind_4_color_b[0];
        phase_step = g_pulse_tint_kind_2_6_speed * 0.00029088825f;
        goto join;
c5:
        tint_colors[0] = g_pulse_tint_kind_5_color_a;
        tint_colors[1] = g_pulse_tint_kind_5_color_b[0];
        phase_step = g_pulse_tint_kind_2_6_speed * 0.00029088825f;
        goto join;
c6:
        tint_colors[0] = g_pulse_tint_kind_6_color_a;
        tint_colors[1] = g_pulse_tint_kind_6_color_b[0];
        phase_step = g_pulse_tint_kind_2_6_speed * 0.00029088825f;
        goto join;
c0:
        tint_colors[0] = g_pulse_tint_default_color_a;
        tint_colors[1] = g_pulse_tint_default_color_b[0];
        phase_step = g_pulse_tint_default_speed * 0.00029088825f;
join:
        new_phase = FastAddRotations(vars->phase, phase_step);
        vars->phase = new_phase;
        wave = FastSin(new_phase);
        moby->tint = FastTweenColor(tint_colors[0], tint_colors[1], wave * 0.5f + 0.5f);
        if (vars->stamp != g_pulse_tint_frame_counter) {
            for (entry = g_pulse_tint_group_id_lists[moby->group];
                 moby->group != 0xFF && moby->group <= g_pulse_tint_group_count && entry != 0 &&
                 ((entry != 0 && (short)entry[-1] >= 0) || entry == g_pulse_tint_group_id_lists[moby->group]);
                 entry++) {
                other = (L03Obj *)(g_pulse_tint_moby_base[0] + ((*entry & 0x7FFF) << 8));
                if (other == 0)
                    break;
                other->state->stamp = g_pulse_tint_frame_counter;
            }
            gfx_add_draw_callback_first(part_spawn_at_attachment_points, moby);
        }
    }
}

extern float FastVecLength(float *);

extern float fast_arc_tan(float, float);

extern float FastAddRotations(float, float);

/* The level's own copies of the helpers this function calls, at another address in every level
   that has them. */
extern void ref_L03_003C4240_00(unsigned char *, float);

extern void ref_L03_003C4240_01(unsigned char *, void *, int, float, float, float);

extern int ref_L03_003C4240_02(void *, void *, void *);

extern void ref_L03_003C4240_03(void *, void *);

/* Two level constants read through $gp: they sit in the resident image at another address in
   every level that has this function. */
extern float g_turn_move_accel __attribute__((sda));

extern float g_turn_move_speed __attribute__((sda));

/* Turns the object with its state: it stops when the state has no time left, otherwise it
   spreads the turn over the frame and lets the state and the object react to it. */
void moby_turn_toward_move_direction(Moby *object) {
    MobyTurnVars *vars = object->pvars;
    Moby *target;
    float turnValue;
    float turnSize;

    turnValue = FastVecLength(vars->unk_1B0);
    if (turnValue <= 0.0f)
        return;
    turnSize = FastVecLength(vars->unk_1B0);
    if (turnSize > 0.016666668f) {
        turnValue = fast_arc_tan(vars->unk_1B0[0], vars->unk_1B0[1]);
        turnValue = FastAddRotations(turnValue, 3.14159274f);
        ref_L03_003C4240_00(object, turnValue);
    }
    ref_L03_003C4240_01(object, object->position, 0x10, object->rot[2],
                        g_turn_move_speed * 0.016666668f,
                        g_turn_move_accel * 0.00027777778f);
    ref_L03_003C4240_02(vars->unk_220, object->position, (unsigned char *)vars + 0x368);
    target = vars->target;
    if (target != 0) {
        if (target->oclass == MOBY_CLASS_BRIDGEBOT || target->oclass == 0x93C /* moby class 2364 */ ||
            target->oclass == 0x964)
            ref_L03_003C4240_03(vars->target, object->position);
    }
}
