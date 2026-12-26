#include "common.h"
#include "pvars/projectile4482.h"
#include "pvars/trailing_projectile.h"
#include "structs/moby.h"

extern int FloatToInt(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float g_projectile_l05_frame_time_normal __attribute__((sda));
extern float g_projectile_l05_frame_time_alt __attribute__((sda));
extern int g_projectile_l05_spawn_var __attribute__((sda));
extern float g_projectile_l05_travel_time_normal __attribute__((sda));
extern float g_projectile_l05_travel_time_alt __attribute__((sda));
extern float g_projectile_frame_time_normal __attribute__((sda));
extern float g_projectile_frame_time_alt __attribute__((sda));
extern int g_projectile_spawn_var __attribute__((sda));
extern float g_projectile_travel_time_normal __attribute__((sda));
extern float g_projectile_travel_time_alt __attribute__((sda));

/* Creates a moving projectile object that travels from a position along a direction, with a lifetime counted in frames. */
char *projectile_spawn_with_target(char *pos, char *vec, int a2, Moby *target, int flag, int extra_param)
{
    Moby *projectile = CreateMoby(0x1182);

    if (projectile != 0) {
        Projectile4482Vars *vars = projectile->pvars;
        float one;
        float travel_frames;
        float frame_time;
        int count;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0x1FF;
        projectile->in_view = 1;
        projectile->state = 1;
        vars->is_large = flag;
        frame_time = (flag ? g_projectile_frame_time_alt : g_projectile_frame_time_normal) * (1.0f / 60.0f);
        travel_frames = (flag ? g_projectile_travel_time_alt : g_projectile_travel_time_normal) / frame_time;
        one = 1.0f;
        count = FloatToInt(travel_frames);
        vars->spawn_delay = g_projectile_spawn_var;
        vars->frames_left = count;
        vars->unk_10 = a2;
        vars->has_trail = extra_param;
        vars->target = target;
        vars->unk_14 = 0;
        vars->step = one / travel_frames;
        projectile->flags = projectile->flags | MOBY_OWN_MATRIX;
        qcopy(projectile->position, pos);
        vec_scale_to_length(vars, vec, frame_time);
        vec_scale_to_length(projectile->rot_rows, vars, one);
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, target->rot_rows[2]);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], one);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
    }
    return projectile;
}

/* Creates a second kind of moving projectile object, like the one above but without the extra value. */
char *projectile_l05_spawn(char *pos, char *vec, int a2, Moby *target, int flag)
{
    Moby *projectile = CreateMoby(0x1191);

    if (projectile != 0) {
        TrailingProjectileVars *vars = projectile->pvars;
        float one;
        float travel_frames;
        float frame_time;
        int count;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0x1FF;
        projectile->in_view = 1;
        projectile->state = 1;
        vars->unk_24 = flag;
        frame_time = (flag ? g_projectile_l05_frame_time_alt : g_projectile_l05_frame_time_normal) * (1.0f / 60.0f);
        travel_frames = (flag ? g_projectile_l05_travel_time_alt : g_projectile_l05_travel_time_normal) / frame_time;
        one = 1.0f;
        count = FloatToInt(travel_frames);
        vars->spawn_delay = g_projectile_l05_spawn_var;
        vars->frames_left = count;
        vars->unk_10 = a2;
        vars->target = target;
        vars->unk_14 = 0;
        vars->step = one / travel_frames;
        projectile->flags = projectile->flags | MOBY_OWN_MATRIX;
        qcopy(projectile->position, pos);
        vec_scale_to_length(vars, vec, frame_time);
        vec_scale_to_length(projectile->rot_rows, vars, one);
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, target->rot_rows[2]);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], one);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
    }
    return projectile;
}
