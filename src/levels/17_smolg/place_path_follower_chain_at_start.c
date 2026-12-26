#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePathFollowerChainVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
} UpdatePathFollowerChainVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern char *g_path_l17_table[];
/* One storage identity supplies the absolute loop entry and GP backedge load. */
extern int g_flash_frame_counter[] __attribute__((sda));
extern void anim_sample_key_track(float, float, void *, int *, float *, void *);
extern float IntToFloat(int);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float vec_distance_xy(void *, void *);
extern float FastVecLength(void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, int, float, float, float);
/* Both declarations preserve the EE interface: a0/a1/a2 and f12/f13/f14/f15,
   with no stack arguments. The pitch call interleaves the two register banks. */
extern float func_002AAA00_pitch(void *, float, void *, float, float, float, int)
    __asm__("func_002AAA00");
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern float FastSin(float);
extern float FastCos(float);

/* A path of D_L17_001FE880. */
typedef struct {
    int count;                  /* 0x00 */
    u8 pad04[0x10 - 0x04];
    Vec points[2];              /* 0x10 */
} ChainPath;

typedef struct ChainMoby ChainMoby;

/* The instance data of a chain link; the first link leads. */
typedef struct {
    int path;                   /* 0x00: index in D_L17_001FE880, -1 for none */
    u8 pad04[0x14 - 0x04];
    float pitchSpeed;           /* 0x14 */
    float headingSpeed;         /* 0x18 */
    ChainMoby *next;            /* 0x1C: the following link */
    float gap;                  /* 0x20: space between two links */
    float halfLength;           /* 0x24: from a link's centre to its hitches */
    u8 pad28[0x34 - 0x28];
    int f34;                    /* 0x34 */
} ChainVars;

struct ChainMoby {
    u8 pad0[0x10];
    Vec position;               /* 0x10 */
    u8 pad20[0x34 - 0x20];
    s16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    ChainVars *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    int color;                  /* 0x78 */
    u8 pad7C[0xB2 - 0x7C];
    s16 uid;                    /* 0xB2 */
    u8 padB4[0xC0 - 0xB4];
    float matrix[3][4];         /* 0xC0 */
    Vec rotation;               /* 0xF0 */
};

/* Puts the leading link at the start of its path, facing along the first
   segment, and lines the following links up behind it. */
int PlacePathFollowerChainAtStart(ChainMoby *moby)
{
    Vec rear;
    Vec start;
    Vec hitch;
    Vec back;
    float angle;
    int flash;
    ChainVars *vars = moby->vars;
    ChainMoby *link = vars->next;
    ChainPath *path;
    ChainVars *linkVars;

    if (vars->path == -1)
        return 0;
    path = (ChainPath *)g_path_l17_table[vars->path];
    start.q = path->points[0].q;
    angle = fast_arc_tan(path->points[1].f[0] - path->points[0].f[0],
                          path->points[1].f[1] - path->points[0].f[1]);
    moby->position.q = start.q;
    qzero_nc(&moby->rotation);
    moby->rotation.f[2] = FastAddRotations(angle, 1.5707965f);
    vars->headingSpeed = 0;
    vars->pitchSpeed = 0;

    /* The leader's rear hitch. */
    rear.f[0] = FastCos(angle) * -vars->halfLength;
    rear.f[1] = FastSin(angle) * -vars->halfLength;
    rear.f[2] = 0;
    FastVecAdd(&rear, &rear, &moby->position);

    while (link) {
        flash = (g_flash_frame_counter[0] + link->uid) % 60 < 15;
        link->color = flash ? 0x80FFFFFF : 0x80404040;
        linkVars = link->vars;

        /* Leave the gap behind the rear hitch, then centre the link behind that. */
        hitch.f[0] = FastCos(angle) * -vars->gap;
        hitch.f[1] = FastSin(angle) * -vars->gap;
        hitch.f[2] = 0;
        FastVecAdd(&hitch, &hitch, &rear);
        back.f[0] = FastCos(angle) * -linkVars->halfLength;
        back.f[1] = FastSin(angle) * -linkVars->halfLength;
        back.f[2] = 0;
        FastVecAdd(&link->position, &back, &hitch);
        link->position.f[2] = moby->position.f[2];
        link->rotation.f[2] = FastAddRotations(fast_arc_tan(hitch.f[0] - link->position.f[0],
                                                          hitch.f[1] - link->position.f[1]),
                                            1.5707965f);
        link->rotation.f[1] = 0;
        func_002A05A8(link);
        func_002A0F48(link);
        linkVars->f34 = 1;
        link->flags |= 4;

        /* This link's rear hitch, through its new orientation (at the leader's half length). */
        qzero_nc(&rear);
        rear.f[1] = vars->halfLength;
        matrix_mul_vec3(&rear, &rear, link->matrix);
        FastVecAdd(&rear, &rear, &link->position);
        link = linkVars->next;
    }
    return 1;
}

