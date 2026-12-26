#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/pad.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ProtopetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x64];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x1C];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x20];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x20];
    /* 0x100 */ f32 reach;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x4];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x4];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x40];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ void *contact;
    /* 0x18C */ u8 pad_18C[0x14];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0x40];
    /* 0x1F0 */ f32 point_1F0[4];
    /* 0x200 */ u8 pad_200[0x10];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 point_230[4];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 range;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x4];
    /* 0x258 */ void *unk_258;
    /* 0x25C */ void *group;
    /* 0x260 */ s32 configuration;
    /* 0x264 */ u8 pad_264[0x4];
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ s32 route_26C;
    /* 0x270 */ s32 cuboid_index;
    /* 0x274 */ u8 pad_274[0x4];
    /* 0x278 */ s32 route_278;
    /* 0x27C */ s32 group_id;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x10];
    /* 0x294 */ s16 unk_294;
    /* 0x296 */ s16 mode;
    /* 0x298 */ s16 unk_298;
    /* 0x29A */ s16 unk_29A;
    /* 0x29C */ s16 reverse;
    /* 0x29E */ s16 unk_29E;
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ s16 unk_2A6;
} ProtopetVars;

extern void *memset(void *, int, unsigned int);
extern float vec_distance_squared_xy(void *, void *);
extern int moby_is_state_two(unsigned char *);
extern int moby_enter_hit_state(unsigned char *, int);

/* Frozen Batch A A18-void-store-16; acknowledged claim 4cf4f8b91176606a7af1fd853f7ccd89fa63964199d0883686e46fb6a47255a8. */
typedef unsigned char BatchA_A18_u8;

typedef int BatchA_A18_s32;

typedef short BatchA_A18_BatchAs16;

/* Frozen Batch A A09-cond-select-36; acknowledged claim 3dadb64036892dfb357f8b3f0f7b47fc608b60613dcd8c823ef8df1bc26f7e5b. */
typedef unsigned char BatchA_A09_u8;

typedef int BatchA_A09_s32;

extern void func_00335668(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);



/* func_L18_002D0C00 */
extern s32 g_hero_frozen_flag MACRO_ADDR;
typedef struct {
    u8 reserved000[0x80];
    float position[4];
    u8 reserved090[0x1D00];
    float positionHistory[32][4];
    u8 reserved1F90[0x3AC];
    float headingHistory[32];
    s32 headingIndex, headingCount, positionIndex, positionCount;
} HeroHistory;
extern PadState g_pad_state;
extern void hero_reset_speeds_and_vectors(void);
extern s32 FastDecTimer(void *);
extern s32 hero_get_movement_mode(void);
extern float hero_get_stick_magnitude(void);
extern float vec_length_xy(void *);
extern void hero_l18_update_state_machine(void);
extern void euler_to_matrix(void *, void *);
extern void set_identity_matrix(void *);
extern void matrix_from_basis_rows(void *, void *);
extern void hero_l18_update_speed_targets(void);
extern void hero_probe_ground_and_ledge(void);
extern void hero_update_timers_reach(void);

/* func_L18_002D1998 */
/* Partial probe-collision record: only the hit object, hit count and surface normal are modeled. */
extern CollisionHit g_hero_ground_hit;
extern float cam_get_view_space_vector_length(void *);
/* func_L00_002D36E0(float *out, s32 flag, float x, float y, float z) elsewhere: this typed
   interleaving keeps both EE argument banks unchanged and gives retail's argument setup order. */
