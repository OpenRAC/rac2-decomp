#include "include_asm.h"

#include "common.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"

extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern int math_random_int_range(int, int);
extern int PlayMobySound(int, int, char *);
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern char *g_path_list[];
extern float path_l01_compute_segment_lengths(char *);
extern void FastMemSet(char *, int, int);
extern int actor_choose_path_goal(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void trigger_linked_object(char *);
extern void math_update_wrapped_angle_offset(char *, char *, char *, float, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);

/* Sets up the path follower the first time, then handles its hits and keeps its turning in step (PAL: 50 Hz timings). */
int follower_init_and_check_hits_pal(Moby *obj)
{
    NotakPathGunnerVars *state = obj->pvars;
    int hit, old_alert_state;
    if (obj->state == 0) {
        if ((g_moby_group_flags[obj->mission + (g_current_map_index << 4)] & 0x80) && state->unk_33C) return 1;
        *(s32 *)&state->shot_count = 0;
        obj->flags |= 0x800;
        state->sound = -1;
        state->reaction.behavior = 3;
        state->reaction.state = 7; state->reaction.small_anim = 5; state->reaction.big_anim = 6; state->reaction.death_anim = 6; state->reaction.tumble_anim = 6;
        state->reaction.speed = 0.120000005f;
        *(s32 *)&state->reaction.rise_speed = 0;
        state->reaction.gravity = 0.006f;
        state->reaction.fall_gravity = 0.012f;
        state->reaction.drag = 0.006f;
        state->reaction.radius = 2.5f; *(s32 *)&state->reaction.height = 0;
        state->reaction.bounce = .4f;
        state->reaction.small_top_time = 4; state->reaction.small_land_time = 8; state->reaction.big_top_time = 4; state->reaction.big_land_time = 8;
        state->reaction.death_top_time = 4; state->reaction.death_land_time = 8; state->reaction.unk_74 = 0; state->reaction.no_motion = 1;
        state->shot_speed = state->info.damage;
        state->info.weight = 3;
        *(s32 *)&state->info.aim_height = 0; state->start_behavior = 0; state->desired = 0;
        qzero(state->movement);
        qcopy(state->goal, g_path_list[state->current_path] + 0x10);
        moby_set_state((char *)obj, 1, 0);
        if (obj->next_seq != 1) anim_start_blended_pal((char *)obj, 1, 0, 0);
        obj->update_dist = 0x80; obj->draw_dist = 0x80;
        path_l01_compute_segment_lengths(g_path_list[state->current_path]);
        path_l01_compute_segment_lengths(g_path_list[state->path]);
        FastMemSet(&state->joint1_turn, 0, 0x80);
    }
    state->start_behavior = actor_choose_path_goal((char *)obj);
    obj->scale = obj->pclass->scale;
    old_alert_state = obj->behavior;
    hit = moby_apply_damage_to_object_pal((char *)obj, &state->reaction.fade.timer, 0);
    if (hit) {
        trigger_linked_object((char *)obj);
        if (hit < 4) PlayMobySound(2, 0, (char *)obj);
        if (old_alert_state == 1) state->attack_delay = ((s32)(math_random_int_range(300, 360)) * 5 + 2) / 6;
        if ((unsigned int)(hit - 4) < 2) moby_set_state((char *)obj, 8, -1);
    }
    if (state->reaction.flags & 3) obj->collision = 0;
    math_update_wrapped_angle_offset((char *)obj, (char *)state + 0x280, (char *)state + 0x284, .3f, 0.027925273f, -1);
    moby_scale_owner_words_by_angles((char *)obj, (char *)state + 0x288, (char *)state + 0x28C, .1047197655f, 0.0062831864f, 0.007330384f);
    return 0;
}