/* Samples the leader's path, then positions and turns each linked follower
   relative to the preceding object's transformed attachment point. */
int UpdatePathFollowerChain(Moby *obj)
{
    Vec anchor, target, other, desired, delta;
    float *heading, *pitch;
    int index;
    int flash;
    float fraction, length, phase, angle;
    float low, middle, high;
    UpdatePathFollowerChainVars *vars = obj->pvars;
    Moby *next_link = vars->unk_1C;
    char *path, *next_vars;

    if (*(int *)vars == -1)
        return 0;
    path = g_path_l17_table[*(int *)vars];
    length = IntToFloat(*(int *)path) * *(float *)(path + 0x1C);
    vars->phase += vars->unk_10 * 0.016666668f;
    if (length < vars->phase)
        vars->phase = length - vars->phase;
    anim_sample_key_track(vars->phase, *(float *)(path + 0x1C),
                 path, &index, &fraction, obj->position);
    phase = vars->phase + vars->unk_28;
    if (length < phase)
        phase -= length;
    anim_sample_key_track(phase, *(float *)(path + 0x1C), path, &index, &fraction, &target);
    heading = &obj->rot[2];
    pitch = &obj->rot[1];
    low = 0.00043633237f;
    middle = 0.00087266474f;
    high = 0.052359887f;
    angle = FastAddRotations(fast_arc_tan(target.f[0] - obj->position[0],
                                      target.f[1] - obj->position[1]), 1.5707965f);
    math_approach_target_with_direction_mode(heading, angle, (char *)vars + 0x18, 0, low, middle, high);
    angle = fast_arc_tan(vec_distance_xy(obj->position, &target),
                         target.f[2] - obj->position[2]);
    math_approach_target_with_direction_mode(pitch, angle, (char *)vars + 0x14, 0, low, middle, high);
    qzero_nc(&anchor);
    anchor.f[1] = vars->unk_24;
    matrix_mul_vec3(&anchor, &anchor, obj->rot_rows);
    FastVecAdd(&anchor, &anchor, obj->position);

    while (next_link) {
        float *nextHeading, *nextPitch;
        low = 0.00087266474f;
        middle = 0.0017453295f;
        high = 0.10471977f;
        flash = (g_flash_frame_counter[0] + next_link->uid) % 60 < 15;
        next_link->glow_color = flash ? 0x80FFFFFF : 0x80404040;
        next_vars = next_link->pvars;
        qzero(&other);
        other.f[1] = -vars->unk_24;
        nextHeading = &next_link->rot[2];
        nextPitch = &next_link->rot[1];
        matrix_mul_vec3(&other, &other, next_link->rot_rows);
        FastVecAdd(&other, &other, next_link->position);
        FastVecSub(&desired, &other, &anchor);
        vec_set_length_xy(&desired, &desired, vars->unk_20);
        FastVecAdd(&desired, &desired, &anchor);
        desired.f[2] = anchor.f[2];
        FastVecSub(&delta, &desired, next_link->position);
        vec_scale_to_length(&delta, &delta, FastVecLength(&delta) - vars->unk_24);
        FastVecAdd(next_link->position, &delta, next_link->position);
        angle = FastAddRotations(fast_arc_tan(desired.f[0] - next_link->position[0],
                                          desired.f[1] - next_link->position[1]), 1.5707965f);
        math_approach_target_with_direction_mode(nextHeading, angle, next_vars + 0x18, 0, low, middle, high);
        angle = fast_arc_tan(vec_distance_xy(next_link->position, &desired),
                             desired.f[2] - next_link->position[2]);
        func_002AAA00_pitch(nextPitch, angle, next_vars + 0x14, low, middle, high, 0);
        func_002A05A8(next_link);
        func_002A0F48(next_link);
        *(int *)(next_vars + 0x34) = 1;
        (s16)next_link->flags |= MOBY_NO_BOUNDS;
        qzero_nc(&anchor);
        anchor.f[1] = vars->unk_24;
        matrix_mul_vec3(&anchor, &anchor, next_link->rot_rows);
        FastVecAdd(&anchor, &anchor, next_link->position);
        next_link = *(char **)(next_vars + 0x1C);
    }
    return 1;
}