extern void hero_build_relative_point(float *, float, float, float, s32);
extern void vec_scale_to_length(void *, void *, float);
extern void cam_set_view_space_height(float *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern s32 GetCollHitMaterial(void);
extern float cam_get_view_space_angle(void *);
extern float FastVecDot(void *, void *);

/* func_L18_002C4000 is defined in L18_002C4000-hero.c. */

/* func_L18_002C41F0 is defined in L18_002C4000-g8.c (this unit has $gp access for it). */

/* func_L18_002CFD68 is defined in L18_002CFD68-qcopy.c. */

/* func_L18_002CFF48 is defined in L18_002CFD68-qcopy.c. */

/* Runs once per frame for the hero: reads the controller, saves the hero position and heading history, and updates the hero movement. */
void hero_update_frame_input(void)
{
    Hero *base;
    u8 *snapshot;
    u8 *positions;
    s32 index;
    s32 active = g_hero_frozen_flag;
    if (active) {
        hero_reset_speeds_and_vectors();
        return;
    }
    snapshot = (char *)&g_hero + 0x2030;
    qcopy(snapshot, snapshot - 0x1FB0);
    if (g_pad_state.held & (PAD_L2 | PAD_R2)) {
        u8 *hero = snapshot - 0x2030;
        if (*(s16 *)(hero + 0x1454) < 1) *(s16 *)(hero + 0x1454) = 1;
    } else FastDecTimer(snapshot - 0xBDC);
    base = &g_hero;
    if (base->state.current == 16) base->locked_on = 0;
    base->gravity_mode = hero_get_movement_mode();
    base->stick_x = g_pad_state.analog[2];
    base->stick_y = g_pad_state.analog[3];
    *(s32 *)&base->moby_ahead = 0;
    base->raw_stick_magnitude = hero_get_stick_magnitude();
    if (vec_length_xy(&base->stick_x) < 0.25f) {
        /* horizontal and vertical start as the left and down bits. */
        s32 right = (g_pad_state.raw_held >> 13) & 1;
        s32 horizontal = (g_pad_state.raw_held >> 15) & 1;
        s32 up = (g_pad_state.raw_held >> 14) & 1;
        s32 vertical = (g_pad_state.raw_held >> 12) & 1;
        horizontal = right - horizontal;
        vertical = up - vertical;
        base->stick_x = (float)horizontal;
        base->stick_y = (float)vertical;
    }
    base->stick_magnitude = hero_get_stick_magnitude();
    hero_l18_update_state_machine();
    ((HeroHistory *)base)->headingHistory[((HeroHistory *)base)->headingIndex] = base->motion.rot[2];
    *(s32 *)((u8 *)base + 0x23BC) = (*(s32 *)((u8 *)base + 0x23BC) + 1) % 32;
    if (++*(s32 *)((u8 *)base + 0x23C0) > 32) *(s32 *)((u8 *)base + 0x23C0) = 32;
    index = base->pos_history_index;
    positions = ((u8 *)base->pos_history);
    qcopy_nc(positions + index * 16, (((u8 *)base->motion.pos)));
    base->pos_history_index = (index + 1) % 32;
    if (++base->pos_history_count > 32) base->pos_history_count = 32;
    euler_to_matrix(base, base->motion.rot);
    set_identity_matrix(base->inv_rot_matrix);
    matrix_from_basis_rows(base->inv_rot_matrix, base);
    hero_l18_update_speed_targets();
    hero_probe_ground_and_ledge();
    hero_update_timers_reach();
}

/* Casts two collision lines ahead of the hero and, when they meet a surface at least 50 degrees
   steep or of material 8 or 12, removes the part of the velocity that points into it. Probes
   along the facing direction when probe_facing is set or the hero is nearly still, otherwise
   along the velocity. */
void ClipHeroVelocityAtWall(s32 probe_facing)
{
    float start[4], end[4], lowerStart[4], lowerEnd[4];
    float height, reach, steepness, dot;
    s32 material;
    if (cam_get_view_space_vector_length((char *)&g_hero + 0xF0) < 0.0016666668f) return;
    /* Each block forms its own hero pointer; retail keeps only the %hi part across calls. */
    {
        Hero *hero = &g_hero;
        height = 0.37f;
        reach = 0.5f;
        if ((u32)(hero->state.control_mode - 17) < 2) {
            height = 0.0f;
            reach = 0.7f;
        } else if (hero->vehicle_mode == 4) height = 0.35f;
    }
    hero_build_relative_point(start, 0.0f, 0.0f, height, 1);
    hero_build_relative_point(lowerStart, 0.0f, 0.0f, height * 0.3f, 1);
    if (probe_facing || vec_length_xy((char *)&g_hero + 0xF0) < 0.01f) {
        vec_scale_to_length(end, &g_hero, reach);
        vec_scale_to_length(lowerEnd, &g_hero, reach * 1.4f);
    } else {
        cam_set_view_space_height(end, g_hero.motion.velocity, 0.0f);
        vec_scale_to_length(end, end, reach);
        FastVecScale(lowerEnd, end, 1.4f);
    }
    FastVecAdd(end, end, start);
    material = -1;
    FastVecAdd(lowerEnd, lowerEnd, lowerStart);
    {
        Hero *hero = &g_hero;
        if (CollLine(lowerStart, lowerEnd, 2, hero->moby, 0) && g_hero_ground_hit.surface > 0) material = GetCollHitMaterial();
    }
    steepness = 0.0f;
    {
        Hero *hero = &g_hero;
        if (CollLine(start, end, 2, hero->moby, 0) && g_hero_ground_hit.surface > 0) steepness = cam_get_view_space_angle(g_hero_ground_hit.normal.f);
    }
    if (steepness >= 0.8726647f || material == 8 || material == 12) {
        Hero *hero = &g_hero;
        *(s32 *)&hero->moby_ahead = g_hero_ground_hit.moby;
        cam_set_view_space_height(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, 0.0f);
        vec_scale_to_length(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, 1.0f);
        dot = FastVecDot(g_hero_ground_hit.normal.f, hero->motion.velocity);
        if (dot < 0.0f) {
            FastVecScale(g_hero_ground_hit.normal.f, g_hero_ground_hit.normal.f, -dot);
            FastVecAdd(hero->motion.velocity, hero->motion.velocity, g_hero_ground_hit.normal.f);
        }
    }
}


extern BatchA_A18_s32 ref_L18_002E4090_00(BatchA_A18_s32 a0, BatchA_A18_s32 a1);

/* When g_hero.vehicle_mode is 0 or 4, calls the handler with id 0 or 0x8D respectively, probably
   to play a sound. The handler's second argument is 2 if alternate is nonzero, else 1. */
void snd_start_mode_sound(BatchA_A18_s32 alternate) {
    BatchA_A18_s32 play_arg = alternate ? 2 : 1;
    switch ((g_hero.vehicle_mode)) {
    case 0:
        ref_L18_002E4090_00(0, play_arg);
        break;
    case 4:
        ref_L18_002E4090_00(0x8D, play_arg);
        break;
    }
}

/* func_L18_002E42F8 is defined in L18_002E42F8-flags-g8.c. */

/* func_L18_002F1098 is matched in its own unit, L18_002F1098-g8.c. */

extern int text_measure_width_scaled(void *a0, void *a1, const char *a2);
extern char g_str_font_texture[];

/* Returns the scaled width of the fixed string g_str_font_texture, passing both arguments on to
   the measuring routine. */
int text_draw_fixed(void *a0, void *a1) {
    return text_measure_width_scaled(a0, a1, g_str_font_texture);
}

/* func_L18_003044B8 is defined in L18_003044B8.c. */

/* func_L18_00307C60 is defined in L18_002C4000-quad.c. */

/* Sets byte 2 of entry index in the table of 32-byte entries at moby+0x98. Returns 0 if there is
   no table or the index is out of range, else 1. */
BatchA_A18_s32 moby_set_table_entry_byte(Moby *moby, BatchA_A18_s32 index, BatchA_A18_s32 value) {
    BatchA_A18_u8 *table = (BatchA_A18_u8 *)moby->collision;
    BatchA_A18_u8 *q;
    if (table == 0) {
        return 0;
    }
    if (index >= (*(BatchA_A18_s32 *)(table + 0x4) >> 5)) {
        return 0;
    }
    table += ((index << 5) + 0x10);
    *(table + 2) = (BatchA_A18_u8)value;
    return 1;
}

extern BatchA_A18_s32 point_in_path_xy(BatchA_A18_s32 a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);
extern BatchA_A18_s32 g_path_pointer_table[];

/* Tests a point against the polygon of path path_id in the XY plane and returns the result.
   Returns default_value when the id is -1, the path is missing or it has no points. */
BatchA_A18_s32 point_in_path_xy_by_id(BatchA_A18_s32 point, BatchA_A18_s32 path_id, BatchA_A18_s32 default_value) {
    BatchA_A18_u8 *path;
    if (path_id != -1) {
        path = (BatchA_A18_u8 *)g_path_pointer_table[path_id];
        if (path != 0) {
            if (*(BatchA_A18_s32 *)path != 0) {
                return point_in_path_xy(point, (BatchA_A18_s32)(path + 0x10), *(BatchA_A18_s32 *)path);
            }
        }
    }
    return default_value;
}

/* func_L18_0035D238 is defined in L18_0035D238.c. */

extern float path_find_best_point(void *a0, void *a1, void *a2, char *a3, float f12);
extern BatchA_A18_s32 g_path_pointer_table[];

/* Looks up a path by number and finds the best point on it; returns -1 if there is no path. */
float path_find_best_point_by_id(void *out, void *origin, void *direction, BatchA_A18_s32 path_id, float scale) {
    if (path_id == -1) {
        return -1.0f;
    }
    path_id = g_path_pointer_table[path_id];
    if (path_id == 0) {
        return -1.0f;
    }
    /* path_id now holds the path's address. */
    return path_find_best_point(out, origin, direction, (char *)path_id, scale);
}

extern f32 FindSegmentSpherePoint(void *, void *, void *, void *, void *, f32);
extern f32 math_fabs(f32);
extern float fast_vec_dist(char *, void *);

/* GCC 2.9's zero-length trailing array describes the variable point payload. */
typedef struct { s32 count; u8 reserved04[12]; f32 point[0][4]; } PathPoints;

/* Finds the best projected point on the path, breaking near ties by distance. */
f32 path_find_best_point(void *out, void *origin, void *direction, char *path, float scale) {
    f32 candidate[4];
    f32 best = 100000000000.0f;
    f32 score, distance;
    s32 i = 0;
    PathPoints *points = (PathPoints *)path;
    for (; i < points->count - 1; i++) {
        score = FindSegmentSpherePoint(candidate, origin, direction, points->point[i], points->point[i + 1], scale);
        if (score < best) {
            best = score;
            qcopy(out, candidate);
        } else if (math_fabs(score - best) < 0.1f) {
            distance = fast_vec_dist((char *)candidate, origin);
            if (distance < fast_vec_dist(out, origin)) {
                best = score;
                qcopy(out, candidate);
            }
        }
    }
    return best;
}


/* func_L18_003F50D8 is matched in L18_003F50D8.c (built with -mno-split-addresses). */



/* func_L18_003F5650 is matched in L18_003F5650-g16.c (built with -G16). */

/* func_L18_003F6CA8 is matched in L18_002C4000-move.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

extern void moby_update_ground_check(void *);
extern void protopet_end_action(void *a0, void *a1);
extern void value_set_and_smooth(char *a0, char *a1, BatchA_A18_s32 a2, BatchA_A18_s32 a3, float f12);
extern char g_camera_l18_position[];

/* Advances the moby's frame counter at +0x96, clears the turning flag and, while it is near the
   camera, updates its ground check. Ends its action if it leaves the 5 to 1018 world bounds. */
void protopet_update_step(void *self) {
    Moby *moby = (BatchA_A18_u8 *)self;
    void *vars;
    unsigned short frame_count;

    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE) {
        vars = moby->pvars;
        moby->state_time = frame_count + 1;
    } else {
        vars = moby->pvars;
    }
    *(unsigned short *)((char *)vars + 0x290) = 0;
    if (moby->in_view != 0) {
        if (fast_vec_dist(moby->position, g_camera_l18_position) < 24.0f) {
            moby_update_ground_check(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (moby->position[0] < 5.0f || moby->position[0] > 1018.0f ||
        moby->position[1] < 5.0f || moby->position[1] > 1018.0f ||
        moby->position[2] < 5.0f || moby->position[2] > 1018.0f) {
        protopet_end_action(moby, 0);
    }
    value_set_and_smooth((char *)moby, (char *)vars + 0x2B0, 2, 1, 1.8f);
}

extern float fast_arc_tan(float a, float b);

/* Sets the turning flag in pvars and stores the heading from the moby to the target point as the
   angle to turn to. */
void protopet_start_turn_toward_target(Moby *moby, BatchA_A18_u8 *target) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(unsigned short *)((char *)pvars + 0x290) = 1;
    *(float *)((char *)pvars + 0x264) =
        fast_arc_tan(*(float *)(target + 0x0) - moby->position[0],
                      *(float *)(target + 0x4) - moby->position[1]);
}

/* Tells if the object has run out of time or steps. */
int protopet_is_action_finished(Moby *moby) {
    int result;
    ProtopetVars *vars;

    result = 0;
    vars = moby->pvars;
    if (((unsigned short) (moby->state_time) >= 0xF1U) || ((vars->unk_294) >= (vars->unk_2A4))) {
        result = 1;
    }
    return result;
}

extern float func_00308AD0(BatchA_A18_u8 *a0, BatchA_A18_u8 *a1);
extern BatchA_A18_s32 protopet_is_in_either_active_state(BatchA_A18_u8 *s);

/* Returns 1 if the other moby is within 5.0 units (probably a distance test) and is in one of
   the two states protopet_is_in_either_active_state accepts. */
BatchA_A18_s32 protopet_is_near_pickup_ready(BatchA_A18_u8 *moby, BatchA_A18_u8 *other) {
    BatchA_A18_s32 result = 0;
    if (func_00308AD0(moby + 0x10, other + 0x10) < 5.0f) {
        result = protopet_is_in_either_active_state(other) != 0;
    }
    return result;
}

/* func_L18_003F73B8 */
extern float vec_distance_xy(char *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);

/* The 1.5707964 spelling is load-bearing: this assembler under-rounds by an ulp
   (1.5707964f, 1.57079637f and even 1.5707963705062866f all encode 0x3FC90FDB,
   retail holds 0x3FC90FDC).  Measured by sweeping spellings, COMPILER-NOTES. */
/* Tells if the target is close and in front of the object. */
int protopet_is_target_close_front(char *self, float *point)
{
    Moby *moby = self;
    float *target = point;
    int result = 0;

    if (moby->in_view != 0) {
        if (vec_distance_xy(moby->position, point) < 3.2f) {
            if (FastDiffRots(moby->rot[2],
                             fast_arc_tan(target[0] - moby->position[0],
                                           target[1] - moby->position[1])) < 1.5707965f)
                result = 1;
        }
    }
    return result;
}


extern BatchA_A18_s32 math_random_int_below(BatchA_A18_s32 a0);

extern u8 *protopet_count_group(BatchA_A18_s32 a0, BatchA_A18_u8 *a1);

/* runs the 0x1E gate and, when it clears, the record query into a local buffer;
   answers whether the query found anything */
BatchA_A18_s32 protopet_find_for_group(Moby *moby) {
    BatchA_A18_u8 count_out[16];
    BatchA_A18_s32 pvars;

    if (math_random_int_below(0x1E) == 0) {
        pvars = (BatchA_A18_s32)moby->pvars;
        return protopet_count_group(*(BatchA_A18_s32 *)((char *)pvars + 0x25C), count_out) != 0;
    }
    return 0;
}

extern void moby_set_state(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2);
extern void DeleteMoby(void *);
extern void part_queue_moby_for_glow(void *, int, void *);
extern void protopet_reset_to_idle(BatchA_A18_u8 *a0);

/* Ends the object's current action: clears its state and either hands off to the next step or removes it. */
void protopet_end_action(void *self, void *immediate_arg)
{
    Moby *moby = self;
    int immediate = (int)immediate_arg;
    char *vars = moby->pvars;
    short remaining;

    *(int *)(vars + 0x20) = 0;
    moby_set_state(moby, 0x13, 0);
    moby->flags &= 0xEFFF;
    *(unsigned short *)(vars + 0x292) -= 1;
    remaining = *(unsigned short *)(vars + 0x292);
    if (remaining != -1 || *(short *)(vars + 0x296) == 0xE) {
        if (immediate != 0) {
            protopet_reset_to_idle(moby);
        } else {
            part_queue_moby_for_glow(moby, 0, protopet_reset_to_idle);
        }
    } else {
        if (immediate != 0) {
            DeleteMoby(moby);
        } else {
            part_queue_moby_for_glow(moby, 0, 0);
        }
    }
}

/* Resets the object's flags and puts it back in its idle state. */
void protopet_reset_to_idle(BatchA_A18_u8 *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)((Moby *)moby)->pvars;
    *(unsigned short *)((char *)pvars + 0x88) = 0;
    ((Moby *)moby)->collision = 0;
    ((Moby *)moby)->flags =
        (unsigned short)((((Moby *)moby)->flags & 0xEFFF) | 0x43);
    moby_set_state(moby, 1, 0);
    ((Moby *)moby)->collision = 0;
    ((Moby *)moby)->flags =
        (unsigned short)(((Moby *)moby)->flags & 0xEFFF);
}

/* The group id lists, the entity bank base and the resident group count. The two scalars are
   `sda` arrays of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui`/`lw`) as retail has it in this -G0 unit. */
extern unsigned short *g_condition_target_lists[];
extern char *g_moby_l18_table[] __attribute__((sda));
extern int g_max_l18_group_index[] __attribute__((sda));

/* Counts the entities of kind 0xB69 in state 1 that the group's id list names, stores the count
   through a1 and returns the last of them (0 when there is none). Retail compares the state with
   0xFE and 0xFD before testing it for 1. */
u8 *protopet_count_group(BatchA_A18_s32 group, BatchA_A18_u8 *count_out) {
    unsigned short *entry;
    Moby *entity;
    unsigned char *last;
    BatchA_A18_s32 *count = (BatchA_A18_s32 *)count_out;

    *count = 0;
    if (group == -1)
        return 0;
    last = 0;
    for (entry = g_condition_target_lists[group];
         (group & 0xFF) != 0xFF && group <= g_max_l18_group_index[0] && entry != 0 &&
         ((short)entry[-1] >= 0 || entry == g_condition_target_lists[group]);
         entry++) {
        entity = (unsigned char *)(g_moby_l18_table[0] + ((*entry & 0x7FFF) << 8));
        if (entity == 0)
            break;
        if (entity->oclass == MOBY_CLASS_PROTOPET && entity->state != MOBY_FREE && entity->state != MOBY_DELETED && entity->state == 1) {
            (*count)++;
            last = entity;
        }
    }
    return (BatchA_A18_s32)last;
}

/* func_L18_003F76F0 lives in L18_003F76F0-copy.c. */

extern void vec_scale_to_length(void *a0, void *a1, float f12);
extern void FastVecAdd(void *a0, void *a1, void *a2);

/* the object's state flags and aim angle are set, then the target is handed
   over to the object's controller */
void protopet_attach_to_target(Moby *moby, BatchA_A18_u8 *target, BatchA_A18_s32 flip) {
    float local[4];
    BatchA_A18_u8 *vars;
    BatchA_A18_s32 *info;
    BatchA_A18_s32 link_value;
    BatchA_A18_u8 state;

    vars = moby->pvars;
    state = moby->state;
    if (state == 1) {
        info = (BatchA_A18_s32 *)moby->pclass;
        moby->flags =
            (unsigned short)((moby->flags & 0xFFBE) | 0x1000);
        link_value = info[4];
        moby->flags =
            (unsigned short)(moby->flags & 0xFFFD);
        moby->collision = link_value;
        vars[0x2E] = state;
        moby->unk_7F = 0;
        *(float *)(vars + 0x20) = (float)*(short *)(vars + 0x24);
        vec_scale_to_length(local, target + 0xC0, -0.5f);
        FastVecAdd((BatchA_A18_u8 *)moby->position, target + 0x10, local);
        if (flip != 0) {
            vec_scale_to_length(local, target + 0xD0, 0.5f);
        } else {
            vec_scale_to_length(local, target + 0xD0, -0.5f);
        }
        FastVecAdd((BatchA_A18_u8 *)moby->position, target + 0x10, local);
        moby->rot[2] =
            fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                          *(float *)(target + 0x14) - moby->position[1]);
    }
    *(BatchA_A18_s32 *)(vars + 0x258) = (BatchA_A18_s32)target;
    moby_set_state(moby, 0xB, 2);
    protopet_set_ready_flag((BatchA_A18_u8 *)*(BatchA_A18_s32 *)(vars + 0x258));
}

