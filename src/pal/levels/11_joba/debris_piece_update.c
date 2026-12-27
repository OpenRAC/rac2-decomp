#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/debris_piece.h"
extern f32 g_debris_velocity_scale __attribute__((sda));
extern s32 g_debris_lifetime_base __attribute__((sda));
extern f32 g_debris_scale_factor_l11 __attribute__((sda));
extern u8 g_sheepinator_weapon_index[];

/* Scales the state's vector by the level's factor, clamps its timer to the state's
   limit, and runs the two animation angles through the engine's wrap function. */
void debris_piece_update_l11_pal(u8 *object) {
    Moby *moby = object;
    DebrisPieceVars *vars = moby->pvars;
    f32 vel_x, vel_y, fall, min_fall;

    FastVecAdd(moby->position, moby->position, (f32 *)vars);
    fall = vars->height - 0.006f;
    vel_x = *(f32 *)(vars + 0x0) * g_debris_velocity_scale;
    vel_y = *(f32 *)((u8 *)vars + 0x4) * g_debris_velocity_scale;
    min_fall = *(f32 *)((u8 *)vars + 0x20);
    vars->height = fall;
    *(f32 *)(vars + 0x0) = vel_x;
    *(f32 *)((u8 *)vars + 0x4) = vel_y;
    if (fall < min_fall)
        vars->height = min_fall;
    moby->rot[2] = FastAddRotations(moby->rot[2], *(f32 *)((u8 *)vars + 0x28));
    moby->rot[0] = FastAddRotations(moby->rot[0], *(f32 *)((u8 *)vars + 0x2C) * (f32)*(s32 *)((u8 *)vars + 0x24));
    vel_x = math_fabs(moby->rot[0]);
    if (vel_x > 0.78539824f)
        *(s32 *)((u8 *)vars + 0x24) = -*(s32 *)((u8 *)vars + 0x24);
    if (fast_dec_word_timer((u8 *)vars + 0x1C) != 0) {
        DeleteMoby(moby);
    } else if (moby->in_view == 0) {
        DeleteMoby(moby);
    } else if (*(s32 *)((u8 *)vars + 0x1C) < 0x19) {
        if (fast_dec_byte_timer(&moby->alpha) != 0)
            DeleteMoby(moby);
    }
}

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
extern u8 g_joba_choice_table[];

/* Spawns a moby at POSITION pushed three frames along MOTION, with random swing and spin
   rates, a random lifetime around g_debris_lifetime_base frames and the level's scale (doubled
   when the current selection record is enabled). */
Moby *debris_spawn_piece_l11_pal(void *unused, f32 *position, f32 *motion) {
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
        vars->swingRate = math_random_float_range(200.0f, 370.0f) * PAL_SPEED(DEG_PER_SEC(1));
        vars->swingDir = -1;
        if (rand() & 1) {
            vars->swingDir = 1;
            piece->rot[1] = -piece->rot[1];
        }
        piece->rot[2] = math_random_angle();
        vars->spinRate = -(math_random_float_range(200.0f, 550.0f) * PAL_SPEED(DEG_PER_SEC(1)));
        vars->random10 = math_random_angle();
        vars->random14 = math_random_angle();
        low = FloatToInt((f32)g_debris_lifetime_base * 0.7f);
        vars->lifetime = PAL_FRAMES(math_random_int_range(low, FloatToInt((f32)g_debris_lifetime_base * 1.2f)));
        piece->scale *= g_debris_scale_factor_l11;
        if (((WeaponRow *)(g_joba_choice_table + g_sheepinator_weapon_index[0] * 0xE0))->level)
            piece->scale += piece->scale;
        vars->minFall = math_random_float_range(-1.2f, -0.4f) * PAL_SPEED(PER_SEC(1));
        refresh_moby_spatial_bounds(piece);
        moby_copy_hero_light(piece);
    }
    return piece;
}
