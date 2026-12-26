#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VaporizerVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s16 unk_20;
} VaporizerVars;

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDrawVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x10];
    /* 0x24 */ u32 unk_24;
} GfxDrawVars;

/* A body whose retail bytes address its global through $gp in ordinary flow: the assembler
   only selects that form when the back end emits the .extern size directive, which the
   pinned profile does at -G8 (see docs/build/compiler-notes.md). */

extern unsigned char *g_health_drain_moby __attribute__((sda));

/* Creates the health drain slots object and remembers it in a level global. */
unsigned char *health_drain_slots_create(int unused)
{
    Moby *moby = CreateMoby(0xD04 /* moby class 3332 */);

    if (moby != 0) {
        unsigned int init_value = 0xFF;

        g_health_drain_moby = moby;
        moby->draw_dist = init_value;
        moby->state = 1;
        moby->update_dist = init_value;
    }
    return moby;
}

/* Per-frame update of the player's gadget table: it walks the records of one table
   entry, scales each record's pair of floats and asks the slot manager to refresh
   them, then folds the two level globals into the table's offset. */

extern float g_vaporizer_chain_phase __attribute__((sda));

extern float g_vaporizer_chain_phase_step __attribute__((sda));

extern char *level_get_slot_body(int a0, int a1);

extern float FastAddRotations(float a0, float a1);

extern void vaporizer_set_chain_joint_offset(char *rec, int index);

extern int FastDecTimer(char *a0);

/* Updates the Vaporizer joint chain each frame: it fires each joint, eases a shared offset back toward zero, and returns 1 when the chain timer has run out. */
int vaporizer_update_joint_chain(Moby *moby)
{
    VaporizerVars *state;
    char *table;
    char *base;
    char *rec;
    int index;
    int count;
    int i = 0;
    float value;

    state = moby->pvars;
    table = level_get_slot_body(MOBY_CLASS_VAPORIZER, state->unk_1A);
    index = state->unk_18;
    base = *(char **)(table + index * 4);
    count = state->unk_20;
    if (count > 0) {
        rec = base;
        do {
            *(float *)(rec + 0x20) = FastAddRotations(*(float *)(rec + 0x20), *(float *)(rec + 0x28));
            vaporizer_set_chain_joint_offset(base, i);
            rec += 0x30;
            i++;
        } while (i < count);
    }
    value = g_vaporizer_chain_phase;
    if (value > 7.0f) {
        g_vaporizer_chain_phase = 0.0f;
    } else if (value < -7.0f) {
        g_vaporizer_chain_phase = 0.0f;
    }
    g_vaporizer_chain_phase = g_vaporizer_chain_phase - g_vaporizer_chain_phase_step;
    if (g_vaporizer_chain_phase <= -4.0f) {
        g_vaporizer_chain_phase = g_vaporizer_chain_phase + 4.0f;
    }
    return FastDecTimer((char *)state + 0x22) == 0;
}

/* func_L00_003EFA98 and func_L00_003EFD00: two 64-face quad renderers. Each builds a textured
   packet from the level's $gp tuning words, scales a diagonal matrix by the object's size, and
   per face takes four corners and UVs from the face table, transforms them through the matrix,
   the object's basis (0xC0) and position (0x10) plus an offset, and draws the quad. */

typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;
typedef struct {
    Vector vertex[4];
    unsigned int color[4];
    float uv[4][2];
    long f70, f78, f80, flags;
} RenderPacket;

extern int g_sphere_quad_flag_base __attribute__((sda));
extern int g_sphere_quad_flag_field_a __attribute__((sda));
extern int g_sphere_quad_flag_field_b __attribute__((sda));
extern int g_sphere_quad_flag_field_c __attribute__((sda));
extern int g_sphere_quad_flag_field_high __attribute__((sda));
extern int g_sphere_quad_texture_id __attribute__((sda));
extern int g_sphere_quad_base_color __attribute__((sda));
extern float g_sphere_quad_corner_scale __attribute__((sda));
extern Vector g_quad_sphere_vertices[];
extern short g_quad_sphere_quad_indices[][4][2];
extern float g_quad_sphere_uvs[][2];
extern long long GetEffectTextureDescriptor(int id);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void gravity_get_up_direction(char *, char *, int);
extern void draw_world_quad(void *packet, void *frame, int mode);

