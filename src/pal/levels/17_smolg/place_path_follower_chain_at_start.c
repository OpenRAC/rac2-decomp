#include "common.h"
#include "pal_units.h"
#include "game/animation.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/path_hazard.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char *g_path_l17_table[];
extern int g_flash_frame_counter[] __attribute__((sda));
extern void func_PAL_002A0F68(void *);
typedef struct {
    int count;                   
    u8 pad04[0x10 - 0x04];
    Vec4 points[2];               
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
    Vec4 position;                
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
    Vec4 rotation;                
};

/* Puts the leading link at the start of its path, facing along the first
   segment, and lines the following links up behind it. */
int PlacePathFollowerChainAtStart_pal(ChainMoby *moby)
{
    Vec4 rear;
    Vec4 start;
    Vec4 hitch;
    Vec4 back;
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
    moby->rotation.f[2] = FastAddRotations(angle, DEG(90));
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
                                            DEG(90));
        link->rotation.f[1] = 0;
        func_PAL_002A0F68(link);
        refresh_moby_spatial_bounds(link);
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

extern float math_approach_target_with_direction_mode(void *, float, void *, int, float, float, float);
extern float func_002AAA00_pitch(void *, float, void *, float, float, float, int)
    __asm__("func_002AAA00");

/* Samples the leader's path, then positions and turns each linked follower
   relative to the preceding object's transformed attachment point. */
int UpdatePathFollowerChain_pal(Moby *obj)
{
    Vec4 anchor, target, other, desired, delta;
    float *heading, *pitch;
    int index;
    int flash;
    float fraction, length, phase, angle;
    float low, middle, high;
    PathHazardVars *ctx = obj->pvars;
    Moby *next = ctx->link;
    char *path, *next_ctx;

    if (ctx->path == -1)
        return 0;
    path = g_path_l17_table[ctx->path];
    length = IntToFloat(*(int *)path) * *(float *)(path + 0x1C);
    ctx->phase += ctx->phase_speed * PAL_SPEED(PER_SEC(1));
    if (length < ctx->phase)
        ctx->phase = length - ctx->phase;
    anim_sample_key_track(ctx->phase, *(float *)(path + 0x1C),
                 path, &index, &fraction, obj->position);
    phase = ctx->phase + ctx->phase_offset;
    if (length < phase)
        phase -= length;
    anim_sample_key_track(phase, *(float *)(path + 0x1C), path, &index, &fraction, &target);
    heading = &obj->rot[2];
    pitch = &obj->rot[1];
    low = PAL_ACCEL(DEG_PER_SEC_SQ(90));
    middle = PAL_ACCEL(DEG_PER_SEC(3));
    high = PAL_SPEED(PER_SEC(DEG(180)));
    angle = FastAddRotations(fast_arc_tan(target.f[0] - obj->position[0],
                                      target.f[1] - obj->position[1]), DEG(90));
    math_approach_target_with_direction_mode(heading, angle, &ctx->yaw_velocity, 0, low, middle, high);
    angle = fast_arc_tan(vec_distance_xy(obj->position, &target),
                         target.f[2] - obj->position[2]);
    math_approach_target_with_direction_mode(pitch, angle, &ctx->pitch_velocity, 0, low, middle, high);
    qzero_nc(&anchor);
    anchor.f[1] = ctx->shorten;
    matrix_mul_vec3(&anchor, &anchor, obj->rot_rows);
    FastVecAdd(&anchor, &anchor, obj->position);

    while (next) {
        float *next_heading, *next_pitch;
        low = PAL_ACCEL(DEG_PER_SEC(3));
        middle = PAL_ACCEL(DEG_PER_SEC(6));
        high = PAL_SPEED(PER_SEC(DEG(360)));
        flash = (g_flash_frame_counter[0] + next->uid) % 50 < 12;
        next->glow_color = flash ? 0x80FFFFFF : 0x80404040;
        next_ctx = next->pvars;
        qzero(&other);
        other.f[1] = -ctx->shorten;
        next_heading = &next->rot[2];
        next_pitch = &next->rot[1];
        matrix_mul_vec3(&other, &other, next->rot_rows);
        FastVecAdd(&other, &other, next->position);
        FastVecSub(&desired, &other, &anchor);
        vec_set_length_xy(&desired, &desired, ctx->radius);
        FastVecAdd(&desired, &desired, &anchor);
        desired.f[2] = anchor.f[2];
        FastVecSub(&delta, &desired, next->position);
        vec_scale_to_length(&delta, &delta, FastVecLength(&delta) - ctx->shorten);
        FastVecAdd(next->position, &delta, next->position);
        angle = FastAddRotations(fast_arc_tan(desired.f[0] - next->position[0],
                                          desired.f[1] - next->position[1]), DEG(90));
        math_approach_target_with_direction_mode(next_heading, angle, next_ctx + 0x18, 0, low, middle, high);
        angle = fast_arc_tan(vec_distance_xy(next->position, &desired),
                             desired.f[2] - next->position[2]);
        func_002AAA00_pitch(next_pitch, angle, next_ctx + 0x14, low, middle, high, 0);
        func_PAL_002A0F68(next);
        refresh_moby_spatial_bounds(next);
        *(int *)(next_ctx + 0x34) = 1;
        (s16)next->flags |= 4;
        qzero_nc(&anchor);
        anchor.f[1] = ctx->shorten;
        matrix_mul_vec3(&anchor, &anchor, next->rot_rows);
        FastVecAdd(&anchor, &anchor, next->position);
        next = *(char **)(next_ctx + 0x1C);
    }
    return 1;
}
