#include "names.h"
#include "structs/moby.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"
/* race_update_player_progress_pal, the PAL copy of race_update_player_progress: the same C, where rename race_sort_racers_by_finish_time becomes race_sort_racers_by_finish_time_pal. */
#include "common.h"
#include "structs/path.h"
#include "enums/level.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/save.h"
#include "globals/race_challenge_entry.h"
#include "enums/skill_point.h"

extern int FindNearestRoutePointIndex(struct Moby *moby, void *path, int clamp);
extern int race_get_course_win_count(int);
extern void racer_release_sound_handles(void *, void *);
extern void script_queue_keyed_request(int request_key, int request_value);

extern int g_current_lap MACRO_ADDR;
extern int g_race_time_ticks MACRO_ADDR;
extern int g_race_state_flags[] MACRO_ADDR;
extern int g_race_bike_mode __attribute__((sda));
extern int g_race_progress_counter __attribute__((sda));
extern int g_race_banner_timer __attribute__((sda));
extern int g_race_saved_progress_counter __attribute__((sda));
extern int g_race_extra_ticks __attribute__((sda));
extern int g_current_race_index __attribute__((sda));
extern int g_race_hud_message_timer __attribute__((sda));
extern float g_race_checkpoint_duration __attribute__((sda));
extern int g_player_bolts MACRO_ADDR;
extern int g_current_map_index MACRO_ADDR;
extern u8 g_challenge_mode_count MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_race_best_times_primary[] __attribute__((sda));
extern RaceChallengeEntry g_race_challenge_table[];
extern LevelPath *g_paths_l04[];
extern Moby *g_moby_pool_start_l04;
extern void racer_find_respawn_area(void *);
extern float UpdateNearestRoutePoint(void *,void *,int *,int *,int,int);
extern void UpdateRacerRanks(void *,int);
extern void race_sort_racers_by_finish_time_pal(void *);
extern void race_increment_course_finish_count(int), race_increment_course_win_count(int);
extern int race_get_course_finish_count(int);