/* func_L18_003F7988 lives in L18_003F7988-copy.c. */

/* Picks the right animation for the object depending on whether it has a target. */
void protopet_choose_anim_by_target(BatchA_A18_u8 *self) {
    Moby *moby = self;
    BatchA_A18_s32 vars;
    if (moby->behavior != 1) {
        return;
    }
    vars = (BatchA_A18_s32)moby->pvars;
    if (*(BatchA_A18_s32 *)(vars + 0x258) != 0) {
        func_00335668(moby, 0xB, 2);
    } else if (*(BatchA_A18_s32 *)(vars + 0x278) != -1) {
        func_00335668(moby, 0xD, 2);
    } else {
        func_00335668(moby, 0xC, 2);
    }
    func_00335668(moby, 7, -1);
}

extern void protopet_choose_anim_by_target(BatchA_A18_u8 *a0);
/* Runs the animation choice only when the object is in the right mode. */
void protopet_choose_anim_if_active(Moby *moby) {
    if (moby->behavior == 1) {
        protopet_choose_anim_by_target(moby);
    }
}

/* func_L18_003F7AB8 is defined in L18_002C4000-g8.c (this unit has $gp access for it). */

extern void moby_copy_saved_point_below(void *a0, void *a1);
extern void vec_scale_to_length(void *a0, void *a1, float f12);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern float coll_probe_ground_height_below(void *a0, BatchA_A18_s32 a1, float f12);
extern void euler_rotation_basis(char *a, char *b);

