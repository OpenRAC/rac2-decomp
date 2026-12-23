/* func_PAL_L03_003CEFA8, the PAL copy of func_L02_003EB8F8: the same C. */
#include "common.h"
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
struct LiftHero { char pad0[0x80]; float pos[4]; char pad1[0x28c]; float f31c; char pad2[0x1c]; char *standing; int active; };
extern char g_hero_state[];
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
struct LiftData {
    char pad0[0x60];
    int waypoint;
    char pad64[4];
    int direction;
    float velocity;
    float origin[4];
    int sound;
    int latched;
};
struct LiftPoint { char pad0[0x38]; float z; char pad3c[0x44]; };
struct LiftMoby {
    char pad0[0x10]; float pos[4];
    unsigned char state; char pad21[0x47];
    struct LiftData *data;
    char pad6c[0x3e]; short kind;
    char padac[0x44]; float rotation[4];
};
extern struct LiftPoint *g_elevator_stop_cuboids __attribute__((sda));
extern struct LiftPoint *g_elevator_stop_cuboids_abs MACRO_ADDR;
/* Updates an elevator that rides between two heights, switching direction when the hero steps on or near it, with its sound. (PAL) */
void elevator_l03_l02_update_pal(struct LiftMoby *moby) {
    struct LiftData *data = moby->data;
    int oldpos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float target, speed;
    float endpoint;
    float *delta_ptr;
    struct LiftHero *hero_a, *hero_b;
    qcopy(oldpos,moby->pos);
    switch (moby->state) {
    case 0:
        if (!data) { ref_L02_003EB8F8_02(moby); return; }
        qcopy((char *)data+0x70,moby->pos);
        ref_L02_003EB8F8_03(moby,1,-1);
        break;
    case 1:
        target = data->direction ? g_elevator_stop_cuboids[data->waypoint].z : data->origin[2];
        if (ref_L02_003EB8F8_04(target-moby->pos[2]) < 2.0f) {
            endpoint = g_elevator_stop_cuboids_abs[data->waypoint].z;
            
            if (((struct LiftHero *)g_hero_state)->standing==moby && ((struct LiftHero *)g_hero_state)->active) {
                if (!data->latched) data->direction=(data->direction+1)&1;
                data->latched=1;
            } else {
                if (((struct LiftHero *)g_hero_state)->standing!=moby || ((struct LiftHero *)g_hero_state)->f31c>0.2f) data->latched=0;
                if (data->direction) {
                        if (ref_L02_003EB8F8_04(((struct LiftHero *)g_hero_state)->pos[2]-data->origin[2])<4.0f && ref_L02_003EB8F8_05(((struct LiftHero *)g_hero_state)->pos,moby->pos)<24.0f) data->direction=0;
                    } else {
                        if (ref_L02_003EB8F8_04(((struct LiftHero *)g_hero_state)->pos[2]-endpoint)<4.0f && ref_L02_003EB8F8_05(((struct LiftHero *)g_hero_state)->pos,moby->pos)<24.0f) data->direction=1;
                    }
            }
        }
        speed=0.0056000003f;
        delta_ptr=delta;
        if (data->direction) {
            if (((struct LiftHero *)g_hero_state)->pos[2]<moby->pos[2]-1.0f || F(g_camera_l02_position,8)<moby->pos[2]) {
                ref_L02_003EB8F8_06(delta_ptr,g_camera_l02_position,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x30);
                ref_L02_003EB8F8_07(delta_ptr,delta_ptr,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x40);
                if (ref_L02_003EB8F8_08(((struct LiftHero *)g_hero_state)->pos,data->waypoint) || (ref_L02_003EB8F8_04(delta[0])<1.0f && ref_L02_003EB8F8_04(delta[1])<1.0f)) {
                    if (moby->kind==0xbf5) target+=5.0f; else target+=3.0f;
                }
                speed+=speed;
            } else target+=0.15f;
        }
        ref_L02_003EB8F8_09(&moby->pos[2],(char *)data+0x6c,target,0.0028000001f,speed,0.6f);
        if (ref_L02_003EB8F8_04(moby->pos[2]-target)<=data->velocity) {
            moby->pos[2]=target;
            if (data->velocity!=0.0f) data->velocity=0.0f;
        }
        break;
    }
    if (ref_L02_003EB8F8_04(data->velocity)>0.01f) {
        char *sound_record=g_sound_state+data->sound*0x70;
        if (P(sound_record,0x88)!=moby || !*(unsigned char *)(sound_record+0x74)) data->sound=ref_L02_003EB8F8_10(0,4,moby);
    } else {
        if (data->sound!=-1) {
            char *sound_record=g_sound_state+data->sound*0x70;
            if (P(sound_record,0x88)==moby && *(unsigned char *)(sound_record+0x74)) ref_L02_003EB8F8_11(data->sound);
        }
        data->sound=-1;
    }
    ref_L02_003EB8F8_06(delta,moby->pos,oldpos);
    ref_L02_003EB8F8_12((char *)data+0x20,delta,moby->rotation,moby->rotation);
}
