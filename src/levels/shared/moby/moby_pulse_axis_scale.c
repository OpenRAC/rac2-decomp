#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyPulseVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} MobyPulseVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ColorVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s32 red;
    /* 0x14 */ s32 target_14;
    /* 0x18 */ s32 target_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ s32 color_a;
    /* 0x34 */ s32 color_b;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x18];
    /* 0x64 */ s32 cuboid_index;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
} ColorVars;

/* The private data of the object, as far as this file uses it. */
typedef struct Target2Vars {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ void *unk_3C;
} Target2Vars;

/* func_L00_003F8280: a 16-byte vector with a quadword view, the 4-row basis the vertex
   transform reads (three axes and a position) and the 144-byte packet with a quad's vertices,
   colours and UVs. */
typedef unsigned int QuadWord __attribute__((mode(TI)));
typedef union { QuadWord word; float v[4]; } Vector;
typedef struct { Vector row[3]; Vector position; } Frame;
typedef struct {
    Vector vertex[4];
    unsigned int color[4];
    float uv[4][2];
    long f70, f78, f80, flags;
} RenderPacket;

extern Vector g_billboard_corner_table[4];
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern void gfx_world_to_screen_unit(int, float *, float *);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);

/* The 0x50-stride record table both walkers below scan; the retail reaches it through $gp in
   ordinary flow, which the assembler only selects from a bare symbol operand. */
extern char *D_L00_001B2BB4_1 __attribute__((sda));

extern void func_002833F0_1(char *a, char *b);

extern float func_00283198_1(float value);

extern void func_00282D30_3(char *a, char *b, float value);

extern float func_00283B98_3(float value, float scale);

extern int moby_is_in_special_class_range(char *object);

extern float *moby_get_private_value_0(char *object);

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;

typedef struct AnalysisConditionalContext {
    unsigned char prefix_00[0x10];
    float vector_10[4];
    unsigned int field_20;
    unsigned int active_24;
} AnalysisConditionalContext;

extern void func_002FDBD8_5(float scale, AnalysisConditionalContext *context,
                                    float *vector, int mode);

extern void func_00282D30_2(char *dst, char *src, float scale);

extern void func_00282CF0_9(char *local, char *first, char *second);

extern void func_00282CC0_15(char *target, char *first, char *local);

#ifndef RAC2_T_VEC16_FC936841D
#define RAC2_T_VEC16_FC936841D
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec16;
#endif

extern void func_00282F20_1(char *, char *, float);

extern void FastVecCross(char *, char *, char *);

extern int save_is_record_value(int, int);

extern void func_0029F338_1(char *);

extern void RenderTwoLayerEffectStrip(char *);

extern void vaporizer_bolt_draw_beam_rings(char *);

extern void vaporizer_bolt_draw_sparks(char *);

extern char *level_get_slot_body(int a0, int a1);

extern char *level_get_slot_header(int a0, int a1);

extern int FastDecTimer(char *a0);

extern float FastAddRotations(float a0, float a1);

#ifndef RAC2_T_NODE16_FE48725C6
#define RAC2_T_NODE16_FE48725C6
typedef struct Node16 Node16;
#endif

#ifndef RAC2_T_NODE104_FE48725C6
#define RAC2_T_NODE104_FE48725C6
typedef struct Node104 Node104;
#endif

#ifndef RAC2_T_NODE24_FE48725C6
#define RAC2_T_NODE24_FE48725C6
typedef struct Node24 Node24;
#endif

struct Node16 {
    short h0;
    unsigned char pad2[2];
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
};

struct Node104 {
    unsigned char pad0[16];
    Node16 *p16;
};

struct Node24 {
    unsigned char pad0[52];
    unsigned short h52;
    unsigned char pad54[50];
    Node104 *p104;
};

#ifndef RAC2_T_OBJ_FE48725C6
#define RAC2_T_OBJ_FE48725C6
typedef struct ParticleColorLink {
    unsigned char pad0[4];
    union {
        int f4;
        struct {
            unsigned char b4;
            unsigned char b5;
            short h6;
        } b;
    } u;
    unsigned char pad8[12];
    Node24 *f24;
} ParticleColorLink;
#endif

extern void func_002A0488_1(Node24 *a, unsigned char b, unsigned char c, unsigned char d);

/* Family 40487154aa250cc8: fixed-field addend writes into one resource record. */
/* Makes the object pulse: it scales its three axes by wobbling amounts and eases the wobble values back. */
void moby_pulse_axis_scale(Moby *object)
{
    MobyPulseVars *data;
    float x;
    float y;
    float z;

    data = object->pvars;
    func_002833F0_1(object->rot_rows, object->rot);
    x = func_00283198_1(data->unk_04) * 0.15f + 0.35000002f;
    y = func_00283198_1(data->unk_08) * 0.15f + 0.35000002f;
    z = func_00283198_1(data->unk_0C) * 0.15f + 0.35000002f;
    func_00282D30_3(object->rot_rows, object->rot_rows, x);
    func_00282D30_3(object->rot_rows[1], object->rot_rows[1], y);
    func_00282D30_3(object->rot_rows[2], object->rot_rows[2], z);
    data->unk_04 = func_00283B98_3(data->unk_04, 0.5f);
    data->unk_08 = func_00283B98_3(data->unk_08, 0.5f);
    data->unk_0C = func_00283B98_3(data->unk_0C, 0.5f);
}

/* calls two guards and returns 1 only when both succeed and the object's float field is not positive */
/* Says whether the object can be used as a target, which needs both checks to pass and its health to be zero or less. */
int weapon_can_target_object(char *object)
{
    float *info;

    if (moby_is_in_special_class_range(object) != 0)
        return 0;
    info = moby_get_private_value_0(object);
    if (info == 0)
        return 0;
    if (0.0f < *info)
        return 0;
    return 1;
}


