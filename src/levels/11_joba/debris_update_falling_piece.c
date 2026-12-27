#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/debris_falling_piece.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

/* The scale factor of the state's two velocity halves, reached through $gp. */
extern f32 g_debris_velocity_scale __attribute__((sda));

/* Scales the state's vector by the level's factor, clamps its timer to the state's
   limit, and runs the two animation angles through the engine's wrap function. */
/* Updates a falling, swinging piece of debris: it slows down, drops and spins. */
void debris_update_falling_piece(u8 *moby_arg) {
    Moby *moby = moby_arg;
    DebrisFallingPieceVars *vars = moby->pvars;
    f32 value_a, value_b, fall_speed, minFall;

    FastVecAdd(moby->position, moby->position, (f32 *)vars);
    fall_speed = vars->fall_speed - PER_SEC_SQ(15);
    value_a = vars->velocity_x * g_debris_velocity_scale;
    value_b = vars->velocity_y * g_debris_velocity_scale;
    minFall = vars->min_fall;
    vars->fall_speed = fall_speed;
    vars->velocity_x = value_a;
    vars->velocity_y = value_b;
    if (fall_speed < minFall)
        vars->fall_speed = minFall;
    moby->rot[2] = FastAddRotations(moby->rot[2], vars->yaw_speed);
    moby->rot[0] = FastAddRotations(moby->rot[0], vars->pitch_speed * (f32)vars->direction);
    value_a = math_fabs(moby->rot[0]);
    if (value_a > DEG(45))
        vars->direction = -vars->direction;
    if (fast_dec_word_timer(&vars->life) != 0) {
        DeleteMoby(moby);
    } else if (moby->in_view == 0) {
        DeleteMoby(moby);
    } else if (vars->life < 0x1E) {
        if (fast_dec_byte_timer(&moby->alpha) != 0)
            DeleteMoby(moby);
    }
}

extern void curve_build_jittered_points_l11(void *points, s32 count, void *control, f32 noise);
extern void ribbon_draw_two_layer_l11(void *points, s32 count, s32 flags, u32 color0, u32 color1,
                              f32 width, f32 scale);
extern s32 g_ribbon_point_count_l11 __attribute__((sda));
extern f32 g_ribbon_jitter __attribute__((sda));
extern f32 g_ribbon_direction_min __attribute__((sda));
extern f32 g_ribbon_direction_max __attribute__((sda));
extern f32 g_ribbon_width_min __attribute__((sda));
extern f32 g_ribbon_width_max __attribute__((sda));
extern f32 g_ribbon_height_min __attribute__((sda));
extern f32 g_ribbon_height_max __attribute__((sda));
extern f32 g_ribbon_offset_scale __attribute__((sda));
extern u32 g_ribbon_inner_color_l11 __attribute__((sda));
extern u32 g_ribbon_outer_color_l11 __attribute__((sda));

/* Builds a randomized strip from the object's position, as gfx_draw_random_glow_strip_l18 does from
   its state's point: two control points, two random tangents, then the ribbon. */
/* Draws a jagged, lightning-like ribbon starting at the object's position. */
void gfx_draw_random_glow_strip_l11(Moby *self) {
    f32 control[10][4];
    s32 count = g_ribbon_point_count_l11;
    VecQuad points[count];
    DebrisFallingPieceVars *vars = self->pvars;
    s32 texture;
    f32 width, height;

    qcopy(control[0], self->position);
    qcopy(control[1], self->position);
    vec_add_random_offset(control[1], g_ribbon_offset_scale * vars->pitch_speed);
    vec_random_direction(control[2], g_ribbon_direction_min, g_ribbon_direction_max);
    vec_random_direction(control[3], g_ribbon_direction_min, g_ribbon_direction_max);
    texture = math_random_int_range(16, 64);
    width = math_random_float_range(g_ribbon_width_min, g_ribbon_width_max);
    height = math_random_float_range(g_ribbon_height_min, g_ribbon_height_max);
    curve_build_jittered_points_l11(points, g_ribbon_point_count_l11, control, g_ribbon_jitter);
    ribbon_draw_two_layer_l11(points, g_ribbon_point_count_l11, texture, g_ribbon_inner_color_l11, g_ribbon_outer_color_l11, width, height);
}

extern s32 g_debris_lifetime_base __attribute__((sda));
extern f32 g_debris_scale_factor_l11 __attribute__((sda));
extern u8 g_sheepinator_weapon_index[];
extern WeaponRow g_weapon_table_l11[];

/* The spawned piece's private block, as debris_update_falling_piece updates it. */
typedef struct {
    f32 velocity[4];
    f32 random10;
    f32 random14;
    s32 pad18;
    s32 lifetime;
    f32 minFall;
    s32 swingDir;
    f32 spinRate;
    f32 swingRate;
} Piece;

/* Spawns a moby at POSITION pushed three frames along MOTION, with random swing and spin
   rates, a random lifetime around g_debris_lifetime_base frames and the level's scale (doubled
   when the current selection record is enabled). */
/* Creates one flying piece of debris at a position and gives it a random spin and
   lifetime. */
Moby *debris_spawn_piece_l11(void *unused, f32 *position, f32 *motion) {
    Moby *piece = CreateMoby(MOBY_CLASS_FEATHER);

    if (piece != 0) {
        Piece *vars;
        s32 low;

        piece->flags |= MOBY_IS_TARGET;
        piece->update_dist = 0x40;
        piece->draw_dist = 0x20;
        piece->in_view = 1;
        vars = piece->pvars;
        piece->state = 0;
        piece->command = 0;
        qcopy(piece->position, position);
        piece->position[2] += math_random_float_range(0.2f, 0.7f);
        piece->position[0] += motion[0] * 3.0f;
        piece->position[1] += motion[1] * 3.0f;
        qcopy(vars, motion);
        piece->rot[1] = math_random_signed_float_range(DEG(10), DEG(30));
        piece->rot[0] = math_random_float_range(DEG(10), DEG(45));
        vars->swingRate = math_random_float_range(200.0f, 370.0f) * DEG_PER_SEC(1);
        vars->swingDir = -1;
        if (rand() & 1) {
            vars->swingDir = 1;
            piece->rot[1] = -piece->rot[1];
        }
        piece->rot[2] = math_random_angle();
        vars->spinRate = -(math_random_float_range(200.0f, 550.0f) * DEG_PER_SEC(1));
        vars->random10 = math_random_angle();
        vars->random14 = math_random_angle();
        low = FloatToInt((f32)g_debris_lifetime_base * 0.7f);
        vars->lifetime = math_random_int_range(low, FloatToInt((f32)g_debris_lifetime_base * 1.2f));
        piece->scale *= g_debris_scale_factor_l11;
        if (g_weapon_table_l11[g_sheepinator_weapon_index[0]].level)
            piece->scale += piece->scale;
        vars->minFall = math_random_float_range(-1.2f, -0.4f) * PER_SEC(1);
        refresh_moby_spatial_bounds(piece);
        moby_copy_hero_light(piece);
    }
    return piece;
}