/* Switches the moby to state 5 and stores link in its pvars. Given an anchor moby, it also
   places itself 0.3 units back from the anchor's saved point, snaps to the ground, faces that
   point and remembers the anchor. */
void protopet_setup_target_transforms(Moby *self, void *anchor, void *link) {
    char offset[16];
    char anchor_point[16];
    unsigned short flags;
    void *info;
    void *vars;
    void *value;
    float angle;

    flags = self->flags;
    info = (void *)self->pclass;
    flags = (unsigned short)((flags & 0xFFBE) | 0x1000);
    self->flags = flags;
    value = *(void **)((char *)info + 0x10);
    *(void **)&self->collision = value;
    moby_set_state((BatchA_A18_u8 *)self, 5, 2);
    vars = self->pvars;
    *(void **)((char *)vars + 0x74C) = link;
    if (anchor != 0) {
        moby_copy_saved_point_below(anchor, anchor_point);
        vec_scale_to_length(offset, (char *)anchor + 0xD0, -0.3f);
        FastVecAdd(self->position, anchor_point, offset);
        self->position[2] = coll_probe_ground_height_below(self->position, 0, 0.5f);
        angle = fast_arc_tan(*(float *)anchor_point - self->position[0],
                           *(float *)(anchor_point + 4) - self->position[1]);
        self->rot[2] = angle;
        euler_rotation_basis(self->rot_rows, self->rot);
        *(void **)((char *)vars + 0x750) = anchor;
        self->unk_7F = 0;
    }
}