/* Draws a ball made of 64 textured quads around the object, a larger and flatter version than the next function. */
void gfx_draw_quad_sphere_large(Moby *object)
{
    RenderPacket packet;
    Vector matrix[3];
    Vector offset;
    GfxDrawVars *state = object->pvars;
    Vector *origin;
    float *u_base, *v_base;
    int face, corner;
    unsigned int color;
    long flags;
    float quarter;

    packet.f78 = GetEffectTextureDescriptor(g_sphere_quad_texture_id);
    flags = (long)g_sphere_quad_flag_base;
    flags |= (long)g_sphere_quad_flag_field_a << 2;
    flags |= (long)g_sphere_quad_flag_field_b << 4;
    flags |= (long)g_sphere_quad_flag_field_c << 6;
    flags |= (long)g_sphere_quad_flag_field_high << 32;
    packet.f80 = 0xFF9000000260L;
    packet.flags = flags;
    packet.f70 = 0;
    quarter = 0.25f;
    vec_clear_128(&matrix[0]);
    vec_clear_128(&matrix[1]);
    vec_clear_128(&matrix[2]);
    matrix[0].v[0] = state->unk_10 + state->unk_10;
    matrix[1].v[1] = state->unk_10 + state->unk_10;
    matrix[2].v[2] = state->unk_10 * quarter;
    color = g_sphere_quad_base_color + (state->unk_24 << 24);
    packet.color[3] = color;
    packet.color[2] = color;
    packet.color[1] = color;
    packet.color[0] = color;
    gravity_get_up_direction(object->position, (char *)&offset, 1);
    FastVecScale(&offset, &offset, quarter);
    u_base = &packet.uv[0][0];
    v_base = &packet.uv[0][1];
    for (face = 0; face < 64; face++) {
        origin = (Vector *)object->position;
        for (corner = 0; corner < 4; corner++) {
            Vector *position = &g_quad_sphere_vertices[g_quad_sphere_quad_indices[face][corner][0]];
            int uv = g_quad_sphere_quad_indices[face][corner][1];

            FastVecScale(&packet.vertex[corner], position, g_sphere_quad_corner_scale);
            u_base[corner * 2] = g_quad_sphere_uvs[uv][0];
            v_base[corner * 2] = g_quad_sphere_uvs[uv][1];
            matrix_mul_vec3(&packet.vertex[corner], &packet.vertex[corner], matrix);
            matrix_mul_vec3(&packet.vertex[corner], &packet.vertex[corner], object->rot_rows);
            FastVecAdd(&packet.vertex[corner], &packet.vertex[corner], origin);
            FastVecAdd(&packet.vertex[corner], &packet.vertex[corner], &offset);
        }
        draw_world_quad(&packet, 0, 0);
    }
}

