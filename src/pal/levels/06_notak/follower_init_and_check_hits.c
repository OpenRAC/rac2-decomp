#include "common.h"
#include "missions.h"
#include "structs/path.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/math.h"

#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(char *, int, int, int);
extern int g_current_map_index;
extern unsigned char g_saved_mission_flags[];
extern LevelPath *g_paths_l06[];
extern int actor_choose_path_goal(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void trigger_linked_object(char *);

/* Sets up the path follower the first time, then handles its hits and keeps its turning in step (PAL: 50 Hz timings). */
int follower_init_and_check_hits_pal(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    int hit_result, old_mode;
    if (moby->state == 0) {
        if (MISSION_IS_DONE(moby->mission) && vars->unk_33C) return 1;
        vars->shot_count = 0;
        moby->flags |= 0x800;
        vars->sound = -1;
        vars->reaction.behavior = 3;
        vars->reaction.state = 7; vars->reaction.small_anim = 5; vars->reaction.big_anim = 6; vars->reaction.death_anim = 6; vars->reaction.tumble_anim = 6;
        vars->reaction.speed = 0.120000005f;
        vars->reaction.rise_speed = 0;
        vars->reaction.gravity = 0.006f;
        vars->reaction.fall_gravity = 0.012f;
        vars->reaction.drag = 0.006f;
        vars->reaction.radius = 2.5f; vars->reaction.height = 0;
        vars->reaction.bounce = .4f;
        vars->reaction.small_top_time = 4; vars->reaction.small_land_time = 8; vars->reaction.big_top_time = 4; vars->reaction.big_land_time = 8;
        vars->reaction.death_top_time = 4; vars->reaction.death_land_time = 8; vars->reaction.unk_74 = 0; vars->reaction.no_motion = 1;
        vars->shot_speed = vars->info.damage;
        vars->info.weight = 3;
        vars->info.aim_height = 0; vars->start_behavior = 0; vars->desired = 0;
        qzero(vars->movement);
        qcopy(vars->goal, g_paths_l06[vars->current_path]->points);
        moby_set_state(moby, 1, 0);
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 0);
        moby->update_dist = 0x80; moby->draw_dist = 0x80;
        path_compute_segment_lengths_l01(g_paths_l06[vars->current_path]);
        path_compute_segment_lengths_l01(g_paths_l06[vars->path]);
        FastMemSet(&vars->joint1_turn, 0, 0x80);
    }
    vars->start_behavior = actor_choose_path_goal(moby);
    moby->scale = moby->pclass->scale;
    old_mode = moby->behavior;
    hit_result = moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0);
    if (hit_result) {
        trigger_linked_object(moby);
        if (hit_result < 4) PlayMobySound(2, 0, moby);
        if (old_mode == 1) vars->attack_delay = PAL_FRAMES(math_random_int_range(300, 360));
        if ((unsigned int)(hit_result - 4) < 2) moby_set_state(moby, PATH_GUNNER_EXPLODES, -1);
    }
    if (vars->reaction.flags & 3) moby->collision = 0;
    moby_bob(moby, (char *)vars + 0x280, (char *)vars + 0x284, .3f, 0.027925273f, -1);
    moby_wobble(moby, (char *)vars + 0x288, (char *)vars + 0x28C, .1047197655f, 0.0062831864f, 0.007330384f);
    return 0;
}
