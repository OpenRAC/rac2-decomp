#include "common.h"
#include "enums/item_id.h"
typedef struct {
    u8 pad000[0x11C];
    float routeDistance;
    int path;
    u8 pad124[0x15C-0x124];
    int checkpointArmed;
    int lap;
    int pad164;
    int nearestPlayer;
    u8 pad16C[0x1A0-0x16C];
    int finished;
    u8 pad1A4[0x1BC-0x1A4];
    int steeringTimer;
    int boostTimer;
    u8 pad1C4[0x1E4-0x1C4];
    float boostAmount;
    float boostScale;
    float boostPhase;
    int boostRequests;
} RaceRivalState;

typedef struct {
    u8 pad00[0x1C];
    float length;
} RaceRoute;
typedef struct RaceObject {
    u8 pad00[0x10];
    int position[4];
    u8 state;
    u8 pad21[0x68-0x21];
    RaceRivalState *vars;
    u8 pad6C[0x100-0x6C];
} RaceObject;
typedef struct {
    u8 pad000[0x190-0x0];
    int finish_line;
    int checkpoint_line;
    u8 pad198[0x1E4-0x198];
    int racer_slots[21];
    u8 pad238[0x27C-0x238];
    float speed;
    u8 pad280[0x310-0x280];
    float routeDistance;
    int path;
    int path_point;
    int checkpointArmed;
    int rank;
    u8 pad324[0x330-0x324];
    int x330;
    int x334;
    u8 pad338[0x340-0x338];
    int loss_count;
    int win_count;
    u8 pad348[0x398-0x348];
    int x398;
    u8 pad39C[0x3A4-0x39C];
    int wrong_way_count;
    int path_change_timer;
    RaceObject *tracked_racer;
    RaceObject *nearest_racer;
    int tracked_time;
    float prev_route_distance;
    u8 pad3BC[0x48C-0x3BC];
    int x48C;
    u8 pad490[0x4C4-0x490];
    RaceObject *boost_target;
    u8 pad4C8[0x63C-0x4C8];
    float x63C;
    u8 pad640[0x654-0x640];
    int route_point;
    int x658;
    int route_timer;
    u8 pad660[0x6A0-0x660];
    int x6A0;
    u8 pad6A4[0x6D0-0x6A4];
    RaceRoute *route;
    int x6D4;
    float route_speed;
    u8 pad6DC[0x6E0-0x6DC];
    int home_route;
    u8 pad6E4[0x710-0x6E4];
    int switch_timer;
    u8 pad714[0x75C-0x714];
    int x75C;
} RaceState;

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
extern u8 g_extras_unlocked_flag MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_race_best_times_primary[] __attribute__((sda));
typedef struct {
    int reserved[2];
    int reward[3];
    u8 pad14[0x40-0x14];
} RaceReward;
extern RaceReward g_race_challenge_table[];
extern RaceRoute *g_route_path_table[];
extern RaceObject *g_moby_l04_pool;
extern void racer_find_zone_slot(void *);
extern float UpdateNearestRoutePoint(void *,void *,int *,int *,int,int);
extern void UpdateRacerRanks(void *,int);
extern int fast_dec_word_timer(int *);
extern int IsPointInCuboid(void *,int);
extern int PlayMobySound(int,int,void *);
extern void snd_stop_voice(int);
extern int FindNearestRoutePointIndex(void *,void *,int);
extern float IntToFloat(int);
extern void anim_sample_key_track(float,float,void *,void *,void *,void *);
extern void race_sort_racers_by_finish_time(void *);
extern void racer_release_sound_handles(void *,void *);
extern void race_increment_course_finish_count(int), race_increment_course_win_count(int);
extern int race_get_course_win_count(int), race_get_course_finish_count(int);
extern void script_queue_keyed_request(int,int);
extern void snd_PauseAllSoundsInGroup(int);
extern int snd_Pump(void);
extern int MemcardSave(int,int);
extern void FastVecSub(void *,void *,void *);
extern float func_L00_002EE290(void *);
extern int math_random_int_below(int),math_random_int_range(int,int);