/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
/* Draws the aiming effect of a weapon object while its active flag is set. */
void weapon_draw_aim_effect(AnalysisOwner *owner)
{
    AnalysisConditionalContext *context = owner->context_68;
    if (context->active_24 != 0) {
        func_002FDBD8_5(1.0f, context, context->vector_10, 0);
    }
}

/* func_L00_003EED10 uses its dedicated quadword-copy profile. */

/* func_L00_003EEE20 is defined in L00_003EEE20-g.c. */


/* func_L00_003EF3E0 uses its dedicated quadword-copy profile. */

extern int g_blast_moby __attribute__((sda));

/* Clears an effect flag. */
void effect_clear_flag(void)
{
    g_blast_moby = 0;
}

extern int g_blast_moby __attribute__((sda));

extern int g_blast_alloc_base __attribute__((sda));

/* Clears the effect record table pointer and an effect flag. */
void effect_clear_records_and_flag(void)
{
    g_blast_alloc_base = 0;
    g_blast_moby = 0;
}


extern int fast_bsphere_check(char *local, float value);

/* func_L00_003EFA00 is in L00_003EFA00-qcopy.c (its own file: the quadword-copy profile). */

/* func_L00_003EFA98 and func_L00_003EFD00 are in L00_003EE100-g8.c (their tuning words are
   read through $gp). */

typedef int TI128_FF58 __attribute__((mode(TI)));
typedef struct { TI128_FF58 position, normal, velocity; char *owner; int value, phase; float scale; int first, last; } EffectRecord_FF58;
extern EffectRecord_FF58 *D_L00_001B2BB4_2[] __attribute__((sda));
extern void func_00282F20_2(char *, char *, float);
extern void func_00282CC0_2(char *, char *, char *);
extern void func_00282DD8_2(char *, char *, char *);
extern float math_random_angle(void);
extern void *func_L00_003F0198_2(char *, int, float, float, int);
extern float func_00283B98_4(float, float);

/* The record is reached through three handles (entry for the header and the first trail,
   shape for the position/velocity block and the second): that is what reproduces retail's
   saved-register assignment. */
/* Starts a new trail effect in a free record slot, then steps it 100 times to fill in its shape. */
void part_spawn_trail_record(char *owner, int value, char *direction, char *position, float scale)
{
    TI128_FF58 local;
    EffectRecord_FF58 *base = D_L00_001B2BB4_2[0];
    EffectRecord_FF58 *record;
    char *velocity;
    char *normal;
    EffectRecord_FF58 *entry;
    int slot;
    int step;
    EffectRecord_FF58 *shape;
    float angle;

    slot = -1;
    while (++slot <= 0) {
        velocity = (char *)&base[slot].velocity;
        record = base + slot;
        normal = (char *)&base[slot].normal;
        entry = record;
        if (entry->owner != 0)
            continue;
        entry->value = value;
        record->scale = scale;
        entry->owner = owner;
        record->phase = 0;
        shape = record;
        qcopy(&shape->position, position);
        qcopy(velocity, direction);
        ((float *)&shape->velocity)[2] = *(float *)(owner + 0x18);
        func_00282F20_2((char *)&local, position, 2.0f);
        func_00282CC0_2((char *)&local, (char *)&local, velocity);
        func_00282DD8_2(normal, velocity, (char *)&local);
        angle = math_random_angle();
        for (step = 99; step >= 0; step--) {
            func_L00_003F0198_2((char *)entry, 2, angle, 0.0f, 0);
            func_L00_003F0198_2((char *)shape, 0, angle, 0.0f, 0);
            angle = func_00283B98_4(angle, 0.06346652f);
        }
        entry->first = 0;
        entry->last = 0;
        break;
    }
}

extern int fast_dec_word_timer(char *p);

extern void blast_update_pool_records(char *rec);

/* Updates every effect record that belongs to the given object and frees those whose timer has run out. */
void effect_update_owner_records(char *owner_moby)
{
    char *rec;
    int i;
    int offset;

    offset = 0;
    i = 0;
    do {
        i--;
        rec = (char *)(offset + (int)D_L00_001B2BB4_1);
        if (*(int *)(rec + 0x30) == (int)owner_moby) {
            if (fast_dec_word_timer(rec + 0x34) != 0 && *(int *)(rec + 0x38) == 0)
                *(int *)(rec + 0x30) = 0;
            blast_update_pool_records(rec);
        }
        offset += 0x50;
    } while (i >= 0);
}

extern void part_respawn_owner_particles(char *rec);

/* Goes through the effect records of the given object and draws each one. */
void effect_draw_owner_records(char *owner_moby)
{
    char *rec;
    int i;
    int offset;

    offset = 0;
    i = 0;
    do {
        i--;
        rec = (char *)(offset + (int)D_L00_001B2BB4_1);
        if (*(int *)(rec + 0x30) == (int)owner_moby)
            part_respawn_owner_particles(rec);
        offset += 0x50;
    } while (i >= 0);
}



extern char *g_blast_l00_pool_2 __attribute__((sda));

extern void ref_L00_003F09A0_00(char *rec, float f1, int a1, int a2, int a3,
                                float f2, int a4, float f3);