/* Updates the player race each frame: follows the route position, counts laps, handles the finish with prizes and records, and works out the rank and the nearest rival, which may get a boost (PAL). */
int race_update_player_progress_pal(Moby *object,HoverbikeRacerVars *state)
{
    float delta[4] __attribute__((aligned(16)));
    int oldPath, oldPoint, win_total, level, ticks, limit, done, empty, *bestTime;
    int *slot, i, rank;
    LevelPath *route;
    Moby *other;
    EnemyHoverbikeVars *vars, *loopVars;
    float my_distance, nearest_distance, otherTime, length, distance, start;
    racer_find_respawn_area(object);
    {
        float previous=state->race_distance;
        int lap=g_current_lap, mode=g_race_bike_mode;
        oldPath=state->course_path; oldPoint=state->course_point;
        state->last_race_distance=previous;
        state->race_distance=UpdateNearestRoutePoint(object,state,&state->course_path,&state->course_point,lap,mode);
    }
    if (state->race_distance<state->last_race_distance || (state->course_point>=451 && oldPoint<3))
        state->wrong_way_frames++;
    else state->wrong_way_frames=0;
    if (oldPath!=state->course_path) state->course_path_time=10;
    if (state->course_path_time>0) fast_dec_word_timer(&state->course_path_time);
    else UpdateRacerRanks(object,0);
    {
    g_race_progress_counter++;
    g_race_time_ticks++;
    if (IsPointInCuboid(object->position,state->checkpoint_area)) {
        if (state->wrong_way_frames>0) state->passed_checkpoint=0;
        else state->passed_checkpoint=1;
    }
    }
    if (IsPointInCuboid(object->position,state->finish_area) && state->passed_checkpoint) {
        if (g_current_lap<2) {
            g_current_lap++;
            g_race_banner_timer=150;
            PlayMobySound(13,0,object);
            g_race_saved_progress_counter=g_race_progress_counter;
            g_race_progress_counter=0;
            state->passed_checkpoint=0;
        } else {
            state->route=g_paths_l04[state->routes[0]];
            length=IntToFloat(FindNearestRoutePointIndex(object,state->route,0))*state->route->points[0].w;
            if (g_race_bike_mode) start=length+20.0f;
            else start=length+5.0f;
            state->route_distance=start;
            route=state->route;
            anim_sample_key_track(start,route->points[0].w,route,&state->route_key,&state->route_fraction,state->route_point);
            state->side_offset_time=-1000; state->switch_timer=200; state->side_offset=0.0f;
            object->state=3;
            state->bomb_delay=50;
            g_race_extra_ticks=0;
            PlayMobySound(23,17,object);
            snd_stop_voice(state->sound);
            state->sound=PlayMobySound(20,4,object);
            snd_stop_voice(state->engine_voice);
            state->engine_voice=PlayMobySound(21,4,object);
            UpdateRacerRanks(object,1);
            race_sort_racers_by_finish_time_pal(object);
            racer_release_sound_handles(object,state);
            if (state->place!=1) {
                int difficulty=g_current_race_index;
                state->loss_count++;
                race_increment_course_finish_count(difficulty);
                script_queue_keyed_request(state->loss_request_key,-1);
            } else {
                script_queue_keyed_request(state->win_request_key,-1);
                {
                int difficulty=g_current_race_index;
                state->win_count++;
                race_increment_course_win_count(difficulty);
                }
                win_total=race_get_course_win_count(g_current_race_index);
                if (win_total>3) win_total=3;
                if (win_total>0) {
                    int scale=10;
                    int reward=g_race_challenge_table[g_current_race_index].rewards[win_total-1];
                    int multiplier=g_challenge_mode_count;
                    int money=g_player_bolts;
                    int total;
                    if (multiplier) total=reward*scale+money;
                    else total=money+reward;
                    g_player_bolts=total;
                }
            }
            if (state->place!=-1) {
                int offset=g_current_race_index*4;
                offset=g_current_map_index==LEVEL_BARLOW?offset:offset+20;
                bestTime=(int *)((u8 *)g_race_best_times_primary+offset);
                if (g_race_time_ticks<*bestTime || !*bestTime) *bestTime=g_race_time_ticks;
            }
                g_race_state_flags[5]=1;
                snd_PauseAllSoundsInGroup(93); snd_Pump();
                level=g_current_map_index;
                limit=level==4?6500:7350;
                ticks=g_race_time_ticks;
                done=0;
                if (ticks>0) {
                    ticks/=5;
                    if (limit/5>=ticks) {
                    if (level==4) {
                        if (!g_skill_points[SKILL_POINT_SPEED_DEMON]) {g_skill_points[SKILL_POINT_SPEED_DEMON]=1;g_race_hud_message_timer=250;done=1;}
                    } else if (level==11) {
                        if (!g_skill_points[SKILL_POINT_HOW_FAST_WAS_THAT]) {g_skill_points[SKILL_POINT_HOW_FAST_WAS_THAT]=1;g_race_hud_message_timer=250;done=1;}
                    }
                    }
                }
                if (done || g_current_map_index==LEVEL_BARLOW ||
                    (g_current_map_index==LEVEL_JOBA && (g_current_race_index!=0 || race_get_course_win_count(0)>=2)))
                    MemcardSave(0,-1);
            return 1;
        }
    }
    my_distance=state->race_distance;
    state->place=1;
    nearest_distance=999.0f;
    state->nearest_racer=0;
    if (my_distance>700.0f && !state->passed_checkpoint) my_distance-=g_race_checkpoint_duration;
    empty=-1;
    slot=state->racers;
    for (i=20;i>=0;i--,slot++) {
        if (*slot==empty) continue;
        other=g_moby_pool_start_l04+*slot;
        if ((unsigned)(other->state-2)>=2) continue;
        loopVars=other->pvars;
        otherTime=loopVars->race_distance;
        if (otherTime>700.0f && !loopVars->passed_checkpoint) otherTime-=g_race_checkpoint_duration;
        if (!loopVars->finish_time) {
            int otherLap=loopVars->lap, playerLap=g_current_lap;
            if (playerLap>=otherLap) {
                if (!(my_distance<=otherTime) || otherLap!=playerLap) goto skipRank;
            }
        }
        state->place++;
skipRank:
        loopVars->is_nearest=0;
        FastVecSub(delta,object->position,other->position);
        distance=vector_length_sq(delta);
        if (distance<nearest_distance) {state->nearest_racer=other;nearest_distance=distance;}
    }
    if (state->nearest_racer) {
        vars=state->nearest_racer->pvars;
        vars->is_nearest=1;
        if (nearest_distance<10.0f) {
            rank=(int)((4-g_current_race_index)*3.75f)+2+(int)(race_get_course_finish_count(g_current_race_index)*0.3f);
            if (g_race_time_ticks>=51 && vars->fight_state<4 && vars->fight_frames<=0 &&
                !state->rival && state->nearest_racer->state==2 && state->course_path==vars->course_path &&
                (g_current_lap<=vars->lap || state->boost_speed<=0.0f) && !math_random_int_below(rank-1)) {
                int delay;
                rank=(g_current_race_index+1)*120;
                delay=math_random_int_range(120,360)+360;
                vars->ram_count=0; vars->fight_frames=rank+delay;
                vars->side_distance=1.0f; vars->side_distance_goal=1.0f; vars->side_distance_velocity=0.0f;
                vars->fight_state=0;
                state->turn_scale=1.0f;state->rival=state->nearest_racer;
            } else if (vars->fight_frames<=0) {
                if (nearest_distance<10.0f) vars->fight_state=4;
                else vars->fight_state=0;
            }
        }
    }
    if (state->last_nearest_racer!=state->nearest_racer) {state->last_nearest_racer=state->nearest_racer;state->look_time=0;}
    return 0;
}
