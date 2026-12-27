#include "common.h"
#include "moby_classes.h"
#include "structs/ship_item.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/flying_enemy3987.h"
#include "pvars/lightning_strip_call_ctor.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"

extern short g_lightning_strip_timers[4];
extern short g_lightning_strip_states[4];
extern char g_lightning_l10_strip_points[];

extern ShipItem g_ship_items_l10[];

/* Report whether any configured status in the selected eleven records is nonzero */
int status_any_record_nonzero(void)
{
    if (g_ship_items_l10[SHIP_ITEM_TORPEDO].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_MINE].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_NUKE].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_HYPERSPACE].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_LASER_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_MISSILE_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_TORPEDO_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_MINE_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_SHIELD_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_BOOST_2].is_active != 0 ||
        g_ship_items_l10[SHIP_ITEM_SHIELD_3].is_active != 0)
        return 1;
    return 0;
}

/* Creates a strip-effect object with its supplied vectors and rendering parameters. */
void *CreateEnergyStrip(void *position, void *direction, s32 duration, s32 kind,
                       s32 first, s32 second, float jitter, s32 third, s32 texture,
                       float width, float height, float fade) {
    Moby *object = CreateMoby(MOBY_CLASS_LIGHTNING_STRIP_REFRESH_CALL_CTOR);
    LightningStripCallCtorVars *state;
    int i;
    if (object) {
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 255;
        object->in_view = 1;
        object->state = 0;
        state->unk_2C = kind;
        state->duration = duration;
        state->unk_14 = first;
        state->unk_18 = second;
        state->third = third;
        state->width = width;
        state->height = height;
        state->fade = fade;
        state->texture = texture;
        state->jitter = jitter;
        qcopy(state, direction);
        qcopy(object->position, position);
        for (i = 2; i >= 0; i--) g_lightning_strip_timers[i] = -1;
    }
    return object;
}

extern void RebuildTimedLightningStripPoints(void *);
extern u8 g_lightning_draw_callback_data[];

/* Refreshes and then hands the constructor at 0x0039D9C0 to the callback list. */
void lightning_strip_refresh_call_ctor(void *moby) {
    RebuildTimedLightningStripPoints(moby);
    gfx_add_draw_callback_third(g_lightning_draw_callback_data, moby);
}

/* Rebuilds each expired lightning strip and jitters its interior control points. */
void RebuildTimedLightningStripPoints(void *object) {
    f32 point[4];
    f32 direction[4];
    f32 result[4];
    Moby *self = object;
    LightningStripCallCtorVars *state = self->pvars;
    f32 t;
    int strip, i, j;
    for (strip = 0; strip < 4; strip++) {
        if (FastDecTimer(&g_lightning_strip_timers[strip])) {
            g_lightning_strip_timers[strip] = 2;
            g_lightning_strip_states[strip] = 0;
            qcopy(point, state);
            point[0] += math_random_float_range(0.0f, 0.0f);
            point[1] += math_random_float_range(0.0f, 0.0f);
            point[2] += math_random_float_range(0.0f, 0.0f);
            FastVecSub(direction, point, self->position);
            vec_scale_to_length(direction, direction, 0.5f);
            FastVecAdd(direction, point, direction);
            for (i = 0; i < 8; i++) {
                t = (f32)i * 0.1f;
                if (i == 7) t = 1.0f;
                math_l00_interpolate_cubic_vector(result, self->position, point, direction, direction, t);
                qcopy(((f32 (*)[8][4])g_lightning_l10_strip_points)[strip][i], result);
            }
            for (j = 1; j < 7; j++) {
                qcopy(result, ((f32 (*)[8][4])g_lightning_l10_strip_points)[0][j]);
                result[0] += math_random_signed_float_range(0.0f, state->jitter);
                result[1] += math_random_signed_float_range(0.0f, state->jitter);
                result[2] += math_random_signed_float_range(0.0f, state->jitter);
                qcopy(((f32 (*)[8][4])g_lightning_l10_strip_points)[0][j], result);
            }
        }
    }
}

extern int g_lightning_strip_counter __attribute__((sda));

extern char g_lightning_l10_strip_points[];

extern void DrawHrugisRibbon(void *, int, int, int, float, float, float, int, int);

/* Ticks the level's spawn counter down to zero, else spends the record through the effect
   constructor at 0x0039DA48 with the record's own vectors. */
void lightning_build_strip_from_records(Moby *moby) {
    LightningStripCallCtorVars *vars = moby->pvars;

    if (fast_dec_word_timer((char *)vars + 0x10) == 0) {
        DrawHrugisRibbon(g_lightning_l10_strip_points, vars->third, vars->texture, 8,
                          vars->height, vars->fade,
                          vars->width, vars->unk_14, vars->unk_18);
    } else {
        g_lightning_strip_counter = g_lightning_strip_counter - 1;
        if (g_lightning_strip_counter < 0)
            g_lightning_strip_counter = 0;
        DeleteMoby(moby);
    }
}

/* The engine's effect call: four floats in $f12-$f15, the object in $a0 and seven
   words in $a1-$a3, $t0-$t2. The fourth float sits after the object arguments
   because the retail code sets the registers up in that order. */
extern void SpawnSpaceProjectile(void *, int, int, float, int, float, float, float, int, int, int);

/* Kills the object: the type at 0x20 picks the effect, and the hit state at 0x268
   ends up at 0x19. */
void lightning_object_update_state(void *self)
{
    Moby *moby = self;
    FlyingEnemy3987Vars *state = moby->pvars;
    FlightMotion *motion = moby_get_motion_data(moby);

    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (state->delay != 0)
        return;
    if (moby->state == 2) {
        SpawnSpaceProjectile(moby, 0x60000080, 0, 0.9f, 1, 13.0f, 4.5f, 1.0f, 0, -1, 0);
    } else if (moby->state == 1) {
        if (math_random_int_below(2) != 0)
            SpawnSpaceProjectile(moby, 0x60800000, 1, 0.6f, 0, 5.0f, 1.0f, 1.0f, 0, -1, 0);
        else
            SpawnSpaceProjectile(moby, 0x60800080, 1, 0.6f, 0, 5.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (math_random_int_below(3) == 0)
        PlayMobySound(0, 0, moby);
    state->delay = 0x19;
}