/* Draws a ball made of 64 textured quads around the object, a smaller version of the previous function. */
void gfx_draw_quad_sphere_small(Moby *object)
{
    RenderPacket packet;
    Vector matrix[3];
    Vector offset;
    GfxDrawVars *state = object->pvars;
    Vector *origin;
    float *u_base, *v_base;
    int face, corner;
    unsigned int color;
    long flags;

    packet.f78 = GetEffectTextureDescriptor(g_sphere_quad_texture_id);
    flags = (long)g_sphere_quad_flag_base;
    flags |= (long)g_sphere_quad_flag_field_a << 2;
    flags |= (long)g_sphere_quad_flag_field_b << 4;
    flags |= (long)g_sphere_quad_flag_field_c << 6;
    flags |= (long)g_sphere_quad_flag_field_high << 32;
    packet.f80 = 0xFF9000000260L;
    packet.flags = flags;
    packet.f70 = 0;
    vec_clear_128(&matrix[0]);
    vec_clear_128(&matrix[1]);
    vec_clear_128(&matrix[2]);
    matrix[0].v[0] = state->unk_10;
    matrix[1].v[1] = state->unk_10;
    matrix[2].v[2] = state->unk_10 * 0.125f;
    color = g_sphere_quad_base_color + (state->unk_24 << 24);
    packet.color[3] = color;
    packet.color[2] = color;
    packet.color[1] = color;
    packet.color[0] = color;
    gravity_get_up_direction(object->position, (char *)&offset, 1);
    FastVecScale(&offset, &offset, 0.25f);
    u_base = &packet.uv[0][0];
    v_base = &packet.uv[0][1];
    for (face = 0; face < 64; face++) {
        origin = (Vector *)object->position;
        for (corner = 0; corner < 4; corner++) {
            Vector *position = &g_quad_sphere_vertices[g_quad_sphere_quad_indices[face][corner][0]];
            int uv = g_quad_sphere_quad_indices[face][corner][1];

            FastVecScale(&packet.vertex[corner], position, g_sphere_quad_corner_scale);
            u_base[corner * 2] = g_quad_sphere_uvs[uv][0];
            v_base[corner * 2] = g_quad_sphere_uvs[uv][1];
            matrix_mul_vec3(&packet.vertex[corner], &packet.vertex[corner], matrix);
            matrix_mul_vec3(&packet.vertex[corner], &packet.vertex[corner], object->rot_rows);
            FastVecAdd(&packet.vertex[corner], &packet.vertex[corner], origin);
            FastVecAdd(&packet.vertex[corner], &packet.vertex[corner], &offset);
        }
        draw_world_quad(&packet, 0, 0);
    }
}

extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float math_random_float_range(float,float);
extern float math_random_signed_float_range(float,float);
extern float g_vaporizer_joint_angle_min __attribute__((sda));
extern float g_vaporizer_joint_angle_max __attribute__((sda));
extern float g_vaporizer_joint_angle_step __attribute__((sda));
extern float g_vaporizer_joint_length __attribute__((sda));
extern float g_vaporizer_joint_spin_min __attribute__((sda));
extern float g_vaporizer_joint_spin_max __attribute__((sda));

/* One 0x30-byte joint of the chain func_L00_003F5870 lays out. */
typedef struct {
    float offset[4];
    float position[4];
    float angle;
    float length;
    float f28;
    float f2c;
} L00Joint;

/* Places one joint of a table entry's chain at `position`: its angle, length and two
   rates come from level tuning values, then func_L00_003F5870 lays out its offset and
   the entry's joint count advances. The record offset is computed once and added to the
   reloaded chain pointer at every store, as retail's addu order shows. */
/* Adds one new joint to the Vaporizer chain at the given position with random-looking angle and speed values. */
void vaporizer_add_chain_joint(Moby *object, char *position)
{
    VaporizerVars *state = object->pvars;
    char **table = (char **)level_get_slot_body(0xc04, state->unk_1A);
    short index = state->unk_20;
    char **entry;
    int offset = index * 0x30;
    entry = (char **)((state->unk_18 << 2) + (int)table);
    qcopy(((L00Joint *)(offset + (int)*entry))->position, position);
    ((L00Joint *)(offset + (int)*entry))->angle = math_wrap_angle_to_pi(IntToFloat(index) * 0.017453294f * g_vaporizer_joint_angle_step);
    ((L00Joint *)(offset + (int)*entry))->f28 = math_random_float_range(g_vaporizer_joint_angle_min, g_vaporizer_joint_angle_max) * 0.017453294f;
    ((L00Joint *)(offset + (int)*entry))->length = g_vaporizer_joint_length;
    ((L00Joint *)(offset + (int)*entry))->f2c = math_random_signed_float_range(g_vaporizer_joint_spin_min, g_vaporizer_joint_spin_max) * 0.016666668f;
    vaporizer_set_chain_joint_offset(*entry, index);
    ((unsigned short)state->unk_20)++;
}

