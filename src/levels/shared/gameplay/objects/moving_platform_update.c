#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern SoundVoices g_sound_state;
extern u8 *g_collision_box_table __attribute__((sda));
extern float math_fabs(float);
extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern float FastCos(float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_move_angle_toward_target(float, float, float);
extern void snd_stop_voice(int);
extern void mat_combine_and_store(void *, void *, void *, void *);
typedef struct { u8 pad[0x60]; VecQuad pos; VecQuad rot; int index; float duration; float progress; u8 pad2[2]; u8 trigger; u8 side; int sound; } EPlatform;
typedef struct { u8 pad[0xf0]; float rx, ry, rz; } EMob;
/* Moves a platform back and forth between two spots when the hero stands on it,
   playing a sound while it moves. */
void moving_platform_update(Moby *moby)
{
    VecQuad old_pos, old_rot, delta;
    EPlatform *platform = moby->pvars;
    float dist_to_start,dist_to_end,blend;
    qcopy(&old_pos,moby->position);
    qcopy(&old_rot,moby->rot);
    switch(moby->state) {
    case 0:
        platform->sound=-1;
        qcopy(&platform->pos,moby->position);
        qcopy(&platform->rot,moby->rot);
        if(*(float *)((u8 *)((u8 *)platform) + 0x68)<*(float *)((u8 *)(g_collision_box_table+platform->index*128) + 0x38)) platform->side=0; else platform->side=1;
        platform->progress=0;
        moby->command=0;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        dist_to_start=math_fabs(*(float *)((u8 *)((u8 *)platform) + 0x68)-g_hero.motion.pos[2]);
        dist_to_end=math_fabs(*(float *)((u8 *)(g_collision_box_table+platform->index*128) + 0x38)-g_hero.motion.pos[2]);
        if (((!platform->trigger || FloatToInt(platform->progress)==platform->side) && (int)g_hero.ground_moby==(int)moby && g_hero.grounded_frames!=0) ||
            (platform->progress<0.1f && dist_to_end<dist_to_start) || (platform->progress>0.9f && dist_to_start<dist_to_end)) {
            moby->command^=1;
            moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if((int)g_sound_state.voices[platform->sound].moby!=(int)moby || !g_sound_state.voices[platform->sound].state)
            platform->sound=PlayMobySound(0,4,moby);
        if(moby->command) platform->progress+=1.0f/platform->duration;
        else platform->progress-=1.0f/platform->duration;
        if(platform->progress>1.0f) platform->progress=1.0f;
        else if(platform->progress<0.0f) platform->progress=0.0f;
        blend=(1.0f-FastCos(platform->progress*3.141592741f))*0.5f;
        FastVecSub(&delta,g_collision_box_table+platform->index*128+0x30,&platform->pos);
        FastVecScale(&delta,&delta,blend);
        FastVecAdd(moby->position,&platform->pos,&delta);
        ((EMob*)moby)->rz=math_move_angle_toward_target(*(float *)((u8 *)((u8 *)platform) + 0x78),*(float *)((u8 *)(g_collision_box_table+platform->index*128) + 0x78),blend);
        ((EMob*)moby)->ry=math_move_angle_toward_target(*(float *)((u8 *)((u8 *)platform) + 0x74),*(float *)((u8 *)(g_collision_box_table+platform->index*128) + 0x74),blend);
        ((EMob*)moby)->rx=math_move_angle_toward_target(*(float *)((u8 *)platform + 0x70),*(float *)((u8 *)(g_collision_box_table+platform->index*128) + 0x70),blend);
        if(moby->command ? platform->progress>=1.0f : platform->progress<=0.0f) {
            int i=platform->sound;
            if(i!=-1 && (int)g_sound_state.voices[i].moby==(int)moby && g_sound_state.voices[i].state) snd_stop_voice(i);
            platform->sound=-1;
            if(moby->oclass!=0xd49 /* moby class 3401 */) PlayMobySound(1,0,moby);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if((int)g_hero.ground_moby!=(int)moby) moby_set_state(moby,1,-1);
        break;
    }
    if(moby->state<4) {
        FastVecSub(&delta,moby->position,&old_pos);
        mat_combine_and_store((u8 *)platform+0x20,&delta,&old_rot,moby->rot);
    }
}


