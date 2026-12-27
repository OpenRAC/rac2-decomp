#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* projectile_spawn_with_target_pal and projectile_spawn_l05_pal, the PAL copies of projectile_spawn_with_target and projectile_spawn_l05:
 * the same C at 50 Hz, where 1/60 becomes 0.02 and the frame count at 0x28 is scaled by 5/6. */
#include "moby_classes.h"
#include "pvars/projectile4482.h"
#include "pvars/trailing_projectile.h"
#include "structs/moby.h"

extern float g_projectile_frame_time_normal_l05 __attribute__((sda));
extern float g_projectile_frame_time_alt_l05 __attribute__((sda));
extern int g_projectile_spawn_var_l05 __attribute__((sda));
extern float g_projectile_travel_time_normal_l05 __attribute__((sda));
extern float g_projectile_travel_time_alt_l05 __attribute__((sda));
extern float g_projectile_frame_time_normal __attribute__((sda));
extern float g_projectile_frame_time_alt __attribute__((sda));
extern int g_projectile_spawn_var __attribute__((sda));
extern float g_projectile_travel_time_normal __attribute__((sda));
extern float g_projectile_travel_time_alt __attribute__((sda));

/* Spawns a ship shot (class 0x1182) at pos heading along vec, with its flight time and speed taken from the upgrade flag (PAL: 50 Hz). */
char *projectile_spawn_with_target_pal(char *pos, char *vec, int a2, Moby *owner, int flag, int value_2c)
{
    Moby *projectile = CreateMoby(MOBY_CLASS_PROJECTILE_4);

    if (projectile != 0) {
        Projectile4482Vars *vars = projectile->pvars;
        float travel_frames;
        float frame_time;
        int count;
        int spawn_delay;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0x1FF;
        projectile->in_view = 1;
        projectile->state = 1;
        vars->is_large = flag;
        frame_time = (flag ? g_projectile_frame_time_alt : g_projectile_frame_time_normal) * 0.020000001f;
        travel_frames = (flag ? g_projectile_travel_time_alt : g_projectile_travel_time_normal) / frame_time;
        count = FloatToInt(travel_frames);
        spawn_delay = g_projectile_spawn_var;
        vars->frames_left = count;
        vars->unk_10 = a2;
        vars->target = owner;
        vars->unk_14 = 0;
        vars->step = 1.0f / travel_frames;
        vars->spawn_delay = PAL_FRAMES(spawn_delay);
        vars->has_trail = value_2c;
        projectile->flags = projectile->flags | MOBY_OWN_MATRIX;
        qcopy(projectile->position, pos);
        vec_scale_to_length(vars, vec, frame_time);
        vec_scale_to_length(projectile->rot_rows, vars, 1.0f);
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, owner->rot_rows[2]);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], 1.0f);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
    }
    return projectile;
}

/* Spawns a level 5 ship projectile (class 0x1191) at pos heading along vec, the same set-up as the other shot spawner (PAL: 50 Hz). */
char *projectile_spawn_l05_pal(char *pos, char *vec, int a2, Moby *owner, int flag)
{
    Moby *projectile = CreateMoby(MOBY_CLASS_TRAILING_PROJECTILE);

    if (projectile != 0) {
        TrailingProjectileVars *vars = projectile->pvars;
        float one;
        float travel_frames;
        float frame_time;
        int count;
        int spawn_delay;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0x1FF;
        projectile->in_view = 1;
        projectile->state = 1;
        vars->unk_24 = flag;
        frame_time = (flag ? g_projectile_frame_time_alt_l05 : g_projectile_frame_time_normal_l05) * 0.020000001f;
        travel_frames = (flag ? g_projectile_travel_time_alt_l05 : g_projectile_travel_time_normal_l05) / frame_time;
        one = 1.0f;
        count = FloatToInt(travel_frames);
        spawn_delay = g_projectile_spawn_var_l05;
        vars->frames_left = count;
        vars->unk_10 = a2;
        vars->target = owner;
        vars->unk_14 = 0;
        vars->step = one / travel_frames;
        vars->spawn_delay = PAL_FRAMES(spawn_delay);
        projectile->flags = projectile->flags | MOBY_OWN_MATRIX;
        qcopy(projectile->position, pos);
        vec_scale_to_length(vars, vec, frame_time);
        vec_scale_to_length(projectile->rot_rows, vars, one);
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, owner->rot_rows[2]);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], one);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
    }
    return projectile;
}