/* BEGIN v2340 func_L00_003F0CC8 */

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;
typedef struct {
    Vector impulse;
    int owner, flags;
    unsigned char enabled, kind;
    unsigned short object_class;
    float damage;
    int active;
} DamageRequest;

typedef struct {
    int pending, timer;
    char *first, *second;
    int light;
    float radius;
} EffectState;
typedef struct {
    int reserved[2];
    float intensity;
    int flags;
    Vector position;
} Light;
extern Vector g_camera_l00_position, g_hero_l00_position;
extern float g_lightning_burst_angles[137][2];
extern char *g_area_hit_targets[];
extern Light g_light_table[];
extern int g_lightning_burst_object __attribute__((sda));
extern float math_random_angle(void);
extern float IntToFloat(int);
extern float math_square(float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void FastVecSub(Vector *, const Vector *, const Vector *);
extern void vec_scale_to_length(Vector *, const Vector *, float);
extern int CollLine(Vector *, Vector *, int, char *, int);
extern void part_claim_lightning_bolt(char *, Vector *, int);
extern void part_claim_debris_piece(char *);
extern int fast_dec_word_timer(int *);
extern int coll_process_hit(Vector *, int, char *, DamageRequest *, float);
extern void make_hit_descriptor(char *, int, int, float, Quad16 *);
extern void QueueMobyImpact(char *, DamageRequest *);
/* Retail passes the object in $a0 although the matched definition in src/game/hero/hero_check_hit_by_object.c
   takes no parameters, so this caller declares it without a prototype. */
extern void math_init_random_direction_table();
extern void part_init_trail_sparkle_pairs(void *);
extern void DeleteMoby(void *);
extern void gfx_free_point_light(int);
extern float FastCos(float);
extern int FloatToInt(float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern void euler_rotation_basis(Vector *, const Vector *);
extern void part_update_debris_pieces(int);
extern void part_update_trail_nodes(s8 *);
extern void part_update_lightning_bolts(char *);
/* The binder: func_L00_002E6EF8 in most programs, a per-level variant in levels 08, 09, 19 and 30. */
extern void ref_L00_003F0CC8_00(void (*)(void *), void *);
extern void gfx_update_screen_fade(void *);

/* Updates the lightning burst around the hero: sparks fly out, then nearby enemies are hurt and pushed away, then the glow fades and the object removes itself. */
void hero_lightning_burst_update(Moby *object)
{
    Vector point;
    DamageRequest request;
    DamageRequest *req;
    EffectState *state = object->pvars;
    char **hit;
    char *satellite;
    Light *light;
    int count, remaining, i;
    float progress, first_angle, second_angle;

    qcopy(object->position, g_hero.moby->position);
    switch (object->state) {
    case 0:
        object->state = 1;
        state->timer = 60;
        state->radius = 0.0f;
        for (i = 0; i < 137; i++) {
            g_lightning_burst_angles[i][0] = math_random_angle();
            g_lightning_burst_angles[i][1] = math_random_angle();
        }
    case 1:
        object->state = 2;
    case 2:
        progress = IntToFloat(state->timer);
        progress /= IntToFloat(60);
        state->radius = math_square(1.0f - progress) * 15.0f;
        if (state->timer % 3 == 0) {
            first_angle = math_random_angle();
            second_angle = math_random_angle();
            vec_build_spherical_offset(point.v, state->radius, first_angle, second_angle);
            FastVecAdd(&point, &point, (Vector *)g_hero.motion.body_center);
            if (CollLine((Vector *)g_hero.motion.body_center, &point, 0, g_hero.moby, 0) != 0)
                qcopy(&point, &g_hero_l00_position);
            part_claim_lightning_bolt(object, &point, 10);
        }
        if (state->timer < 10 && (state->timer & 7) == 0)
            part_claim_debris_piece(object);
        if (fast_dec_word_timer(&state->timer) != 0) {
            state->timer = 120;
            object->state = 3;
            count = coll_process_hit((Vector *)g_hero.motion.body_center, 0, object, 0, 15.0f);
            if (count > 0) {
                hit = g_area_hit_targets;
                remaining = count;
                do {
                    req = &request;
                    if ((*(unsigned long long *)(*hit + 0x30) & 0x500000000000ULL) != 0 &&
                        *hit != g_hero.moby && *(short *)(*hit + 0xaa) != 0xce7 /* moby class 3303 */ &&
                        *(short *)(*hit + 0xaa) != MOBY_CLASS_SPACE_TOURIST) {
                        FastVecSub(&point, (Vector *)(*hit + 0x10), (Vector *)g_hero.motion.body_center);
                        vec_scale_to_length(&point, &point, 1.0f);
                        /* The incoming request impulse is not initialized in retail. */
                        vec_scale_to_length(&req->impulse, &req->impulse, 1.0f);
                        make_hit_descriptor((char *)req, (int)object, 0x830000, 30.0f, (Quad16 *)&point);
                        request.impulse.word = point.word;
                        request.active = 1;
                        request.impulse.v[3] = 5627.9248f;
                        request.enabled = 5;
                        request.kind = 3;
                        request.object_class = *(unsigned short *)(*hit + 0xaa);
                        QueueMobyImpact(*hit, req);
                    }
                    ++hit;
                } while (--remaining != 0);
            }
            math_init_random_direction_table(object);
        }
        break;
    case 3:
        if ((state->timer & 7) == 0) part_claim_debris_piece(object);
        fast_dec_word_timer(&state->timer);
        part_init_trail_sparkle_pairs(object);
        if (state->timer == 40) object->state = 4;
        break;
    case 4:
        if (fast_dec_word_timer(&state->timer) != 0 && state->pending == 0) {
            if (state->first != 0) DeleteMoby(state->first);
            if (state->second != 0) DeleteMoby(state->second);
            if (state->light != -1) gfx_free_point_light(state->light);
            g_lightning_burst_object = 0;
            DeleteMoby(object);
            return;
        }
        break;
    }
    progress = IntToFloat(state->timer) / IntToFloat(120);
    progress = 1.0f - progress;
    progress *= 6.2831855f;
    progress -= 3.1415927f;
    progress = FastCos(progress);
    progress = (progress + 1.0f) * 0.5f;
    if (state->first != 0) {
        **(int **)(state->first + 0x68) = FloatToInt(progress * 32.0f);
        *(float *)(state->first + 0xf8) = FastAddRotations(*(float *)(state->first + 0xf8), 0.052359887f);
        satellite = state->first;
        euler_rotation_basis((Vector *)(satellite + 0xc0), (Vector *)(satellite + 0xf0));
        *(float *)(state->first + 0xc0) *= 0.5f;
        *(float *)(state->first + 0xd4) *= 0.5f;
        *(float *)(state->first + 0xe8) = progress * 1.5f;
        qcopy(state->first + 0x10, g_hero.moby->position);
    }
    if (state->second != 0) {
        **(int **)(state->second + 0x68) = FloatToInt(progress * 32.0f);
        *(float *)(state->second + 0xf8) = fast_subtract_rotations(*(float *)(state->second + 0xf8), 0.052359887f);
        satellite = state->second;
        euler_rotation_basis((Vector *)(satellite + 0xc0), (Vector *)(satellite + 0xf0));
        *(float *)(state->second + 0xe8) = progress;
        qcopy(state->second + 0x10, g_hero.moby->position);
    }
    if (state->light != -1) {
        light = &g_light_table[state->light];
        vec_scale_to_length(&point, (Vector *)g_hero.ground_normal, 0.5f);
        FastVecAdd(&light->position, (Vector *)g_hero.moby->position, &point);
        FastVecSub(&point, &g_camera_l00_position, &light->position);
        vec_scale_to_length(&point, &point, 0.15f);
        FastVecAdd(&light->position, &light->position, &point);
        light->intensity = progress;
        light->position.v[3] = 5.0f;
        light->flags = 0;
    }
    part_update_debris_pieces((int)object);
    part_update_trail_nodes((s8 *)object);
    part_update_lightning_bolts(object);
    ref_L00_003F0CC8_00(gfx_update_screen_fade, object);
}
