#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"

#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
extern f32 g_ship_second_phase_pos __attribute__((sda));
extern f32 g_ship_second_phase_hero_pos __attribute__((sda));
extern f32 g_ship_second_phase_hero_rot __attribute__((sda));
extern f32 g_ship_second_phase_camera_origin __attribute__((sda));
extern f32 g_ship_second_phase_camera_y;
extern f32 g_ship_second_phase_camera_z;
extern f32 g_ship_fade_seconds_param __attribute__((sda));
extern f32 g_ship_approach_minutes_param __attribute__((sda));
extern u16 **g_instance_groups_l07;
extern u8 *g_tie_table_l07;
extern s32 g_occlusion_mode_l07;
extern void hero_reset_position_and_direction_pal(void *obj, void *pos, s32 a2, s32 a3);

/* Starts the second phase of the object: its two position vectors, the shared timer record, the
   effect call and the camera-facing vector, then raises bit 2 of every record of the group. */
void ship_start_second_phase_pal(Moby *moby, s32 group)
{
    f32 look_angles[4];
    f32 eye_pos[4];
    SiberiusShipVars *vars;
    u16 *entry;
    u8 *record;
    f32 flat_dist;
    f32 *camera_origin;

    moby_set_state(moby, 5, -1);
    qcopy(moby->position, &g_ship_second_phase_pos);
    qcopy(moby->rot, &g_ship_second_phase_hero_pos);
    moby->flags &= ~MOBY_NO_UPDATE;
    refresh_moby_spatial_bounds(moby);
    vars = moby->pvars;
    g_music_state.queued_secondary_track = (vars->music_track & 0x3FFF) + 3000;
    g_music_state.queued_volume = 0;
    math_approach_target_with_braking((s32 *)&vars->fly_height, 400.0f - g_ship_second_phase_pos, 5.0f,
                  g_ship_approach_minutes_param * PAL_ACCEL(PER_SEC_SQ(1)), g_ship_fade_seconds_param * PAL_SPEED(PER_SEC(1)));
    vars->height_offset = 0;
    vars->mode = group;
    vars->engine_scale = 1.0f;
    vars->has_bounced = 0;
    hero_reset_position_and_direction_pal(&g_ship_second_phase_hero_rot, &g_ship_second_phase_hero_pos, 0x6F, 1);
    vec_copy(eye_pos, &g_hero.motion);
    eye_pos[2] = eye_pos[2] + 1.0f;
    qzero_nc(look_angles);
    camera_origin = &g_ship_second_phase_camera_origin;
    look_angles[2] = fast_arc_tan(g_hero.motion.pos[0] - g_ship_second_phase_camera_origin, g_hero.motion.pos[1] - g_ship_second_phase_camera_y);
    flat_dist = vec_distance_xy(eye_pos, camera_origin);
    look_angles[1] = fast_arc_tan(flat_dist, g_ship_second_phase_camera_z - eye_pos[2]);
    SetCamera5Pose(camera_origin, look_angles, 1, 0, 0);
    moby_build_matrix(moby);
    for (entry = g_instance_groups_l07[group];
         entry != 0 && ((s16)entry[-1] >= 0 || entry == g_instance_groups_l07[group]) &&
         (record = g_tie_table_l07 + ((*entry & 0x7FFF) << 5)) != 0;
         entry++) {
        record[0x1E] |= 4;
    }
    g_occlusion_mode_l07 = 0;
}
