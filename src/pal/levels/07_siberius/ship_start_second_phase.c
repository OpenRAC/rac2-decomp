#include "include_asm.h"

#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
extern void moby_set_state(u8 *a, s32 b, s32 c);
extern f32 g_ship_second_phase_pos __attribute__((sda));
extern f32 g_ship_second_phase_hero_pos __attribute__((sda));
extern f32 g_ship_second_phase_hero_rot __attribute__((sda));
extern f32 g_ship_second_phase_camera_origin __attribute__((sda));
extern f32 g_ship_second_phase_camera_y;
extern f32 g_ship_second_phase_camera_z;
extern f32 g_ship_fade_seconds_param __attribute__((sda));
extern f32 g_ship_approach_minutes_param __attribute__((sda));
extern u16 **g_group_l07_id_lists;
extern u8 *g_joint_record_table;
extern s32 g_ship_phase_state;
extern MusicStreamState g_music_state;
extern void func_002A0F48(u8 *a);
extern void math_approach_target_with_braking(void *a, f32 b, f32 c, f32 d, f32 e);
extern void hero_reset_position_and_direction_pal(void *obj, void *pos, s32 a2, s32 a3);
extern f32 fast_arc_tan(f32 a, f32 b);
extern f32 vec_distance_xy(void *a, void *b);
extern void SetCamera5Pose(void *a, void *b, s32 c, s32 d, s32 e);
extern void moby_build_matrix(u8 *a);

/* Starts the second phase of the object: its two position vectors, the shared timer record, the
   effect call and the camera-facing vector, then raises bit 2 of every record of the group. */
void ship_start_second_phase_pal(Moby *moby, s32 group)
{
    f32 camera_rotation[4];
    f32 hero_pos[4];
    SiberiusShipVars *vars;
    u16 *id_ptr;
    u8 *record;
    f32 distance;
    f32 *origin;

    moby_set_state(moby, 5, -1);
    qcopy(moby->position, &g_ship_second_phase_pos);
    qcopy(moby->rot, &g_ship_second_phase_hero_pos);
    moby->flags &= ~MOBY_NO_UPDATE;
    func_002A0F48(moby);
    vars = moby->pvars;
    g_music_state.queued_secondary_track = (*(s32 *)((u8 *)vars + 0xD4) & 0x3FFF) + 3000;
    g_music_state.queued_volume = 0;
    math_approach_target_with_braking((s32 *)&vars->unk_11C, 400.0f - g_ship_second_phase_pos, 5.0f,
                  g_ship_approach_minutes_param * 0.00040000002f, g_ship_fade_seconds_param * 0.020000001f);
    *(s32 *)((u8 *)vars + 0x16B0) = 0;
    vars->mode = group;
    *(f32 *)((u8 *)vars + 0x16B8) = 1.0f;
    *(s32 *)((u8 *)vars + 0x16BC) = 0;
    hero_reset_position_and_direction_pal(&g_ship_second_phase_hero_rot, &g_ship_second_phase_hero_pos, 0x6F, 1);
    *(VecQuad *)hero_pos = *(VecQuad *)&g_hero.motion;
    hero_pos[2] = hero_pos[2] + 1.0f;
    qzero_nc(camera_rotation);
    origin = &g_ship_second_phase_camera_origin;
    camera_rotation[2] = fast_arc_tan(g_hero.motion.pos[0] - g_ship_second_phase_camera_origin, g_hero.motion.pos[1] - g_ship_second_phase_camera_y);
    distance = vec_distance_xy(hero_pos, origin);
    camera_rotation[1] = fast_arc_tan(distance, g_ship_second_phase_camera_z - hero_pos[2]);
    SetCamera5Pose(origin, camera_rotation, 1, 0, 0);
    moby_build_matrix(moby);
    for (id_ptr = g_group_l07_id_lists[group];
         id_ptr != 0 && ((s16)id_ptr[-1] >= 0 || id_ptr == g_group_l07_id_lists[group]) &&
         (record = g_joint_record_table + ((*id_ptr & 0x7FFF) << 5)) != 0;
         id_ptr++) {
        record[0x1E] |= 4;
    }
    g_ship_phase_state = 0;
}