/* Finds all particles that belong to the given object and respawns them. */
void part_respawn_owner_particles(char *owner_moby)
{
    char *rec;
    int i;

    for (i = 0; i < 320; i++) {
        rec = (char *)(i * 128 + (int)g_blast_l00_pool_2);
        if (*(int *)(rec + 0x7C) == (int)owner_moby)
            ref_L00_003F09A0_00(rec, *(float *)(rec + 0x48), *(int *)(rec + 0x68),
                                *(int *)(rec + 0x60), 46, *(float *)(rec + 0x34),
                                *(int *)(rec + 0x70), 0.25f);
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
/* Sets a block of four quad corner vectors and packet fields to their starting values. */
void gfx_init_quad_packet_block(char *entry)
{
    *(long long *)(entry + 112) = 0LL;
    *(int *)(entry + 80) = 0;
    *(int *)(entry + 84) = 0;
    *(float *)(entry + 88) = 1.0f;
    *(int *)(entry + 92) = 0;
    *(int *)(entry + 96) = 0;
    *(float *)(entry + 100) = 1.0f;
    *(float *)(entry + 104) = 1.0f;
    *(float *)(entry + 108) = 1.0f;
    *(float *)(entry + 8) = -1.0f;
    *(float *)(entry + 24) = 1.0f;
    *(float *)(entry + 40) = -1.0f;
    *(float *)(entry + 56) = 1.0f;
    *(float *)(entry + 4) = -1.0f;
    *(float *)(entry + 36) = 1.0f;
    *(float *)(entry + 52) = 1.0f;
    *(int *)(entry + 0) = 0;
    *(int *)(entry + 16) = 0;
    *(int *)(entry + 32) = 0;
    *(int *)(entry + 48) = 0;
    *(float *)(entry + 12) = 1.0f;
    *(float *)(entry + 28) = 1.0f;
    *(float *)(entry + 44) = 1.0f;
    *(long long *)(entry + 128) = 280993940374112LL;
    *(float *)(entry + 20) = -1.0f;
    *(float *)(entry + 60) = 1.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
/* Scales four vectors in a row by the same amount. */
void vec_scale_four_c(char *vectors, float scale)
{
    func_00282D30_2(vectors, vectors, scale);
    func_00282D30_2(vectors + 16, vectors + 16, scale);
    func_00282D30_2(vectors + 32, vectors + 32, scale);
    func_00282D30_2(vectors + 48, vectors + 48, scale);
}

extern void ref_L00_003F0B10_00(char *pkt);

extern void ref_L00_003F0B10_01(char *, float);

extern long long GetEffectTextureDescriptor(char *p);

extern float fast_arc_tan(float x, float y);

extern float vec_distance_xy(char *p, float *v);

extern void euler_to_matrix(float *matrix, float *quat);

extern void FastVecSub(char *off, char *v, char *pos);

extern void vec_scale_to_length(char *dst, char *src, float angle);

extern void draw_world_quad(char *pkt, float *matrix, int mode);

/* The vector the aim helpers read, at 0x001B8C80; per level at its own copy. */
#ifndef RAC2_T_AIMVEC_F0B10
#define RAC2_T_AIMVEC_F0B10
typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} Aimvec_F0b10;
#endif

extern Aimvec_F0b10 g_camera_l00_state;

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
/* Draws a flat sprite at a position that turns to face the camera. */
void gfx_draw_camera_facing_sprite_d(char *pos, int color_base, int alpha, char *texture, int flag_bits,
                       float size, float roll, float pull)
{
    char packet[144];
    float matrix[16];
    float quat[4];
    float offset[4];
    long long texture_key;

    ref_L00_003F0B10_00(packet);
    texture_key = GetEffectTextureDescriptor(texture);

    *(long long *)(packet + 136) = ((long long)flag_bits << 2) | 0x8000000040LL;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(int *)(packet + 76) = color_base + (alpha << 24);
    *(int *)(packet + 72) = color_base + (alpha << 24);
    *(int *)(packet + 68) = color_base + (alpha << 24);
    *(int *)(packet + 64) = color_base + (alpha << 24);
    *(long long *)(packet + 112) = 0LL;
    *(long long *)(packet + 120) = texture_key;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l00_state.x_140 - *(float *)(pos + 0),
                            g_camera_l00_state.y_144 - *(float *)(pos + 4));
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, &g_camera_l00_state.x_140),
                             g_camera_l00_state.z_148 - *(float *)(pos + 8));
    quat[0] = roll;

    euler_to_matrix(matrix, quat);
    FastVecSub(offset, &g_camera_l00_state.x_140, pos);
    vec_scale_to_length(offset, offset, pull);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    ref_L00_003F0B10_01(packet, size);
    draw_world_quad(packet, matrix, 0);
}


/* func_L00_003F1300 is defined in L00_003F1300-g8.c. */

extern int g_lightning_burst_object __attribute__((sda));

