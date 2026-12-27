#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/player_stats.h"
#include "pal_frames.h"

extern int g_current_map_index __attribute__((sda));
extern unsigned char g_mission_flags[] __attribute__((section(".sdata")));
extern char g_bolt_pickup_limit_marker[];
extern int g_bolt_pickup_enabled;
extern PlayerStats g_player_stats __attribute__((section(".sdata")));
extern int g_level_idle_frame_counts[], g_level_bolt_scores[];
extern LevelPath *g_paths[];
extern char g_str_bolt_pickup_message_a[], g_str_bolt_pickup_message_b[], g_str_bolt_pickup_message_c[], g_str_bolt_pickup_message_d[];
extern void STUB_printf(char *, ...);
extern double __extendsfdf2(float);
extern void *moby_spawn_bolt_pickup_pal(void *, void *, void *, int, int, int);

/* Splits a bolt value into bolt pickups (1, 5, 20, 50, 100, 500, 1000) and throws them out of the object, scaling the value by how fast the level is played (PAL). */
void moby_spawn_bolt_pickups_pal(Moby *object, int low, int high, int flags, int surface, int maximum, float height)
{
    float offset[4], position[4], velocity[4], half[4], end[4], hit[4], correction[4];
    float root_high, root_low;
    int ones, fives, twenties, fifties, hundreds, fivehundreds, thousands;
    int value, remaining, enabled, q;
    float angle, x, y, duration;
    vec_clear_128(offset);
    ones=0; fives=0; twenties=0; fifties=0; hundreds=0; fivehundreds=0; thousands=0;
    if (!(flags & 32) && (unsigned char)(s8)object->mission != MISSION_NONE &&
        (unsigned int)((u16)object->oclass-500) >= 41)
        {
            unsigned int index=(unsigned char)(s8)object->mission;
            unsigned char *table = g_mission_flags;
            g_bolt_pickup_enabled = table[index] >> 7;
        }
    {
        int allowed = ((flags >> 5)^1)&1;
        enabled=0;
        if (g_bolt_pickup_enabled) enabled=allowed;
    }
    if (!flags || (!low && !high)) return;
    if (low <= 0) low=1;
    value=math_random_int_below(high-low+1)+low;
    if (g_player_stats.challenge_mode_count || g_player_stats.has_double_bolts) value*=2;
    if (value<500 && enabled && g_level_idle_frame_counts[g_current_map_index]) {
        int rate=g_level_bolt_scores[g_current_map_index]*PAL_FRAMES(3600)/g_level_idle_frame_counts[g_current_map_index];
        if (g_player_stats.challenge_mode_count || g_player_stats.has_double_bolts) rate/=2;
        #define limit ((int)g_bolt_pickup_limit_marker)
        if (rate<limit/2) {
            if (rate<=limit*3/10) {
                STUB_printf(g_str_bolt_pickup_message_a);
                value*=5;
            } else {
                STUB_printf(g_str_bolt_pickup_message_b,(limit*19/30-rate)/(limit/15));
                value=value*(limit*19/30-rate)/(limit/15);
            }
            if (g_player_stats.has_double_bolts) {
                if(value>limit*10/3) value=limit*10/3;
            } else if(value>limit*5/3) value=limit*5/3;
        } else if (limit<rate) {
            if (limit*7/6<rate) {
                STUB_printf(g_str_bolt_pickup_message_c,0x3fb99999a0000000L);
                value/=10;
            } else {
                STUB_printf(g_str_bolt_pickup_message_c,__extendsfdf2(IntToFloat((limit*6/5-rate)/(limit*4/15))));
                value=value*(limit*6/5-rate)/(limit*4/15);
            }
            if(value<=0) value=1;
        }
        #undef limit
    }
    /* With flag 8 at most `maximum` pickups are made and the rest is credited to the player
       directly. */
    remaining=value;
    if (flags & 8) {
        int count = maximum;
#define TAKE(n, denom) q = remaining / denom; n = q; if (n > count) n = count; \
        count -= n; remaining -= n * denom
#define TAKE_MIN(n, denom) { int t = count; q = remaining / denom; if (q <= count) t = q; n = t; } \
        count -= n; remaining -= n * denom
        TAKE(thousands, 1000);
        if (count > 0) { TAKE_MIN(fivehundreds, 500);
        if (count > 0) { TAKE_MIN(hundreds, 100);
        if (count > 0) { TAKE_MIN(fifties, 50);
        if (count > 0) { TAKE_MIN(twenties, 20);
        if (count > 0) { TAKE(fives, 5);
        if (count > 0) { ones = remaining; if (remaining > count) ones = count; }
        }}}}}
#undef TAKE
#undef TAKE_MIN
        if (g_player_stats.multiplier) remaining /= g_player_stats.multiplier;
        g_player_stats.missed_bolts += remaining;
    } else {
#define SPLIT(n, denom) if (remaining >= denom) { q = remaining / denom; n = q; remaining -= n * denom; }
        SPLIT(thousands, 1000); SPLIT(fivehundreds, 500); SPLIT(hundreds, 100);
        SPLIT(fifties, 50); SPLIT(twenties, 20); SPLIT(fives, 5);
#undef SPLIT
        ones = remaining;
        if (thousands < 0 || fivehundreds < 0 || hundreds < 0 || fifties < 0 || twenties < 0 || fives < 0 || ones < 0) {
            STUB_printf(g_str_bolt_pickup_message_d);
            thousands = thousands < 0 ? 0 : thousands; fivehundreds = fivehundreds < 0 ? 0 : fivehundreds;
            hundreds = hundreds < 0 ? 0 : hundreds; fifties = fifties < 0 ? 0 : fifties;
            twenties = twenties < 0 ? 0 : twenties; fives = fives < 0 ? 0 : fives;
            ones = ones < 0 ? 0 : ones;
        }
    }
    while(ones||fives||twenties||fifties||hundreds||fivehundreds||thousands){
        FastVecScale(position,object,0.0009765625f);
        angle=math_random_angle();
        x=FastCos(angle)*PAL_SPEED(PER_SEC(1))*math_random_float_range(0,3);
        velocity[0]=x;
        y=FastSin(angle)*PAL_SPEED(PER_SEC(1))*math_random_float_range(0,3);
        velocity[1]=y;velocity[2]=0;
        velocity[2]=math_random_float_range(3.7f,6)*PAL_SPEED(PER_SEC(1));
        half[0]=velocity[0];half[1]=velocity[1];half[2]=0;
        vec_scale_to_length(half,half,0.5f);
        FastVecAdd(position,position,half);
        position[2]+=height;
        if(surface>=0){
            duration=120;
            if((float)math_solve_quadratic(&root_high,&root_low,-PAL_ACCEL(0.0015f),velocity[2]-(-PAL_ACCEL(0.0015f)),position[2]-g_paths[surface]->points[0].z)>=1 && root_high>0 && root_high<duration)duration=root_high;
            FastVecScale(end,velocity,duration);
            FastVecAdd(end,end,object->position);
            SegmentCrossPolyline(surface,object->position,end,hit);
            FastVecSub(end,hit,position);
            end[2]=0;
            vec_scale_to_length(correction,end,0.25f);
            FastVecSub(end,end,correction);
            FastVecScale(end,end,1/duration);
            velocity[0]=end[0];velocity[1]=end[1];
        }
        FastVecAdd(velocity,velocity,offset);
        if(thousands){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,1000,enabled);thousands--;}
        else if(fivehundreds){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,500,enabled);fivehundreds--;}
        else if(hundreds){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,100,enabled);hundreds--;}
        else if(fifties){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,50,enabled);fifties--;}
        else if(twenties){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,20,enabled);twenties--;}
        else if(fives){moby_spawn_bolt_pickup_pal(object,position,velocity,flags,5,enabled);fives--;}
        else {moby_spawn_bolt_pickup_pal(object,position,velocity,flags,1,enabled);ones--;}
    }
}
