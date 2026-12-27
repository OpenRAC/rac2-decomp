#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/animation.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/path_hazard.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern LevelPath *g_paths_l17[];
extern int g_level_frame_count_l17[] __attribute__((sda));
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
    LevelPath *path;
    ChainVars *linkVars;

    if (vars->path == -1)
        return 0;
    path = g_paths_l17[vars->path];
    start.q = *(VecQuad *)path->points;
    angle = fast_arc_tan(path->points[1].x - path->points[0].x,
                          path->points[1].y - path->points[0].y);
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
        flash = (g_level_frame_count_l17[0] + link->uid) % 50 < 12;
        link->color = flash ? 0x80FFFFFF : 0x80404040;
        linkVars = link->vars;

        /* Leave the gap behind the rear hitch, then centre the link behind that. */
        hitch.f[0] = FastCos(angle) * -vars->gap;
        hitch.f[1] = FastSin(angle) * -vars->gap;
        hitch.f[2] = 0;
        FastVecAdd(&hitch, &hitch, &rear);
        back.f[0] = FastCos(angle) * -linkVars->half_length;
        back.f[1] = FastSin(angle) * -linkVars->half_length;
        back.f[2] = 0;
        FastVecAdd(&link->position, &back, &hitch);
        link->position.f[2] = moby->position.f[2];
        link->rotation.f[2] = FastAddRotations(fast_arc_tan(hitch.f[0] - link->position.f[0],
                                                          hitch.f[1] - link->position.f[1]),
                                            DEG(90));
        link->rotation.f[1] = 0;
        func_PAL_002A0F68(link);
        refresh_moby_spatial_bounds(link);
        linkVars->f34 = 1;
        link->flags |= 4;

        /* This link's rear hitch, through its new orientation (at the leader's half length). */
        qzero_nc(&rear);
        rear.f[1] = vars->half_length;
        matrix_mul_vec3(&rear, &rear, link->matrix);
        FastVecAdd(&rear, &rear, &link->position);
        link = linkVars->next;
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
    PathHazardVars *vars = obj->pvars;
    Moby *next_link = vars->link;
    LevelPath *path;
    PathHazardVars *next_vars;

    if (vars->path == -1)
        return 0;
    path = g_paths_l17[vars->path];
    length = IntToFloat(path->count) * path->points[0].w;
    vars->phase += vars->phase_speed * PAL_SPEED(PER_SEC(1));
    if (length < vars->phase)
        vars->phase = length - vars->phase;
    anim_sample_key_track(vars->phase, path->points[0].w,
                 path, &index, &fraction, obj->position);
    phase = vars->phase + vars->phase_offset;
    if (length < phase)
        phase -= length;
    anim_sample_key_track(phase, path->points[0].w, path, &index, &fraction, &target);
    heading = &obj->rot[2];
    pitch = &obj->rot[1];
    low = PAL_ACCEL(DEG_PER_SEC_SQ(90));
    middle = PAL_ACCEL(DEG_PER_SEC(3));
    high = PAL_SPEED(PER_SEC(DEG(180)));
    angle = FastAddRotations(fast_arc_tan(target.f[0] - obj->position[0],
                                      target.f[1] - obj->position[1]), DEG(90));
    math_approach_target_with_direction_mode(heading, angle, &vars->yaw_velocity, 0, low, middle, high);
    angle = fast_arc_tan(vec_distance_xy(obj->position, &target),
                         target.f[2] - obj->position[2]);
    math_approach_target_with_direction_mode(pitch, angle, &vars->pitch_velocity, 0, low, middle, high);
    qzero_nc(&anchor);
    anchor.f[1] = vars->shorten;
    matrix_mul_vec3(&anchor, &anchor, obj->rot_rows);
    FastVecAdd(&anchor, &anchor, obj->position);

    while (next_link) {
        float *nextHeading, *nextPitch;
        low = PAL_ACCEL(DEG_PER_SEC(3));
        middle = PAL_ACCEL(DEG_PER_SEC(6));
        high = PAL_SPEED(PER_SEC(DEG(360)));
        flash = (g_level_frame_count_l17[0] + next_link->uid) % 50 < 12;
        next_link->glow_color = flash ? 0x80FFFFFF : 0x80404040;
        next_vars = (PathHazardVars *)next_link->pvars;
        qzero(&other);
        other.f[1] = -vars->shorten;
        nextHeading = &next_link->rot[2];
        nextPitch = &next_link->rot[1];
        matrix_mul_vec3(&other, &other, next_link->rot_rows);
        FastVecAdd(&other, &other, next_link->position);
        FastVecSub(&desired, &other, &anchor);
        vec_set_length_xy(&desired, &desired, vars->radius);
        FastVecAdd(&desired, &desired, &anchor);
        desired.f[2] = anchor.f[2];
        FastVecSub(&delta, &desired, next_link->position);
        vec_scale_to_length(&delta, &delta, FastVecLength(&delta) - vars->shorten);
        FastVecAdd(next_link->position, &delta, next_link->position);
        angle = FastAddRotations(fast_arc_tan(desired.f[0] - next_link->position[0],
                                          desired.f[1] - next_link->position[1]), DEG(90));
        math_approach_target_with_direction_mode(nextHeading, angle, &next_vars->yaw_velocity, 0, low, middle, high);
        angle = fast_arc_tan(vec_distance_xy(next_link->position, &desired),
                             desired.f[2] - next_link->position[2]);
        func_002AAA00_pitch(nextPitch, angle, &next_vars->pitch_velocity, low, middle, high, 0);
        func_PAL_002A0F68(next_link);
        refresh_moby_spatial_bounds(next_link);
        next_vars->is_linked = 1;
        (s16)next_link->flags |= MOBY_NO_BOUNDS;
        qzero_nc(&anchor);
        anchor.f[1] = vars->shorten;
        matrix_mul_vec3(&anchor, &anchor, next_link->rot_rows);
        FastVecAdd(&anchor, &anchor, next_link->position);
        next_link = next_vars->link;
    }
    return 1;
}