/* Clears the flag that says the lightning burst exists. */
void lightning_burst_clear_active_flag(void)
{
    g_lightning_burst_object = 0;
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
/* Sets a block of four quad corner vectors and packet fields to their starting values. */
void gfx_init_quad_packet_block_copy(char *entry)
{
    *(long long *)(entry + 112) = 0LL;
    *(int *)(entry + 80) = 0;
    *(int *)(entry + 84) = 0;
    *(float *)(entry + 88) = 1.0f;
    *(int *)(entry + 92) = 0;
    *(int *)(entry + 96) = 0;
    *(float *)(entry + 100) = 1.0f;
    *(float *)(entry + 104) = 1.0f;
    *(float *)(entry + 108) = 1.0f;
    *(float *)(entry + 8) = -1.0f;
    *(float *)(entry + 24) = 1.0f;
    *(float *)(entry + 40) = -1.0f;
    *(float *)(entry + 56) = 1.0f;
    *(float *)(entry + 4) = -1.0f;
    *(float *)(entry + 36) = 1.0f;
    *(float *)(entry + 52) = 1.0f;
    *(int *)(entry + 0) = 0;
    *(int *)(entry + 16) = 0;
    *(int *)(entry + 32) = 0;
    *(int *)(entry + 48) = 0;
    *(float *)(entry + 12) = 1.0f;
    *(float *)(entry + 28) = 1.0f;
    *(float *)(entry + 44) = 1.0f;
    *(long long *)(entry + 128) = 280993940374112LL;
    *(float *)(entry + 20) = -1.0f;
    *(float *)(entry + 60) = 1.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
/* Scales four vectors in a row by the same amount. */
void vec_scale_four_copy(char *vectors, float scale)
{
    func_00282D30_2(vectors, vectors, scale);
    func_00282D30_2(vectors + 16, vectors + 16, scale);
    func_00282D30_2(vectors + 32, vectors + 32, scale);
    func_00282D30_2(vectors + 48, vectors + 48, scale);
}

extern Aimvec_F0b10 g_camera_l00_state;

extern void ref_L00_003F1EB8_00(char *pkt);

extern void ref_L00_003F1EB8_01(char *, float);

/* Builds a 144-byte packet, aims a quaternion at the shared 0x001B8C80 vector from pos through three float helpers, derives an offset basis by a fourth, writes the last matrix row from pos plus that offset, then dispatches the packet. */
/* Draws a flat sprite at a position that turns to face the camera. */
void gfx_draw_camera_facing_sprite_copy(char *pos, int color_base, int alpha, char *texture, int flag_bits,
                       float size, float roll, float pull)
{
    char packet[144];
    float matrix[16];
    float quat[4];
    float offset[4];
    long long texture_key;

    ref_L00_003F1EB8_00(packet);
    texture_key = GetEffectTextureDescriptor(texture);

    *(long long *)(packet + 136) = ((long long)flag_bits << 2) | 0x8000000040LL;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(int *)(packet + 76) = color_base + (alpha << 24);
    *(int *)(packet + 72) = color_base + (alpha << 24);
    *(int *)(packet + 68) = color_base + (alpha << 24);
    *(int *)(packet + 64) = color_base + (alpha << 24);
    *(long long *)(packet + 112) = 0LL;
    *(long long *)(packet + 120) = texture_key;

    quat[3] = 0.0f;
    quat[2] = fast_arc_tan(g_camera_l00_state.x_140 - *(float *)(pos + 0),
                            g_camera_l00_state.y_144 - *(float *)(pos + 4));
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, &g_camera_l00_state.x_140),
                             g_camera_l00_state.z_148 - *(float *)(pos + 8));
    quat[0] = roll;

    euler_to_matrix(matrix, quat);
    FastVecSub(offset, &g_camera_l00_state.x_140, pos);
    vec_scale_to_length(offset, offset, pull);

    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;

    ref_L00_003F1EB8_01(packet, size);
    draw_world_quad(packet, matrix, 0);
}

/* func_L00_003F26C8 is defined in L00_003F26C8-qcopy.c. */

/* Derives a 16-byte element at index-1 from its index-2 and index-3 neighbours through two bound helpers; original game role is unknown. */
/* Computes the next point of a chain from the two points before it. */
void vec_compute_next_chain_point(Vec16 *object, int index)
{
    char local[16];

    func_00282CF0_9(local, (char *)&object[index - 2], (char *)&object[index - 3]);
    func_00282CC0_15((char *)&object[index - 1], (char *)&object[index - 2], local);
}

extern void DeleteMoby(char *);
extern int IsPointInCuboid(void *, int);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);
extern void func_L00_0036EF68(char *, int, int, int);

/* The binder both state paths hand the handler to: func_L00_002E6EF8 in eleven of the twelve
   programs, but level 09 calls its sibling variant (func_L08_002F2D10, another task array), so
   the call carries a name without an address. */
extern void ref_L00_003F3160_00(void *, void *);

extern void gfx_draw_lit_group_points(char *);

extern int g_tie_group_count __attribute__((sda));

extern unsigned short **g_level_reloc_record __attribute__((sda));

extern unsigned char *g_tie_table __attribute__((sda));

/* A three-state object whose record (the pointer at +0x68) carries a group index at +0, two
   RGB triples and two RGBA quadruples as separate bytes, a packed colour at +0x10 and a few
   angle and flag words. State 0 arms it: an index outside the group table releases the object;
   otherwise the two angles are turned into radians, the byte triples are packed into the words
   at +0x14, +0x18, +0x30 and +0x34, and the object is handed to the binder with
   func_L00_003F3518 as its handler (state 2), or parked in state 1 when the word at +0x1C is set.
   State 1 steps the angle at +0xC and eases the colour at +0x10 towards one of the two packed
   colours; when it changed, its three bytes go to every entity of the group's id list. State 2
   re-binds the handler. The two stores of the byte at +0x30 sit in the arms of the select: the
   record's word at +0x68 either supplies its low byte or the object gets 0xFF. */
/* Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. */
void color_l00_fade_update(Moby *moby)
{
    ColorVars *vars = moby->pvars;
    int group;
    int prev;
    int stamp;
    int color_a, color_b;
    int target;
    float angle;
    unsigned short *id_list;
    unsigned char *entity;
    int red, green, blue;

    switch (moby->state) {
    case 0:
        group = *(int *)vars;
        if (group >= g_tie_group_count || g_level_reloc_record[group] == 0 || group == -1) {
            DeleteMoby(moby);
            return;
        }
        vars->unk_08 = vars->unk_08 * 0.017453294f;
        vars->unk_04 = vars->unk_04 * 0.00029088825f;
        vars->target_14 = ((unsigned char *)vars)[0x22] << 16 | ((unsigned char *)vars)[0x21] << 8 | ((unsigned char *)vars)[0x20];
        vars->target_18 = ((unsigned char *)vars)[0x25] << 16 | ((unsigned char *)vars)[0x24] << 8 | ((unsigned char *)vars)[0x23];
        if (vars->unk_68 != 0) {
            stamp = ((unsigned char *)vars)[0x68];
            moby->update_dist = stamp;
        } else {
            stamp = 0xFF;
            moby->update_dist = stamp;
        }
        if (vars->unk_1C != 0) {
            moby->state = 1;
            return;
        }
        color_a = ((unsigned char *)vars)[0x29] << 24 | ((unsigned char *)vars)[0x28] << 16;
        color_a |= ((unsigned char *)vars)[0x27] << 8;
        color_a |= ((unsigned char *)vars)[0x26];
        vars->color_a = color_a;
        color_b = ((unsigned char *)vars)[0x2D] << 24 | ((unsigned char *)vars)[0x2C] << 16;
        color_b |= ((unsigned char *)vars)[0x2B] << 8;
        color_b |= ((unsigned char *)vars)[0x2A];
        vars->color_b = color_b;
        if (vars->unk_40 == 0.0f && vars->unk_44 == 0.0f &&
            vars->unk_48 == 0.0f)
            vars->unk_6C = 1;
        ref_L00_003F3160_00((void *)gfx_draw_lit_group_points, moby);
        moby->state = 2;
        return;
    case 1:
        if (vars->cuboid_index != -1) {
            if (IsPointInCuboid(&g_camera_l00_state.x_140, vars->cuboid_index) == 0)
                return;
        }
        angle = FastAddRotations(vars->angle, vars->unk_04);
        prev = vars->red;
        vars->angle = angle;
        if (vars->unk_08 != 0.0f) {
            target = vars->target_14;
            if (angle > vars->unk_08)
                target = vars->target_18;
            vars->red = FastTweenColor(prev, target, 0.1f);
        } else {
            vars->red = FastTweenColor(vars->target_14, vars->target_18,
                                                FastSin(angle) * 0.5f + 0.5f);
        }
        if (vars->red == prev)
            return;
        id_list = g_level_reloc_record[*(int *)vars];
        red = vars->red & 0xFF;
        green = (vars->red >> 8) & 0xFF;
        blue = (vars->red >> 16) & 0xFF;
        for (; id_list != 0 && ((short)id_list[-1] >= 0 || id_list == g_level_reloc_record[*(int *)vars]) &&
               (entity = g_tie_table + ((*id_list & 0x7FFF) << 5)) != 0;
             id_list++)
            func_L00_0036EF68((char *)entity, red, green, blue);
        return;
    case 2:
        if (vars->cuboid_index == -1 ||
            IsPointInCuboid(&g_camera_l00_state.x_140, vars->cuboid_index) != 0)
            ref_L00_003F3160_00((void *)gfx_draw_lit_group_points, moby);
        return;
    }
}

/* func_L00_003F34D8 is in L00_003F34D8-qcopy.c (its own file: the quadword-copy profile). */

/* func_L00_003F3518 is defined in L00_003F3518-helpers.c. */

extern void ref_L00_003F37A0_00(void *p, char *obj);

extern void shape_a_draw_fifty_quads(Moby *object);

typedef struct ObjectView {
    unsigned char pad0[0x20];
    unsigned char f20;
    unsigned char pad21[0xC0 - 0x21];
    float fC0;
    unsigned char padC4[0xD4 - 0xC4];
    float fD4;
    unsigned char padD8[0xE8 - 0xD8];
    float fE8;
} ObjectView;

/* Starts a drawn shape object, setting its scale to one, and keeps its draw function running. */
void shape_a_update(ObjectView *moby)
{
    if (moby->f20 == 0) {
        moby->f20 = 1;
        moby->fC0 = 1.0f;
        moby->fD4 = 1.0f;
        moby->fE8 = 1.0f;
    }
    ref_L00_003F37A0_00((void *)shape_a_draw_fifty_quads, (char *)moby);
}

