#include "include_asm.h"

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
extern int g_flash_frame_counter[] __attribute__((sda));
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern float FastSin(float);
extern float FastCos(float);
typedef struct {
    int count;                   
    u8 pad04[0x10 - 0x04];
    Vec points[2];               
} ChainPath;
typedef struct ChainMoby ChainMoby;
typedef struct {
    int path;                    
    u8 pad04[0x14 - 0x04];
    float pitch_speed;            
    float heading_speed;          
    ChainMoby *next;             
    float gap;                   
    float half_length;            
    u8 pad28[0x34 - 0x28];
    int f34;                     
} ChainVars;
struct ChainMoby {
    u8 pad0[0x10];
    Vec position;                
    u8 pad20[0x34 - 0x20];
    s16 flags;                   
    u8 pad36[0x68 - 0x36];
    ChainVars *vars;             
    u8 pad6C[0x78 - 0x6C];
    int color;                   
    u8 pad7C[0xB2 - 0x7C];
    s16 uid;                     
    u8 padB4[0xC0 - 0xB4];
    float matrix[3][4];          
    Vec rotation;                
};

/* Puts the leading link at the start of its path, facing along the first
   segment, and lines the following links up behind it. */
int PlacePathFollowerChainAtStart_pal(ChainMoby *moby)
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
    ChainVars *link_vars;

    if (vars->path == -1)
        return 0;
    path = (ChainPath *)g_path_l17_table[vars->path];
    start.q = path->points[0].q;
    angle = fast_arc_tan(path->points[1].f[0] - path->points[0].f[0],
                          path->points[1].f[1] - path->points[0].f[1]);
    moby->position.q = start.q;
    qzero_nc(&moby->rotation);
    moby->rotation.f[2] = FastAddRotations(angle, 1.5707965f);
    vars->heading_speed = 0;
    vars->pitch_speed = 0;

    /* The leader's rear hitch. */
    rear.f[0] = FastCos(angle) * -vars->half_length;
    rear.f[1] = FastSin(angle) * -vars->half_length;
    rear.f[2] = 0;
    FastVecAdd(&rear, &rear, &moby->position);

    while (link) {
        flash = (g_flash_frame_counter[0] + link->uid) % 50 < 12;
        link->color = flash ? 0x80FFFFFF : 0x80404040;
        link_vars = link->vars;

        /* Leave the gap behind the rear hitch, then centre the link behind that. */
        hitch.f[0] = FastCos(angle) * -vars->gap;
        hitch.f[1] = FastSin(angle) * -vars->gap;
        hitch.f[2] = 0;
        FastVecAdd(&hitch, &hitch, &rear);
        back.f[0] = FastCos(angle) * -link_vars->half_length;
        back.f[1] = FastSin(angle) * -link_vars->half_length;
        back.f[2] = 0;
        FastVecAdd(&link->position, &back, &hitch);
        link->position.f[2] = moby->position.f[2];
        link->rotation.f[2] = FastAddRotations(fast_arc_tan(hitch.f[0] - link->position.f[0],
                                                          hitch.f[1] - link->position.f[1]),
                                            1.5707965f);
        link->rotation.f[1] = 0;
        func_PAL_002A0F68(link);
        func_002A0F48(link);
        link_vars->f34 = 1;
        link->flags |= 4;

        /* This link's rear hitch, through its new orientation (at the leader's half length). */
        qzero_nc(&rear);
        rear.f[1] = vars->half_length;
        matrix_mul_vec3(&rear, &rear, link->matrix);
        FastVecAdd(&rear, &rear, &link->position);
        link = link_vars->next;
    }
    return 1;
}

extern void anim_sample_key_track(float, float, void *, int *, float *, void *);
extern float IntToFloat(int);
extern float vec_distance_xy(void *, void *);
extern float FastVecLength(void *);
extern float math_approach_target_with_direction_mode(void *, float, void *, int, float, float, float);
extern float func_002AAA00_pitch(void *, float, void *, float, float, float, int)
    __asm__("func_002AAA00");
extern void FastVecSub(void *, void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);

