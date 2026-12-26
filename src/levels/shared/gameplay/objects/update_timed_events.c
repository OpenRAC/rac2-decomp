#include "common.h"

typedef struct { int time; short counter,delay,active,pad; } Event;
extern Event g_ring_table[];
extern int g_orb_burst_pending __attribute__((sda));
extern int g_orb_delay_time __attribute__((sda));
extern float g_orb_speed_param __attribute__((sda));
extern float g_orb_rate_scale __attribute__((sda));
extern short g_ring_start_alpha __attribute__((sda));
extern int g_ring_timer MACRO_ADDR;
extern int g_ring_blocked;
extern int g_ring_growth_frames;
extern float g_ring_growth_rate;

extern int FloatToInt(float);
extern float IntToFloat(int);
extern int fast_dec_word_timer(int *);
extern int FastDecTimer(void *);

/* Runs the ten timed ring events. A pending burst request clears all slots and works out the
   event length in frames from the orb speed and rate. Unless blocked, each expiry of the ring
   timer starts an event in a free slot; active slots are then counted down and freed when done. */
void UpdateTimedEvents(void)
{
    if(g_orb_burst_pending) {
        int i;
        for(i=9;i>=0;i--) g_ring_table[i].active=0;
        g_orb_burst_pending=0;
        g_ring_timer=0;
        g_ring_growth_frames=FloatToInt(g_orb_speed_param/(g_orb_rate_scale*(1.0f/60.0f)));
        g_ring_growth_rate=1.0f/IntToFloat(g_ring_growth_frames);
    }
    if(!g_ring_blocked && fast_dec_word_timer(&g_ring_timer)) {
        int spawn_interval=g_orb_delay_time;
        unsigned short lifetime=*(unsigned short *)&g_ring_growth_frames;
        unsigned short start_alpha=g_ring_start_alpha;
        int new_timer=g_ring_timer;
        {
        Event *event=g_ring_table;
        do {
            if(!event->active) {
                event->active=1;
                event->counter=lifetime;
                event->delay=start_alpha;
                new_timer=spawn_interval;
                break;
            }
            event++;
        } while ((int)event<(int)(g_ring_table+10));
        }
        g_ring_timer=new_timer;
    }
    {
    int i;
    for(i=0;i<10;i++) {
        if(g_ring_table[i].active && FastDecTimer(&g_ring_table[i].counter)) g_ring_table[i].active=0;
    }
    }
}
