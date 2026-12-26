/* elevator_l02_l02_update_pal, the PAL copy of elevator_l02_update: the same C, where
 * 0.003888889f becomes 0.0056000003f, 0.0019444445f becomes 0.0028000001f and 0.5f becomes 0.6f.
 */
#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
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
extern LiftPoint *g_elevator_stop_cuboids __attribute__((sda));
extern LiftPoint *g_elevator_stop_cuboids_abs MACRO_ADDR;
/* Updates a lift platform: moves it between its waypoints, reverses when the hero stands on it
   or calls it, and plays its motion sound (PAL: 50 Hz rates). */
void elevator_l02_l02_update_pal(Moby *obj) {
    LiftData *data = obj->pvars;
    int oldpos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float target, speed;
    float endpoint;
    float *delta_ptr;
    Hero *h, *h2;
    qcopy(oldpos,obj->position);
    switch (obj->state) {
    case 0:
        if (!data) { ref_L02_003EB8F8_02(obj); return; }
        qcopy(data->origin,obj->position);
        ref_L02_003EB8F8_03(obj,1,-1);
        break;
    case 1:
        target = data->direction ? g_elevator_stop_cuboids[data->waypoint].z : data->origin[2];
        if (ref_L02_003EB8F8_04(target-obj->position[2]) < 2.0f) {
            endpoint = g_elevator_stop_cuboids_abs[data->waypoint].z;
            
            if (g_hero.ground_moby==obj && g_hero.grounded_frames) {
                if (!data->latched) data->direction=(data->direction+1)&1;
                data->latched=1;
            } else {
                if (g_hero.ground_moby!=obj || g_hero.ground_distance>0.2f) data->latched=0;
                if (data->direction) {
                        if (ref_L02_003EB8F8_04(g_hero.motion.pos[2]-data->origin[2])<4.0f && ref_L02_003EB8F8_05((g_hero.motion.pos),obj->position)<24.0f) data->direction=0;
                    } else {
                        if (ref_L02_003EB8F8_04(g_hero.motion.pos[2]-endpoint)<4.0f && ref_L02_003EB8F8_05((g_hero.motion.pos),obj->position)<24.0f) data->direction=1;
                    }
            }
        }
        speed=0.0056000003f;
        delta_ptr=delta;
        if (data->direction) {
            if (g_hero.motion.pos[2]<obj->position[2]-1.0f || *(float *)((u8 *)g_camera_l02_position + 8)<obj->position[2]) {
                ref_L02_003EB8F8_06(delta_ptr,g_camera_l02_position,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x30);
                ref_L02_003EB8F8_07(delta_ptr,delta_ptr,(char *)&g_elevator_stop_cuboids_abs[data->waypoint]+0x40);
                if (ref_L02_003EB8F8_08((g_hero.motion.pos),data->waypoint) || (ref_L02_003EB8F8_04(delta[0])<1.0f && ref_L02_003EB8F8_04(delta[1])<1.0f)) {
                    if (obj->oclass==0xbf5) target+=5.0f; else target+=3.0f;
                }
                speed+=speed;
            } else target+=0.15f;
        }
        ref_L02_003EB8F8_09(&obj->position[2],&data->velocity,target,0.0028000001f,speed,0.6f);
        if (ref_L02_003EB8F8_04(obj->position[2]-target)<=data->velocity) {
            obj->position[2]=target;
            if (data->velocity!=0.0f) data->velocity=0.0f;
        }
        break;
    }
    if (ref_L02_003EB8F8_04(data->velocity)>0.01f) {
        char *voice=g_sound_state+data->sound*0x70;
        if (*(char **)((u8 *)voice + 0x88)!=obj || !*(unsigned char *)(voice+0x74)) data->sound=ref_L02_003EB8F8_10(0,4,obj);
    } else {
        if (data->sound!=-1) {
            char *voice=g_sound_state+data->sound*0x70;
            if (*(char **)((u8 *)voice + 0x88)==obj && *(unsigned char *)(voice+0x74)) ref_L02_003EB8F8_11(data->sound);
        }
        data->sound=-1;
    }
    ref_L02_003EB8F8_06(delta,obj->position,oldpos);
    ref_L02_003EB8F8_12((char *)data+0x20,delta,obj->rot,obj->rot);
}