/* Samples the leader's path, then positions and turns each linked follower
   relative to the preceding object's transformed attachment point. */
int UpdatePathFollowerChain_pal(Moby *obj)
{
    Vec anchor, target, other, desired, delta;
    float *heading, *pitch;
    int index;
    int flash;
    float fraction, length, phase, angle;
    float low, middle, high;
    UpdatePathFollowerChainVars *ctx = obj->pvars;
    Moby *next = ctx->unk_1C;
    char *path, *next_ctx;

    if (*(int *)ctx == -1)
        return 0;
    path = g_path_l17_table[*(int *)ctx];
    length = IntToFloat(*(int *)path) * *(float *)(path + 0x1C);
    ctx->phase += ctx->unk_10 * 0.020000001f;
    if (length < ctx->phase)
        ctx->phase = length - ctx->phase;
    anim_sample_key_track(ctx->phase, *(float *)(path + 0x1C),
                 path, &index, &fraction, obj->position);
    phase = ctx->phase + ctx->unk_28;
    if (length < phase)
        phase -= length;
    anim_sample_key_track(phase, *(float *)(path + 0x1C), path, &index, &fraction, &target);
    heading = &obj->rot[2];
    pitch = &obj->rot[1];
    low = 0.00062831864f;
    middle = 0.0012566373f;
    high = 0.062831864f;
    angle = FastAddRotations(fast_arc_tan(target.f[0] - obj->position[0],
                                      target.f[1] - obj->position[1]), 1.5707965f);
    math_approach_target_with_direction_mode(heading, angle, (char *)ctx + 0x18, 0, low, middle, high);
    angle = fast_arc_tan(vec_distance_xy(obj->position, &target),
                         target.f[2] - obj->position[2]);
    math_approach_target_with_direction_mode(pitch, angle, (char *)ctx + 0x14, 0, low, middle, high);
    qzero_nc(&anchor);
    anchor.f[1] = ctx->unk_24;
    matrix_mul_vec3(&anchor, &anchor, obj->rot_rows);
    FastVecAdd(&anchor, &anchor, obj->position);

    while (next) {
        float *next_heading, *next_pitch;
        low = 0.0012566373f;
        middle = 0.0025132746f;
        high = 0.12566373f;
        flash = (g_flash_frame_counter[0] + next->uid) % 50 < 12;
        next->glow_color = flash ? 0x80FFFFFF : 0x80404040;
        next_ctx = next->pvars;
        qzero(&other);
        other.f[1] = -ctx->unk_24;
        next_heading = &next->rot[2];
        next_pitch = &next->rot[1];
        matrix_mul_vec3(&other, &other, next->rot_rows);
        FastVecAdd(&other, &other, next->position);
        FastVecSub(&desired, &other, &anchor);
        vec_set_length_xy(&desired, &desired, ctx->unk_20);
        FastVecAdd(&desired, &desired, &anchor);
        desired.f[2] = anchor.f[2];
        FastVecSub(&delta, &desired, next->position);
        vec_scale_to_length(&delta, &delta, FastVecLength(&delta) - ctx->unk_24);
        FastVecAdd(next->position, &delta, next->position);
        angle = FastAddRotations(fast_arc_tan(desired.f[0] - next->position[0],
                                          desired.f[1] - next->position[1]), 1.5707965f);
        math_approach_target_with_direction_mode(next_heading, angle, next_ctx + 0x18, 0, low, middle, high);
        angle = fast_arc_tan(vec_distance_xy(next->position, &desired),
                             desired.f[2] - next->position[2]);
        func_002AAA00_pitch(next_pitch, angle, next_ctx + 0x14, low, middle, high, 0);
        func_PAL_002A0F68(next);
        func_002A0F48(next);
        *(int *)(next_ctx + 0x34) = 1;
        (s16)next->flags |= 4;
        qzero_nc(&anchor);
        anchor.f[1] = ctx->unk_24;
        matrix_mul_vec3(&anchor, &anchor, next->rot_rows);
        FastVecAdd(&anchor, &anchor, next->position);
        next = *(char **)(next_ctx + 0x1C);
    }
    return 1;
}
