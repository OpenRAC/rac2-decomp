#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "moby_classes.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"

typedef struct { Vec4 row[4]; } EffectMatrix4;

/* Blend the nearby pressure-surface contact using a full64-byte inverse matrix. */
void racer_update_boost_pad_contact_pal(Moby *object, EnemyHoverbikeVars *vars) {
    Vec4 delta;
    EffectMatrix4 inverse;
    Moby *pad;
    unsigned char *contact;
    int kind;
    float distance_squared;

    if (vars->boost_pad_group == -1) {
        return;
    }
    GetFirstMobyInGroup(&pad, vars->boost_pad_group, 0, 0);
    while (pad) {
        kind = pad->oclass;
        if (kind == MOBY_CLASS_HOVERBOARD_BOOST_PAD || kind == MOBY_CLASS_CHILD_MOBY_STREAM) {
            FastVecSub(&delta, pad->position, object->position);
            distance_squared = FastVecDot(&delta, &delta);
            if (!(20.0f < distance_squared)) {
                set_identity_matrix(&inverse);
                matrix_from_basis_rows(&inverse, pad->rot_rows);
                transform_vector(&delta, &delta, &inverse);
                if (math_fabs(delta.f[0]) < 2.8f && math_fabs(delta.f[1]) < 1.25f && math_fabs(delta.f[2]) < 1.5f) {
                    contact = pad->pvars;
                    if (vars->boost_time == 0 && ((unsigned char *)vars->target)[0x20] != 3)
                        PlayMobySound(0, 0, pad);
                    vars->boost_time = *(unsigned short *)contact;
                }
            }
        }
        GetNextMobyInGroup(&pad, pad, 0, 0);
    }
    if (vars->boost_time != 0) {
        vars->is_boosted = 1;
        ApproachValue(&vars->boost_speed, 0.120000005f, 0.008f);
        if (vars->boost_time) FastDecTimer(&vars->boost_time);
    } else {
        vars->is_boosted = 0;
        ApproachValue(&vars->boost_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(10)));
    }
}

/* racer_reset_for_race_pal, the PAL copy of racer_reset_for_race: the same C, where the rates become
   per-50 Hz-frame values (0.3691667f to 0.443f, 0.0116667f to 0.014f, 0.0333333f to 0.04f), the
   timer's 60.0f becomes the scaled (x * 300.0f + 2.0f) * 0.16666667f, and MobyAnimAdvance becomes
   func_PAL_002A0F68. */
extern LevelPath *g_paths_l04[];
extern void anim_sample_key_track(void *, void *, void *, void *, float, float);
extern void func_PAL_002A0F68(void *);

void racer_reset_for_race_pal(Moby *racer)
{
    EnemyHoverbikeVars *vars = racer->pvars;
    float places_behind;
    LevelPath *route;

    vars->place = vars->start_place;
    vec_copy(racer->position, vars->start_position);
    vec_copy(racer->rot, vars->start_rotation);
    vars->unk_0A0 = 0;
    places_behind = IntToFloat(vars->place - 1);
    vars->goal_speed = PAL_SPEED(0.36916667f) - places_behind * 0.014f
                      - (1.0f - (float)vars->skill * 0.1f) * PAL_SPEED(PER_SEC(2));
    vars->speed = 0;
    vars->speed_velocity = 0;
    vars->boost_speed = 0;
    vars->is_boosted = 0;
    vars->boost_time = 0;
    vars->lap = 0;
    vars->wall_frames = 0;
    if (vars->path == -1) {
        vars->route = g_paths_l04[vars->start_route];
    } else {
        vars->route = g_paths_l04[vars->path];
    }
    vars->route_distance = 5.0f;
    vars->rate_scale = 1.0f;
    vars->unk_0AC = 0;
    vars->route_key = 0;
    vars->route_fraction = 0;
    vars->roll_velocity = 0;
    vars->up_velocity = 0;
    vars->turn_speed = 0;
    vars->near_hero = 0;
    vars->target_roll = 0;
    vars->ground_hit = 0;
    vars->ramp_phase = 0;
    vars->in_air = 0;
    vars->air_frames = 0;
    vars->sink = 0;
    vars->wobble_phase = 0;
    vars->land_frames = 0;
    vars->knock_frames = 0;
    vars->can_crash = 0;
    vars->land_tilt = 0;
    vars->passed_checkpoint = 0;
    vars->route_choice_frames = 0;
    qzero(vars->velocity);
    qzero(vars->gravity);
    qzero(vars->knock_direction);
    route = vars->route;
    anim_sample_key_track(route, &vars->route_key, &vars->route_fraction, vars->route_point, vars->route_distance, route->points[0].w);
    vars->side_offset = math_random_float_range(-1.5f, 1.5f);
    vars->side_offset_time = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f);
    vars->extra_side_offset = 0;
    racer->collision = racer->pclass->collision;
    racer->flags = (racer->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1400; /* without 0x41: hidden (assumed) */
    if (!vars->rider) {
        vars->rider = moby_spawn_at_parent_pose(racer, MOBY_CLASS_ENEMY_HOVERBIKE_RACER, 0.25f);
        if (!vars->rider) {
            goto done;
        }
    }
    {
        Moby *rider = vars->rider;

        rider->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    }
    vec_copy(vars->rider->position, racer->position);
    vec_copy(vars->rider->rot, racer->rot);
    vars->rider->update_dist = 0;
    func_PAL_002A0F68(vars->rider);
    refresh_moby_spatial_bounds(vars->rider);
done:
    vars->was_bumped = 0;
    vars->hit_side = -1;
    vars->taunt_delay = 0;
    racer->state = 2;
    vars->course_path = -1;
    vars->has_chosen_route = vars->fight_frames = vars->course_point = vars->race_distance = vars->crash_count = vars->finish_time = vars->unk_19C = 0;
}
