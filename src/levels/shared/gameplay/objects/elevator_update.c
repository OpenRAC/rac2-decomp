#include "common.h"
#include "structs/hero.h"
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
typedef struct LiftHero { char pad0[0x80]; float pos[4]; char pad1[0x28c]; float f31c; char pad2[0x1c]; char *standing; int active; } LiftHero;
extern char g_sound_state[], g_camera_l02_position[];
extern void ref_L02_003EB8F8_02(void *);
extern void ref_L02_003EB8F8_03(void *, int, int);
extern float ref_L02_003EB8F8_04(float);
extern float ref_L02_003EB8F8_05(void *, void *);
extern void ref_L02_003EB8F8_06(void *, void *, void *);
extern void ref_L02_003EB8F8_07(void *, void *, void *);
extern int ref_L02_003EB8F8_08(void *, int);
extern void ref_L02_003EB8F8_09(void *, void *, float, float, float, float);
extern int ref_L02_003EB8F8_10(int, int, void *);
extern void ref_L02_003EB8F8_11(int);
extern void ref_L02_003EB8F8_12(void *, void *, void *, void *);
typedef struct LiftData {
    char pad0[0x60];
    int waypoint;
    char pad64[4];
    int direction;
    float velocity;
    float origin[4];
    int sound;
    int latched;
} LiftData;
typedef struct LiftPoint { char pad0[0x38]; float z; char pad3c[0x44]; } LiftPoint;
typedef struct LiftMoby {
    char pad0[0x10]; float pos[4];
    unsigned char state; char pad21[0x47];
    LiftData *data;
    char pad6c[0x3e]; short kind;
    char padac[0x44]; float rotation[4];
} LiftMoby;
extern LiftPoint *g_elevator_stop_cuboids __attribute__((sda));
extern LiftPoint *g_elevator_stop_cuboids_abs MACRO_ADDR;
/* Runs an elevator. It moves between its stops, changes direction when the player stands on it or calls it, and plays a sound while moving. */
void elevator_l02_update(LiftMoby *moby) {
    LiftData *data = moby->data;
    int old_position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float target_z, speed;
    float far_stop_z;
    float *delta_out;
    LiftHero *h, *h2;
    qcopy(old_position,moby->pos);
    switch (moby->state) {
    case 0:
        if (!data) { ref_L02_003EB8F8_02(moby); return; }
        qcopy((char *)data+0x70,moby->pos);
        ref_L02_003EB8F8_03(moby,1,-1);
        break;
    case 1:
        target_z = data->direction ? g_elevator_stop_cuboids[data->waypoint].z : data->origin[2];
        if (ref_L02_003EB8F8_04(target_z-moby->pos[2]) < 2.0f) {
            far_stop_z = g_elevator_stop_cuboids_abs[data->waypoint].z;
            
            if (g_hero.ground_moby==moby && g_hero.grounded_frames) {
                if (!data->latched) data->direction=(data->direction+1)&1;
                data->latched=1;
            } else {
                if (g_hero.ground_moby!=moby || g_hero.ground_distance>0.2f) data->latched=0;
                if (data->direction) {
                        if (ref_L02_003EB8F8_04(g_hero.motion.pos[2]-data->origin[2])<4.0f && ref_L02_003EB8F8_05(&g_hero.motion,moby->pos)<24.0f) data->direction=0;
                    } else {
                        if (ref_L02_003EB8F8_04(g_hero.motion.pos[2]-far_stop_z)<4.0f && ref_L02_003EB8F8_05(&g_hero.motion,moby->pos)<24.0f) data->direction=1;
                    }
            }
        }
        speed=0.003888889f;
        delta_out=delta;
        if (data->direction) {
            if (g_hero.motion.pos[2]<moby->pos[2]-1.0f || F(g_camera_l02_position,8)<moby->pos[2]) {
                ref_L02_003EB8F8_06(delta_out,g_camera_l02_position,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x30);
                ref_L02_003EB8F8_07(delta_out,delta_out,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x40);
                if (ref_L02_003EB8F8_08(&g_hero.motion,data->waypoint) || (ref_L02_003EB8F8_04(delta[0])<1.0f && ref_L02_003EB8F8_04(delta[1])<1.0f)) {
                    if (moby->kind==0xbf5 /* moby class 3061 */ ) target_z+=5.0f; else target_z+=3.0f;
                }
                speed+=speed;
            } else target_z+=0.15f;
        }
        ref_L02_003EB8F8_09(&moby->pos[2],(char *)data+0x6c,target_z,0.0019444445f,speed,0.5f);
        if (ref_L02_003EB8F8_04(moby->pos[2]-target_z)<=data->velocity) {
            moby->pos[2]=target_z;
            if (data->velocity!=0.0f) data->velocity=0.0f;
        }
        break;
    }
    if (ref_L02_003EB8F8_04(data->velocity)>0.01f) {
        char *sound_slot=g_sound_state+data->sound*0x70;
        if (P(sound_slot,0x88)!=moby || !*(unsigned char *)(sound_slot+0x74)) data->sound=ref_L02_003EB8F8_10(0,4,moby);
    } else {
        if (data->sound!=-1) {
            char *sound_slot=g_sound_state+data->sound*0x70;
            if (P(sound_slot,0x88)==moby && *(unsigned char *)(sound_slot+0x74)) ref_L02_003EB8F8_11(data->sound);
        }
        data->sound=-1;
    }
    ref_L02_003EB8F8_06(delta,moby->pos,old_position);
    ref_L02_003EB8F8_12((char *)data+0x20,delta,moby->rotation,moby->rotation);
}