/* A18-void-store-16 freshly exact-verified under family reservation */
/* Sets a flag on the object so it counts as ready. */
void protopet_set_ready_flag(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(BatchA_A18_BatchAs16 *)((char *)pvars + 0x768) = 1;
}

/* A18-cond-select twin of 003F8E80: two independent state gates */
/* Tells if the object is in one of two particular states. */
BatchA_A18_s32 protopet_is_in_either_active_state(BatchA_A18_u8 *moby) {
    BatchA_A18_s32 result = 0;
    if ((((Moby *)moby)->state == 5 && ((Moby *)moby)->unk_BC == 1) || (((Moby *)moby)->state == 3 && ((Moby *)moby)->prev_state == 5)) {
        result = 1;
    }
    return result;
}

/* A09-cond-select-36 freshly exact-verified under family reservation */
/* Tells if the object is in a particular state and sub-state. */
BatchA_A09_s32 protopet_is_in_state_substate(Moby *moby) {
    BatchA_A09_s32 result = 0;
    if (moby->state == 6) { result = (moby->unk_BC == 2); }
    return result;
}

/* func_L18_003F8EA8 is defined in L18_003F8EA8-qcopy.c. */

extern void func_00335388(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2,
                          BatchA_A18_s32 a3);

/* Puts the object into its starting animation and clears its links. */
void protopet_reset_to_start_anim(BatchA_A18_u8 *moby) {
    BatchA_A18_s32 pvars = *(BatchA_A18_s32 *)(moby + 0x68);
    func_00335388(moby, 0, 0, 3);
    *(BatchA_A18_s32 *)(moby + 0x48) = 0;
    *(unsigned short *)((char *)pvars + 0x98) = 0;
    *(BatchA_A18_s32 *)(moby + 0x98) = 0;
    *(unsigned short *)(moby + 0x34) =
        (unsigned short)((*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF);
    func_00335668(moby, 1, 1);
    *(BatchA_A18_s32 *)(moby + 0x98) = 0;
}

/* func_L18_003F9DA0 is defined in L18_002C4000-switch-g8.c. */

extern void moby_reset_to_saved_transform(unsigned char *a0);
extern void protopet_reset_to_spawn(unsigned char *a0);

/* Slot i of the object's eight group ids (the words at +0x60). Retail rebuilds the slot address
   at every test of the walk, which is what an inline helper expanded in place does. */
static __inline__ int L18_GroupId(ProtopetVars *pvars, int i) {
    int off = i << 2;
    int *ids = (int *)((unsigned char *)pvars + 0x60);
    return *(int *)((char *)ids + off);
}

/* Walks the id list of each of the object's eight groups and, for every entity in it, calls the
   handler of its kind (0xD5C, 0x11CC, 0xD9B, 0x11CF or 0xB69), clears the entity's word at +0x98
   and sets bits 0 and 1 of its flags at +0x34; then stores -1 at +0x88 of the object. */
/* Wakes every member of the object's eight groups and resets them. */
void protopet_wake_group_members(Moby *owner) {
    ProtopetVars *vars = owner->pvars;
    unsigned short *entry;
    Moby *entity;
    int i;

    for (i = 0; i < 8; i++) {
        for (entry = g_condition_target_lists[L18_GroupId(vars, i)];
             (L18_GroupId(vars, i) & 0xFF) != 0xFF && L18_GroupId(vars, i) <= g_max_l18_group_index[0] &&
             entry != 0 && ((short)entry[-1] >= 0 || entry == g_condition_target_lists[L18_GroupId(vars, i)]);
             entry++) {
            entity = (unsigned char *)(g_moby_l18_table[0] + ((*entry & 0x7FFF) << 8));
            if (entity == 0)
                break;
            if (entity->oclass == MOBY_CLASS_TRAIN_WITH_RAIL || entity->oclass == 0x11CC /* moby class 4556 */ ||
                entity->oclass == MOBY_CLASS_TRAIN || entity->oclass == 0x11CF /* moby class 4559 */) {
                moby_reset_to_saved_transform(entity);
            } else if (entity->oclass == MOBY_CLASS_PROTOPET) {
                protopet_reset_to_spawn(entity);
            }
            entity->collision = 0;
            entity->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE;
        }
    }
    vars->unk_88 = -1;
}

/* Slot i of the state block's eight group ids (the words at +0x60). */
#define L18_GROUP_ID(i) (*(int *)(state + 0x60 + (i) * 4))

/* The engine's walk over a group's terminated stream of 15-bit actor indices, written as in
   the other matched walks (FOR_EACH_ID in L06_0033BDC0-g8.c). Its repeated `entry != 0` adds a
   label to the exit test that jump.c cannot thread before cse, so the rolled test is not copied
   in front of the loop; the PRE copies then land behind NOTE_INSN_LOOP_BEG, last in the init. */
#define L18_FOR_EACH_ID(entry, i) \
    for (entry = D_L18_001FB320[L18_GROUP_ID(i)]; \
         (L18_GROUP_ID(i) & 0xFF) != 0xFF && L18_GROUP_ID(i) <= D_L18_001B2838[0] && entry != 0 && \
         ((entry != 0 && (short)entry[-1] >= 0) || entry == D_L18_001FB320[L18_GROUP_ID(i)]); \
         entry++)

/* Disables every actor of group i: clears flag bits 0, 1 and 6 and sets bit 12 at +0x34,
   copies the word at +0x10 of the actor's +0x24 block to +0x98 and, unless the owner is of
   kind 0xB69, also clears the byte at +0x31 and sets bit 0 again. */
#define L18_DISABLE_GROUP(i) \
    L18_FOR_EACH_ID(entry, i) { \
        member = D_L18_001B281C[0] + (*entry & 0x7fff) * 0x100; \
        if (member == 0) \
            break; \
        flags = *(unsigned short *)(member + 0x34) & 0xffbc; \
        *(unsigned short *)(member + 0x34) = flags | 0x1000; \
        *(int *)(member + 0x98) = *(int *)(*(char **)(member + 0x24) + 0x10); \
        if (*(short *)(owner + 0xaa) != MOBY_CLASS_PROTOPET) { \
            member[0x31] = 0; \
            *(unsigned short *)(member + 0x34) = flags | 0x1001; \
        } \
    }

/* Disables the actor groups that belong to mode 0-4 of the owner's state block. */
void L18_DisableModeGroups(char *owner, unsigned int mode)
{
    unsigned char *state = ((Moby *)owner)->pvars;
    unsigned short *entry;
    char *member;
    unsigned short flags;

    if (mode >= 8)
        return;
    switch (mode) {
    case 0:
        L18_DISABLE_GROUP(0);
        L18_DISABLE_GROUP(1);
        break;
    case 1:
        L18_DISABLE_GROUP(2);
        break;
    case 2:
        L18_DISABLE_GROUP(3);
        L18_DISABLE_GROUP(5);
        L18_DISABLE_GROUP(6);
        break;
    case 3:
        L18_DISABLE_GROUP(4);
        break;
    case 4:
        L18_DISABLE_GROUP(7);
        break;
    case 5:
    case 6:
    case 7:
        return;
    }
}

#undef L18_DISABLE_GROUP
#undef L18_FOR_EACH_ID
#undef L18_GROUP_ID

/* The bank base and group count again, read-only here: this walk calls nothing, and retail loads
   both once before the walk of each group (the count also once for the whole function) instead of
   rereading them after the stores, as const data lets loop.c hoist them. */
extern char *const D_L18_001B281C_1[] __attribute__((sda));
extern const int D_L18_001B2838_1[] __attribute__((sda));

/* Walks the id list of each of the object's eight groups like func_L18_003F9FB0 and, for every
   entity in it, clears its word at +0x98 and sets bits 0, 1 and 6 of its flags at +0x34 while
   clearing bit 12. */
/* Resets every member of the object's eight groups and turns on their flags. */
void protopet_reset_group_members(Moby *owner) {
    ProtopetVars *vars = owner->pvars;
    unsigned short *entry;
    Moby *entity;
    int i;

    for (i = 0; i < 8; i++) {
        for (entry = g_condition_target_lists[L18_GroupId(vars, i)];
             (L18_GroupId(vars, i) & 0xFF) != 0xFF && L18_GroupId(vars, i) <= D_L18_001B2838_1[0] &&
             entry != 0 && ((short)entry[-1] >= 0 || entry == g_condition_target_lists[L18_GroupId(vars, i)]);
             entry++) {
            entity = (unsigned char *)(D_L18_001B281C_1[0] + ((*entry & 0x7FFF) << 8));
            if (entity == 0)
                break;
            entity->collision = 0;
            entity->flags = (entity->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
        }
    }
}

/* Uses up one count from the object's counter if there is any left. */
BatchA_A18_s32 protopet_try_use_counter(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    if (*(short *)((char *)pvars + 0xA8) > 0) {
        *(unsigned short *)((char *)pvars + 0xA8) =
            (unsigned short)(*(unsigned short *)((char *)pvars + 0xA8) - 1);
        return 1;
    }
    return 0;
}

/* Adds one to the object's counter. */
void protopet_increment_counter(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(unsigned short *)((char *)pvars + 0xA8) =
        (unsigned short)(*(unsigned short *)((char *)pvars + 0xA8) + 1);
}

/* Returns the group ID at index i in the array that starts at pvars + base. */
static __inline__ int L18_SelectionGroupId(char *pvars, int i, int base) {
    int off = i << 2;
    int *groups = (int *)(pvars + base);
    return *(int *)((char *)groups + off);
}

/* Selects the source, secondary member and target from the owner's three group
   lists. The first target scan prefers entries passing the flag and distance tests. */
int SelectGroupMembersAndTarget(Moby *owner, int slot) {
    char *secondary[2];
    char *state = owner->pvars;
    char *source = 0;
    char *selected = 0;
    Moby *entity;
    int i;

    memset(secondary, 0, 8);
    {
        unsigned short *entry;
        for (entry = g_condition_target_lists[L18_SelectionGroupId(state, slot, 0)];
             (L18_SelectionGroupId(state, slot, 0) & 0xff) != 0xff &&
             L18_SelectionGroupId(state, slot, 0) <= g_max_l18_group_index[0] && entry != 0 &&
             ((short)entry[-1] >= 0 ||
              entry == g_condition_target_lists[L18_SelectionGroupId(state, slot, 0)]); entry++) {
            entity = g_moby_l18_table[0] + (*entry & 0x7fff) * 0x100;
            if (entity == 0) break;
            if (entity != 0 && entity->state != 0xfe &&
                entity->state != 0xfd &&
                (entity->flags & MOBY_HIDDEN) != 0) {
                source = entity;
                break;
            }
        }
    }
    if (source == 0) return 0;
    for (i = 0; i < 1; i++) {
        {
            unsigned short *entry;
            for (entry = g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x20)];
                 (L18_SelectionGroupId(state, slot, 0x20) & 0xff) != 0xff &&
                 L18_SelectionGroupId(state, slot, 0x20) <= g_max_l18_group_index[0] && entry != 0 &&
                 ((short)entry[-1] >= 0 ||
                  entry == g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x20)]); entry++) {
                entity = g_moby_l18_table[0] + (*entry & 0x7fff) * 0x100;
                if (entity == 0) break;
                if (entity != secondary[0] && entity != 0 &&
                    entity->state != 0xfe &&
                    entity->state != 0xfd &&
                    (entity->flags & MOBY_HIDDEN) != 0) {
                    secondary[i] = entity;
                    break;
                }
            }
        }
    }
    if (secondary[0] == 0) return 0;
    {
        unsigned short *entry;
        for (entity = 0, entry = g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x10)];
             (L18_SelectionGroupId(state, slot, 0x10) & 0xff) != 0xff &&
             L18_SelectionGroupId(state, slot, 0x10) <= g_max_l18_group_index[0] && entry != 0 &&
             ((short)entry[-1] >= 0 ||
              entry == g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x10)]); entry++) {
            entity = g_moby_l18_table[0] + (*entry & 0x7fff) * 0x100;
            if (entity == 0) break;
            if (entity->in_view != 0 &&
                vec_distance_squared_xy((&g_hero.motion), entity->position) > 16.0f &&
                moby_is_state_two((unsigned char *)entity) == 0) {
                selected = entity;
                break;
            }
        }
    }
    if (selected == 0) {
        {
            unsigned short *entry;
            for (entity = 0, entry = g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x10)];
                 (L18_SelectionGroupId(state, slot, 0x10) & 0xff) != 0xff &&
                 L18_SelectionGroupId(state, slot, 0x10) <= g_max_l18_group_index[0] && entry != 0 &&
                 ((short)entry[-1] >= 0 ||
                  entry == g_condition_target_lists[L18_SelectionGroupId(state, slot, 0x10)]); entry++) {
                entity = g_moby_l18_table[0] + (*entry & 0x7fff) * 0x100;
                if (entity == 0) break;
                if (moby_is_state_two((unsigned char *)entity) == 0) {
                    selected = entity;
                    break;
                }
            }
        }
        if (selected == 0) goto fail;
    }
    protopet_setup_target_transforms(source, entity, (void *)L18_SelectionGroupId(state, slot, 0x10));
    protopet_attach_to_target((unsigned char *)secondary[0], (unsigned char *)source, 0);
    moby_enter_hit_state((unsigned char *)selected, 1);
    return 1;