extern void matrix_mul_vec3(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern Vector g_shape_a_face_vectors[];
extern Vector g_shape_a_face_normals[];
extern Vector g_shape_a_vertices[];
extern short g_shape_a_quad_indices[][4][2];
extern float g_shape_a_uvs[][2];

/* Draws 50 quads through the object's frame (its basis at 0xC0 and position at 0x10). Per
   quad, a transformed table point is offset from the 0x001B8C80 vector and normalised, a
   second table vector is transformed, and both go to func_00282DB0 (its result is unused);
   the four corners then take their vertices and UVs from tables, and a corner at
   z = -0.002112 gets a transparent colour. */
/* Draws the 50 quads of the first shape, fading with the object alpha. */
void shape_a_draw_fifty_quads(Moby *object)
{
    RenderPacket packet;
    struct {
        Frame frame;
        Vector facing, transformed;
    } scratch;
    int *state = object->pvars;
    int face, corner;
    unsigned int color;
    Vector *matrix;

    packet.f78 = GetEffectTextureDescriptor((char *)5);
    matrix = scratch.frame.row;
    packet.f80 = 0xff9000000260LL;
    packet.flags = 0x8000000048LL;
    packet.f70 = 0;
    qcopy(matrix, object->rot_rows);
    qcopy(&scratch.frame.row[1], object->rot_rows[1]);
    qcopy(&scratch.frame.row[2], object->rot_rows[2]);
    scratch.frame.position.v[0] = object->position[0];
    scratch.frame.position.v[1] = object->position[1];
    scratch.frame.position.v[2] = object->position[2];
    scratch.frame.position.v[3] = 1.0f;
    color = (*state << 24) | 0xff0000;
    packet.color[3] = color;
    packet.color[2] = color;
    packet.color[1] = color;
    packet.color[0] = color;
    for (face = 0; face < 50; face++) {
        FastVecScale(&scratch.transformed, &g_shape_a_face_vectors[face], 1.0f);
        transform_vector(&scratch.transformed, &scratch.transformed, &scratch.frame);
        FastVecSub((char *)&scratch.facing, (char *)&scratch.transformed,
                      (char *)&g_camera_l00_state.x_140);
        vec_scale_to_length((char *)&scratch.facing, (char *)&scratch.facing, 1.0f);
        matrix_mul_vec3(&scratch.transformed, &g_shape_a_face_normals[face], matrix);
        FastVecDot(&scratch.facing, &scratch.transformed);
        for (corner = 0; corner < 4; corner++) {
            Vector *position = &g_shape_a_vertices[g_shape_a_quad_indices[face][corner][0]];
            int uv = g_shape_a_quad_indices[face][corner][1];

            FastVecScale(&packet.vertex[corner], position, 1.0f);
            packet.uv[corner][0] = g_shape_a_uvs[uv][0];
            packet.uv[corner][1] = g_shape_a_uvs[uv][1];
            if (position->v[2] == -0.002112f)
                packet.color[corner] = 0xff0000;
        }
        draw_world_quad((char *)&packet, (float *)&scratch.frame, 0);
    }
}

extern void shape_b_draw_fifty_quads(Moby *);

typedef struct ShapeBMoby {
    unsigned char pad0[0x20];
    unsigned char f20;
    unsigned char pad21[0xC0 - 0x21];
    float fC0;
    unsigned char padC4[0xD4 - 0xC4];
    float fD4;
    unsigned char padD8[0xE8 - 0xD8];
    float fE8;
} ShapeBMoby;

/* Starts a second drawn shape object, setting its scale to one, and keeps its draw function running. */
void shape_b_update(ShapeBMoby *moby)
{
    if (moby->f20 == 0) {
        moby->f20 = 1;
        moby->fC0 = 1.0f;
        moby->fD4 = 1.0f;
        moby->fE8 = 1.0f;
    }
    ref_L00_003F3A88_00((void *)shape_b_draw_fifty_quads, (char *)moby);
}

extern Vector g_shape_b_face_vectors[];
extern Vector g_shape_b_face_normals[];
extern Vector g_shape_b_vertices[];
extern short g_shape_b_quad_indices[][4][2];
extern float g_shape_b_uvs[][2];

/* Draws the 50 quads of the second shape, fading with the object alpha. */
void shape_b_draw_fifty_quads(Moby *object)
{
    RenderPacket packet;
    struct {
        Frame frame;
        Vector facing, transformed;
    } scratch;
    int *state = object->pvars;
    int face, corner;
    unsigned int color;
    Vector *matrix;

    packet.f78 = GetEffectTextureDescriptor((char *)5);
    matrix = scratch.frame.row;
    packet.f80 = 0xff9000000260LL;
    packet.flags = 0x8000000048LL;
    packet.f70 = 0;
    qcopy(matrix, object->rot_rows);
    qcopy(&scratch.frame.row[1], object->rot_rows[1]);
    qcopy(&scratch.frame.row[2], object->rot_rows[2]);
    scratch.frame.position.v[0] = object->position[0];
    scratch.frame.position.v[1] = object->position[1];
    scratch.frame.position.v[2] = object->position[2];
    scratch.frame.position.v[3] = 1.0f;
    color = (*state << 24) | 0xff0000;
    packet.color[3] = color;
    packet.color[2] = color;
    packet.color[1] = color;
    packet.color[0] = color;
    for (face = 0; face < 50; face++) {
        FastVecScale(&scratch.transformed, &g_shape_b_face_vectors[face], 1.0f);
        transform_vector(&scratch.transformed, &scratch.transformed, &scratch.frame);
        FastVecSub((char *)&scratch.facing, (char *)&scratch.transformed,
                      (char *)&g_camera_l00_state.x_140);
        vec_scale_to_length((char *)&scratch.facing, (char *)&scratch.facing, 1.0f);
        matrix_mul_vec3(&scratch.transformed, &g_shape_b_face_normals[face], matrix);
        FastVecDot(&scratch.facing, &scratch.transformed);
        for (corner = 0; corner < 4; corner++) {
            Vector *position = &g_shape_b_vertices[g_shape_b_quad_indices[face][corner][0]];
            int uv = g_shape_b_quad_indices[face][corner][1];

            FastVecScale(&packet.vertex[corner], position, 1.0f);
            packet.uv[corner][0] = g_shape_b_uvs[uv][0];
            packet.uv[corner][1] = g_shape_b_uvs[uv][1];
            if (position->v[2] == 0.001432f)
                packet.color[corner] = 0xff0000;
        }
        draw_world_quad((char *)&packet, (float *)&scratch.frame, 0);
    }
}



/* func_L00_003F4210 uses its dedicated debug-profile unit. */

/* func_L00_003F4B68 uses its dedicated quadword-copy profile. */


/* Computes two sub-record addresses of a 192-byte block and hands three of its sub-records to four helpers, threading a second argument through two of them. */
/* Builds three axis vectors for the object from its direction and a reference vector. */
void moby_build_axes(Moby *moby, char *reference)
{
    char *base = moby->rot_rows;
    char *other = moby->rot_rows[1];
    float one = 1.0f;

    func_00282F20_1(base, (char *)((int)moby->pvars), one);
    FastVecCross(other, base, reference);
    func_00282F20_1(other, other, one);
    FastVecCross(moby->rot_rows[2], other, base);
}

/* func_L00_003F5238 is in L00_003F5238-helpers.c. */

/* func_L00_003F5390 is in L00_003F5390-g8.c. */

/* Does nothing. */
void moby_handler_empty(void)
{
}

extern int vaporizer_update_joint_chain(char *);
extern int vaporizer_bolt_update_trail_sample(char *);
extern int vaporizer_update_timed_records(int *);
extern void vaporizer_draw_effects(Moby *);
extern void ref_L00_003F5660_00(void (*handler)(char *), char *object);

/* Runs the three per-frame passes; when any of them reports work the record is handed to the
   binder with the shared follow-up pass as its handler, otherwise a record in state 2 is
   advanced by the shared state call. */
/* Updates the Vaporizer by running its three passes; it keeps running while any pass has work and ends when all are done. */
void vaporizer_update_passes(Moby *moby)
{
    int chain_active = vaporizer_update_joint_chain(moby);
    int pass_b = vaporizer_bolt_update_trail_sample(moby);
    int record_count = vaporizer_update_timed_records((int *)moby);

    if (chain_active == 0 && pass_b == 0 && record_count == 0) {
        if (moby->state == 2) {
            func_0029F338_1(moby);
        }
    } else {
        ref_L00_003F5660_00(vaporizer_draw_effects, moby);
    }
}

/* Reads the short at +26 of the object held at +104, calls a callee with (3076, that short), then calls one callee with this when the result is zero or three callees with this when it is non-zero. */
/* Draws the Vaporizer effects, or removes the object if its table entry is gone. */
void vaporizer_draw_effects(Moby *moby)
{
    if (save_is_record_value(MOBY_CLASS_VAPORIZER, *(short *)((int)moby->pvars + 26)) == 0)
        func_0029F338_1(moby);
    else {
        RenderTwoLayerEffectStrip(moby);
        vaporizer_bolt_draw_beam_rings(moby);
        vaporizer_bolt_draw_sparks(moby);
    }
}

/* func_L00_003F5750 is in L00_003EE100-g8.c. */

/* func_L00_003F5870 is in L00_003F5870-g8.c. */

/* func_L00_003F5B10 is in L00_003F5B10-g8.c. */


/* func_L00_003F6168 is in L00_003F6168-helpers-g8.c. */

/* func_L00_003F6308 is defined in L00_003F6308-rings-g8.c. */

/* func_L00_003F6900 is defined in L00_003F6900-g8-qcopy.c. */

/* Walks 120 records of 64 bytes from a base resolved through two descriptor lookups; for each live record it calls an update helper and, when that reports zero, counts it and advances a float pair by one step, clearing the record's live flag otherwise. */
/* Updates up to 120 timed records of the Vaporizer and returns how many are still running. */
int vaporizer_update_timed_records(int *moby)
{
    int i;
    int count = 0;
    char *base;
    char *entry;
    char *timer;

    entry = *(char **)((char *)moby + 104);
    base = level_get_slot_body(MOBY_CLASS_VAPORIZER, *(short *)(entry + 26));
    base = base + *(int *)(level_get_slot_header(MOBY_CLASS_VAPORIZER, *(short *)(entry + 26)) + 4);
    timer = base + 16;
    entry = base;

    for (i = 119; i >= 0; i--) {
        if (*(short *)(entry + 18) != 0) {
            if (FastDecTimer(timer) != 0) {
                *(short *)(entry + 18) = 0;
            } else {
                count++;
                *(float *)(entry + 24) = FastAddRotations(*(float *)(entry + 24), *(float *)(entry + 28));
            }
        }
        timer += 64;
        entry += 64;
    }
    return count;
}


extern int moby_transform_point_and_rotation_by_parent(char *a0, char *a1, char *a2, char *a3, char *a4, char *a5);

extern void DeleteMoby(char *a0);

extern int FastDecTimer(char *a0);

extern void ref_L00_003F71E8_01(void *p, char *obj);

extern void ref_L00_003F71E8_00(void);

/* Moves an object along with its target and removes it when its timer has run out. */
void follow_target_update(Moby *moby)
{
    Target2Vars *vars = moby->pvars;

    if (vars->unk_3C != 0) {
        moby_transform_point_and_rotation_by_parent(moby, vars->unk_3C, moby->position, moby->rot, moby->position, moby->rot);
    }
    if (FastDecTimer(vars) == 0) {
        FastDecTimer((char *)vars + 4);
        ref_L00_003F71E8_01((void *)ref_L00_003F71E8_00, moby);
    } else {
        DeleteMoby(moby);
    }
}


/* Draws a camera-facing textured quad of the given size at a position, optionally rolled and
   moved along the camera direction, then redraws it with texture -1 and UVs projected to the
   screen (from points pulled 20% towards the quad's centre when mode is set), jittered and
   clamped to [0, 1]. */
void gfx_draw_flash_quad(Vector *position, float size, float offset, float roll,
                       float unused, float jitter, int texture, int mode)
{
    RenderPacket packet;
    Frame frame;
    /* One 64-byte scratch area: the roll angles (later the offset), then the roll rotation,
       whose first two rows are reused for the projection's centre and point. */
    struct {
        Vector angles;
        union {
            Vector rotation[3];
            struct { Vector center, point; } projection;
        } u;
    } scratch;
    Vector *corner;

    gfx_init_quad_packet_state(&packet, texture, 1, 0x80);
    packet.flags = 0x800000004aULL;
    packet.color[3] = 0x80808080;
    packet.color[2] = 0x80808080;
    packet.color[1] = 0x80808080;
    packet.color[0] = 0x80808080;
    packet.uv[0][0] = 0.0f;
    packet.uv[0][1] = 0.0f;
    packet.uv[1][0] = 0.0f;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[2][1] = 0.0f;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    qcopy(&frame.position, position);
    FastVecSub((char *)&frame.row[0], (char *)&g_camera_l00_state.x_140, (char *)&frame.position);
    vec_scale_to_length((char *)&frame.row[0], (char *)&frame.row[0], 1.0f);
    FastVecCross((char *)&frame.row[1], (char *)&frame.row[0], g_hero.gravity_dir);
    vec_scale_to_length((char *)&frame.row[1], (char *)&frame.row[1], 1.0f);
    FastVecCross((char *)&frame.row[2], (char *)&frame.row[1], (char *)&frame.row[0]);
    if (roll != 0.0f) {
        scratch.angles.word = 0;
        scratch.angles.v[0] = roll;
        euler_rotation_basis(scratch.u.rotation, &scratch.angles);
        multiply_matrix3x3(frame.row, frame.row, scratch.u.rotation);
    }
    FastVecScale(&scratch.angles, &frame.row[0], offset);
    FastVecAdd(&frame.position, &frame.position, &scratch.angles);
    {
        Vector *vertex = packet.vertex;
        int count;
        corner = g_billboard_corner_table;
        count = 3;
        do {
            FastVecScale(vertex, corner, size);
            ++corner;
            --count;
            transform_vector(vertex, vertex, &frame);
            ++vertex;
        } while (count >= 0);
    }
    VU1_addGSregister(0x47, 0x31001ULL);
    draw_world_quad((char *)&packet, 0, 0);
    if (mode != 0) {
        int i;

        qcopy(&scratch.u.projection.center, &packet.vertex[0]);
        {
            Vector *vertex = &packet.vertex[1];
            int count;
            count = 2;
            do {
                FastVecAdd(&scratch.u.projection.center, &scratch.u.projection.center,
                              vertex);
                ++vertex;
                --count;
            } while (count >= 0);
        }
        FastVecScale(&scratch.u.projection.center, &scratch.u.projection.center, 0.25f);
        for (i = 0; i < 4; ++i) {
            FastVecSub((char *)&scratch.u.projection.point, (char *)&packet.vertex[i],
                          (char *)&scratch.u.projection.center);
            FastVecScale(&scratch.u.projection.point, &scratch.u.projection.point, 0.8f);
            FastVecAdd(&scratch.u.projection.point, &scratch.u.projection.center,
                          &scratch.u.projection.point);
            gfx_world_to_screen_unit((int)&scratch.u.projection.point, &packet.uv[i][0], &packet.uv[i][1]);
            if (math_random_int_below(1) == 0) {
                packet.uv[i][0] += math_random_float_range(-jitter, jitter);
                packet.uv[i][1] += math_random_float_range(-jitter, jitter);
            }
            if (packet.uv[i][0] > 1.0f) packet.uv[i][0] = 1.0f;
            else if (packet.uv[i][0] < 0.0f) packet.uv[i][0] = 0.0f;
            if (packet.uv[i][1] > 1.0f) packet.uv[i][1] = 1.0f;
            else if (packet.uv[i][1] < 0.0f) packet.uv[i][1] = 0.0f;
        }
    } else {
        int i;

        for (i = 0; i < 4; ++i) {
            gfx_world_to_screen_unit((int)&packet.vertex[i], &packet.uv[i][0], &packet.uv[i][1]);
            if (math_random_int_below(1) == 0) {
                packet.uv[i][0] += math_random_float_range(-jitter, jitter);
                packet.uv[i][1] += math_random_float_range(-jitter, jitter);
            }
            if (packet.uv[i][0] > 1.0f) packet.uv[i][0] = 1.0f;
            else if (packet.uv[i][0] < 0.0f) packet.uv[i][0] = 0.0f;
            if (packet.uv[i][1] > 1.0f) packet.uv[i][1] = 1.0f;
            else if (packet.uv[i][1] < 0.0f) packet.uv[i][1] = 0.0f;
        }
    }
    gfx_init_quad_packet_state(&packet, -1, 1, 0x80);
    packet.flags = 0x8000000054ULL;
    VU1_addGSregister(0x47, 0x33001ULL);
    draw_world_quad((char *)&packet, 0, 0);
    VU1_addGSregister(0x47, 0x5360bULL);
}

/* func_L00_003F87B0 is in L00_003F87B0.c. */

/* Same body as 23626ad829daa908 with the node field 4 bytes earlier: calls a helper with a referenced node and three identity bytes, then copies them into a linked record guarded by a flag bit and a non-zero leading short. */
/* Copies three color bytes of the object into the record linked to it, if that record is in use. */
void part_copy_color_to_linked_record(ParticleColorLink *link)
{
    Node24 *node;
    Node16 *entry;
    int blue_byte;

    func_002A0488_1(link->f24, link->u.b.b4, link->u.b.b5, link->u.b.h6);
    node = link->f24;
    if ((node->h52 & 0x20) == 0)
        return;
    entry = ((Node104 *)node->p104)->p16;
    if (entry == 0)
        return;
    if (entry->h0 == 0)
        return;
    entry->b4 = link->u.b.b4;
    entry->b5 = link->u.f4 >> 8;
    blue_byte = link->u.b.h6;
    entry->b6 = blue_byte;
}
