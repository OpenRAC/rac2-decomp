#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlidingDoorVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 sound;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} SlidingDoorVars;

extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void door_init_slide_motion(char *);
extern void dobbo_update_spin_direction(char *);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern float g_door_slide_speed __attribute__((sda));
extern float g_door_slide_accel __attribute__((sda));
extern SoundVoices g_sound_state;
typedef struct { float value[2]; float rate[2]; } DobboDoorMotion;
/* Per-frame update of the sliding double door (moby class 3680): it opens, stays open for a while and closes again. */
void sliding_l09_door_update(Moby *obj) {
    SlidingDoorVars *data = obj->pvars;
    int next, next4, sound, ticks;
    float speed, accel, speed4, accel4;
    VoicePoolRow *entry;
    switch (obj->state) {
    case 0:
        obj->collision = 0;
        obj->flags = (obj->flags | 0x2141) & ~MOBY_IS_TARGET;
        moby_set_state(obj,1,-1);
        break;
    case 1:
        if (obj->unk_BC) moby_set_state(obj,2,-1);
        else {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            obj->flags = (obj->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            obj->collision = obj->pclass->collision;
            door_init_slide_motion(obj);
            data->sound = PlayMobySound(0,4,obj);
        }
        next = (data->unk_14+1)&1;
        speed = g_door_slide_speed * 0.000277777785f;
        accel = g_door_slide_accel * 0.000277777785f;
        if (((DobboDoorMotion *)data)->value[data->unk_14] < 1.0f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[data->unk_14],(float *)((char *)data+8)+data->unk_14,1.0f,speed,accel,1.0f);
        if (((DobboDoorMotion *)data)->value[data->unk_14] > 0.6f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[next],(float *)((char *)data+8)+next,1.0f,speed,accel,1.0f);
        dobbo_update_spin_direction(obj);
        if (((DobboDoorMotion *)data)->value[next] >= 1.0f) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) data->unk_18 = 240;
        ticks = obj->state_time;
        obj->state_time = ticks + 1;
        if ((float)ticks > (data->unk_20+data->unk_24)*60.0f)
            moby_set_state(obj,4,-1);
        dobbo_update_spin_direction(obj);
        break;
    case 4:
        next4 = (data->unk_14+1)&1;
        speed4 = g_door_slide_speed * 0.000277777785f;
        accel4 = g_door_slide_accel * 0.000277777785f;
        if (((DobboDoorMotion *)data)->value[next4] > 0.2f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[next4],(float *)((char *)data+8)+data->unk_14,0.2f,speed4,accel4,1.0f);
        if (((DobboDoorMotion *)data)->value[next4] < 0.6f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[data->unk_14],(float *)((char *)data+8)+next4,0.2f,speed4,accel4,1.0f);
        dobbo_update_spin_direction(obj);
        if (((DobboDoorMotion *)data)->value[data->unk_14] <= 0.2f) {
            obj->unk_BC = 0;
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(obj,1,-1);
            sound = data->sound;
            if (sound != -1) {
                entry = VOICE_ROW(sound);
                if ((char *)entry->voice.moby == obj && entry->voice.state) snd_stop_voice(sound);
            }
            data->sound = -1;
        }
        break;
    }
}