fail:
    return 0;
}

/* func_L18_003FAE50 lives in L18_003FAE50-beam.c. */

/* func_L18_003FB500 lives in L18_003FB500.c. */

/* func_L18_003FB5E8 is matched in its own unit, src/levels/shared/moby/moby_copy_saved_point_below.c (-frac2-qcopy). */

/* Starts one of two animations on the object and clears its links. */
void protopet_start_enter_anim(Moby *moby, BatchA_A18_s32 alternate) {
    if (alternate != 0) {
        func_00335668(moby, 3, -1);
    } else {
        func_00335668(moby, 2, -1);
    }
    moby->collision = 0;
    moby->flags =
        (unsigned short)((moby->flags | 0x41) & 0xEFFF);
}

/* func_L18_003FC9B8 lives in L18_003F7988-copy.c. */

/* func_L18_003FCA38 is defined in L18_003FCA38-g8.c. */



/* func_L18_003FCC48 lives in L18_003FCC48-particles.c. */

/* func_L18_003FCD70 lives in L18_003FCD70-particles.c. */


/* store -1 into field 0x74 of the object at s[0x68] */
void protopet_clear_link_minus_one(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(BatchA_A18_s32 *)((char *)pvars + 0x74) = -1;
}

/* Clears the object's saved link value to zero. */
void protopet_clear_link_zero(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(BatchA_A18_s32 *)((char *)pvars + 0x74) = 0;
}