/* Updates the player race each frame: follows the route position, counts laps, handles the finish with prizes and records, and works out the rank and the nearest rival, which may get a boost. */
int race_update_player_progress(RaceObject *object,RaceState *state)
{
    float delta[4] __attribute__((aligned(16)));
    int oldPath, oldPoint, win_total, level, ticks, limit, done, empty, *bestTime;
    int *slot, i, rank;
    RaceRoute *route;
    RaceObject *other;
    RaceRivalState *vars, *loopVars;
    float my_distance, nearest_distance, otherTime, length, distance, start;
    racer_find_zone_slot(object);
    {
        float previous=state->routeDistance;
        int lap=g_current_lap, mode=g_race_bike_mode;
        oldPath=state->path; oldPoint=state->path_point;
        state->prev_route_distance=previous;
        state->routeDistance=UpdateNearestRoutePoint(object,state,&state->path,&state->path_point,lap,mode);
    }
    if (state->routeDistance<state->prev_route_distance || (state->path_point>=451 && oldPoint<3))
        state->wrong_way_count++;
    else state->wrong_way_count=0;
    if (oldPath!=state->path) state->path_change_timer=10;
    if (state->path_change_timer>0) fast_dec_word_timer(&state->path_change_timer);
    else UpdateRacerRanks(object,0);
    {
    g_race_progress_counter++;
    g_race_time_ticks++;
    if (IsPointInCuboid(object->position,state->checkpoint_line)) {
        if (state->wrong_way_count>0) state->checkpointArmed=0;
        else state->checkpointArmed=1;
    }
    }
    if (IsPointInCuboid(object->position,state->finish_line) && state->checkpointArmed) {
        if (g_current_lap<2) {
            g_current_lap++;
            g_race_banner_timer=180;
            PlayMobySound(13,0,object);
            g_race_saved_progress_counter=g_race_progress_counter;
            g_race_progress_counter=0;
            state->checkpointArmed=0;
        } else {
            state->route=g_route_path_table[state->home_route];
            length=IntToFloat(FindNearestRoutePointIndex(object,state->route,0))*state->route->length;
            if (g_race_bike_mode) start=length+20.0f;
            else start=length+5.0f;
            state->route_speed=start;
            route=state->route;
            anim_sample_key_track(start,route->length,route,&state->route_point,&state->x6D4,&state->x6A0);
            state->route_timer=-1000; state->switch_timer=240; state->x658=0;
            object->state=3;
            state->x398=60;
            g_race_extra_ticks=0;
            PlayMobySound(23,17,object);
            snd_stop_voice(state->x330);
            state->x330=PlayMobySound(20,4,object);
            snd_stop_voice(state->x334);
            state->x334=PlayMobySound(21,4,object);
            UpdateRacerRanks(object,1);
            race_sort_racers_by_finish_time(object);
            racer_release_sound_handles(object,state);
            if (state->rank!=1) {
                int difficulty=g_current_race_index;
                state->loss_count++;
                race_increment_course_finish_count(difficulty);
                script_queue_keyed_request(state->x48C,-1);
            } else {
                script_queue_keyed_request(state->x75C,-1);
                {
                int difficulty=g_current_race_index;
                state->win_count++;
                race_increment_course_win_count(difficulty);
                }
                win_total=race_get_course_win_count(g_current_race_index);
                if (win_total>3) win_total=3;
                if (win_total>0) {
                    int scale=10;
                    int reward=g_race_challenge_table[g_current_race_index].reward[win_total-1];
                    int multiplier=g_extras_unlocked_flag;
                    int money=g_player_bolts;
                    int total;
                    if (multiplier) total=reward*scale+money;
                    else total=money+reward;
                    g_player_bolts=total;
                }
            }
            if (state->rank!=-1) {
                int offset=g_current_race_index*4;
                offset=g_current_map_index==4?offset:offset+20;
                bestTime=(int *)((u8 *)g_race_best_times_primary+offset);
                if (g_race_time_ticks<*bestTime || !*bestTime) *bestTime=g_race_time_ticks;
            }
                g_race_state_flags[5]=1;
                snd_PauseAllSoundsInGroup(93); snd_Pump();
                level=g_current_map_index;
                limit=level==4?7800:8820;
                ticks=g_race_time_ticks;
                done=0;
                if (ticks>0) {
                    ticks/=6;
                    if (limit/6>=ticks) {
                    if (level==4) {
                        if (!g_item_enabled_flags[ITEM_HELI_PACK]) {g_item_enabled_flags[ITEM_HELI_PACK]=1;g_race_hud_message_timer=300;done=1;}
                    } else if (level==11) {
                        if (!g_item_enabled_flags[ITEM_THRUSTER_PACK]) {g_item_enabled_flags[ITEM_THRUSTER_PACK]=1;g_race_hud_message_timer=300;done=1;}
                    }
                    }
                }
                if (done || g_current_map_index==4 ||
                    (g_current_map_index==11 && (g_current_race_index!=0 || race_get_course_win_count(0)>=2)))
                    MemcardSave(0,-1);
            return 1;
        }
    }
    my_distance=state->routeDistance;
    state->rank=1;
    nearest_distance=999.0f;
    state->nearest_racer=0;
    if (my_distance>700.0f && !state->checkpointArmed) my_distance-=g_race_checkpoint_duration;
    empty=-1;
    slot=state->racer_slots;
    for (i=20;i>=0;i--,slot++) {
        if (*slot==empty) continue;
        other=g_moby_l04_pool+*slot;
        if ((unsigned)(other->state-2)>=2) continue;
        loopVars=other->vars;
        otherTime=loopVars->routeDistance;
        if (otherTime>700.0f && !loopVars->checkpointArmed) otherTime-=g_race_checkpoint_duration;
        if (!loopVars->finished) {
            int otherLap=loopVars->lap, playerLap=g_current_lap;
            if (playerLap>=otherLap) {
                if (!(my_distance<=otherTime)) goto skipRank;
                if (otherLap!=playerLap) goto skipRank;
            }
        }
        state->rank++;
skipRank:
        loopVars->nearestPlayer=0;
        FastVecSub(delta,object->position,other->position);
        distance=func_L00_002EE290(delta);
        if (distance<nearest_distance) {state->nearest_racer=other;nearest_distance=distance;}
    }
    if (state->nearest_racer) {
        vars=state->nearest_racer->vars;
        vars->nearestPlayer=1;
        if (nearest_distance<10.0f) {
            rank=(int)((4-g_current_race_index)*3.75f)+2+(int)(race_get_course_finish_count(g_current_race_index)*0.3f);
            if (g_race_time_ticks>=61 && vars->boostRequests<4 && vars->boostTimer<=0 &&
                !state->boost_target && state->nearest_racer->state==2 && state->path==vars->path &&
                (g_current_lap<=vars->lap || state->speed<=0.0f) && !math_random_int_below(rank-1)) {
                int delay;
                rank=(g_current_race_index+1)*120;
                delay=math_random_int_range(120,360)+360;
                vars->steeringTimer=0; vars->boostTimer=rank+delay;
                vars->boostAmount=1.0f; vars->boostScale=1.0f; vars->boostPhase=0.0f;
                vars->boostRequests=0;
                state->x63C=1.0f;state->boost_target=state->nearest_racer;
            } else if (vars->boostTimer<=0) {
                if (nearest_distance<10.0f) vars->boostRequests=4;
                else vars->boostRequests=0;
            }
        }
    }
    if (state->tracked_racer!=state->nearest_racer) {state->tracked_racer=state->nearest_racer;state->tracked_time=0;}
    return 0;
}
