#include "common.h"
#include "units.h"
#include "pvars/sliding_door.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

extern void door_init_slide_motion(char *);
extern void dobbo_update_spin_direction(char *);
extern float g_door_slide_speed __attribute__((sda));
extern float g_door_slide_accel __attribute__((sda));
typedef struct { float value[2]; float rate[2]; } DobboDoorMotion;
/* Per-frame update of the sliding double door (moby class 3680): it opens, stays open for a while and closes again. */
void sliding_door_update_l09(Moby *obj) {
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
        if (obj->command) moby_set_state(obj,2,-1);
        else {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        }
        break;
    case 2:
        if (moby_enters_state(obj)) {
            obj->flags = (obj->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            obj->collision = obj->pclass->collision;
            door_init_slide_motion(obj);
            data->sound = PlayMobySound(0,4,obj);
        }
        next = (data->first_half+1)&1;
        speed = g_door_slide_speed * PER_SEC_SQ(1);
        accel = g_door_slide_accel * PER_SEC_SQ(1);
        if (((DobboDoorMotion *)data)->value[data->first_half] < 1.0f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[data->first_half],(float *)&data->unk_08+data->first_half,1.0f,speed,accel,1.0f);
        if (((DobboDoorMotion *)data)->value[data->first_half] > 0.6f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[next],(float *)&data->unk_08+next,1.0f,speed,accel,1.0f);
        dobbo_update_spin_direction(obj);
        if (((DobboDoorMotion *)data)->value[next] >= 1.0f) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (moby_enters_state(obj)) data->open_time = 240;
        ticks = obj->state_time;
        obj->state_time = ticks + 1;
        if ((float)ticks > (data->unk_20+data->unk_24)*60.0f)
            moby_set_state(obj,4,-1);
        dobbo_update_spin_direction(obj);
        break;
    case 4:
        next4 = (data->first_half+1)&1;
        speed4 = g_door_slide_speed * PER_SEC_SQ(1);
        accel4 = g_door_slide_accel * PER_SEC_SQ(1);
        if (((DobboDoorMotion *)data)->value[next4] > 0.2f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[next4],(float *)&data->unk_08+data->first_half,0.2f,speed4,accel4,1.0f);
        if (((DobboDoorMotion *)data)->value[next4] < 0.6f)
            math_step_value_toward_target(&((DobboDoorMotion *)data)->value[data->first_half],(float *)&data->unk_08+next4,0.2f,speed4,accel4,1.0f);
        dobbo_update_spin_direction(obj);
        if (((DobboDoorMotion *)data)->value[data->first_half] <= 0.2f) {
            obj->command = 0;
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