extern void func_0033A0B0(BatchA_A18_u8 *a0, BatchA_A18_u8 *a1);
extern void func_0032D118(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, BatchA_A18_s32 a2,
                          BatchA_A18_s32 a3);

/* Sets the object to its default look with mid-grey color. */
void moby_reset_color_grey(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    *(unsigned short *)((char *)pvars + 0x50) = 0;
    *(unsigned short *)((char *)pvars + 0x52) = 1;
    func_0033A0B0(moby, (BatchA_A18_u8 *)pvars + 0x50);
    *(BatchA_A18_u8 *)((char *)pvars + 0x54) = 0x80;
    *(BatchA_A18_u8 *)((char *)pvars + 0x55) = 0x80;
    *(BatchA_A18_u8 *)((char *)pvars + 0x56) = 0x80;
    func_0032D118(moby, 0x80, 0x80, 0x80);
}


/* func_L18_00426E48 lives in L18_00426E48-g8.c. */

extern void func_002EC9C8(BatchA_A18_u8 *a0, BatchA_A18_s32 a1);

/* While moby byte 0xBC is 0, starts anim_id with a blend unless it is already playing. Otherwise
   passes anim_id and start_frame to another routine instead. */
void moby_start_or_forward_anim(Moby *moby, BatchA_A18_s32 anim_id, BatchA_A18_s32 start_frame, float blend_frames) {
    if (moby->unk_BC == 0) {
        if (moby->next_seq != anim_id) {
            func_00335388(moby, anim_id, start_frame, (BatchA_A18_s32)blend_frames);
        }
    } else {
        func_002EC9C8((BatchA_A18_u8 *)anim_id, start_frame);
    }
}

extern void moby_set_controller_speed_limits(BatchA_A18_u8 *, float, float, float, float);
extern int fast_dec_word_timer(void *a0);

/* If the pending flag at pvars+0x39F is set, converts four tuning values from per-second units
   (angles in degrees) to per-frame units and applies them as the controller's speed limits.
   Clears the flag. */
void moby_apply_pending_speed_limits(Moby *moby) {
    BatchA_A18_u8 *pvars = moby->pvars;
    if (moby->group != 0xFF) {
        if (*(BatchA_A18_u8 *)(pvars + 0x39F) != 0) {
            moby_set_controller_speed_limits(moby, 0.00027777778450399637f * *(float *)(pvars + 0x3C4),
                          0.01666666753590107f * *(float *)(pvars + 0x3C0),
                          4.848137450608192e-06f * *(float *)(pvars + 0x3D4),
                          0.0002908882452175021f * *(float *)(pvars + 0x3D0));
            fast_dec_word_timer(*(void **)(pvars + 0x388));
        }
    }
    *(BatchA_A18_u8 *)(pvars + 0x39F) = 0;
}

extern int fast_dec_word_timer(void *a0);

/* Releases the shared resource used by the object, if it holds one. */
void moby_release_shared_resource(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    if (moby->group != 0xFF && *(BatchA_A18_u8 *)(pvars + 0x3B0) != 0) {
        fast_dec_word_timer(*(void **)(pvars + 0x3AC));
    }
    *(BatchA_A18_u8 *)(pvars + 0x3B0) = 0;
}

/* Takes a hold on the shared resource used by the object, if it does not have one yet. */
void moby_acquire_shared_resource(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    BatchA_A18_s32 use_count;
    if (moby->group == 0xFF) {
        return;
    }
    if (*(BatchA_A18_u8 *)(pvars + 0x3B0) != 0) {
        return;
    }
    use_count = *(BatchA_A18_s32 *)(pvars + 0x3AC);
    (*(BatchA_A18_s32 *)use_count)++;
    *(BatchA_A18_u8 *)(pvars + 0x3B0) = 1;
}

extern BatchA_A18_s32 path_measure_moby_against_entry(BatchA_A18_u8 *a0, BatchA_A18_s32 a1, float f12);
extern BatchA_A18_s32 path_apply_entry_to_moby(BatchA_A18_u8 *a0, BatchA_A18_s32 a1,
                                        BatchA_A18_s32 a2, BatchA_A18_s32 a3);

/* Records path_id in the moby's pvars and, unless it is -1, tries to put the moby on that path.
   Returns the short at pvars+0x1C8 on success, else -1. */
BatchA_A18_s32 moby_set_path(Moby *moby, BatchA_A18_s32 path_id, BatchA_A18_s32 a2) {
    BatchA_A18_u8 *pvars = moby->pvars;
    BatchA_A18_s32 measure;
    *(BatchA_A18_s32 *)(pvars + 0x38C) = path_id;
    if (path_id == -1) {
        *(BatchA_A18_BatchAs16 *)(pvars + 0x1C8) = (BatchA_A18_BatchAs16)path_id;
        return -1;
    }
    measure = path_measure_moby_against_entry((BatchA_A18_u8 *)moby->position, path_id, 0.0f);
    if (path_apply_entry_to_moby(moby, path_id, a2, measure) != 0) {
        return *(short *)(pvars + 0x1C8);
    }
    *(unsigned short *)(pvars + 0x1C8) = 0;
    return -1;
}

extern BatchA_A18_s32 path_get_entry_id(void *a0);

/* Toggles the short at pvars+0x1CA: clears it and returns 0 if set, otherwise fills it with the
   entry id of the stored path and returns 1. */
BatchA_A18_s32 moby_toggle_anim_helper(Moby *moby) {
    BatchA_A18_s32 pvars = (BatchA_A18_s32)moby->pvars;
    if (*(short *)((char *)pvars + 0x1CA) != 0) {
        *(BatchA_A18_BatchAs16 *)((char *)pvars + 0x1CA) = 0;
        return 0;
    }
    *(BatchA_A18_BatchAs16 *)((char *)pvars + 0x1CA) =
        (BatchA_A18_BatchAs16)path_get_entry_id(*(void **)((char *)pvars + 0x38C));
    return 1;
}

/* func_L18_00427208 is defined in L18_00427208-qcopy.c. */

/* func_L18_004273F0 is matched in L18_004273F0-g8.c (built with -frac2-qcopy). */

/* func_L18_00427688 lives in L18_00427688-g32.c. */

/* func_L18_00427B48: 144 bytes against retail's 148; the chain pointer and the
   stored 1 take each other's register. Deposited in nonmatching/levels/. */
