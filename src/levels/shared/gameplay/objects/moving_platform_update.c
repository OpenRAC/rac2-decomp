#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "pvars/moving_platform.h"
extern Cuboid *g_cuboids_l08 __attribute__((sda));
typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
} MovingPlatformVars2;

/* Moves a platform back and forth between two spots when the hero stands on it,
   playing a sound while it moves. */
void moving_platform_update(Moby *moby)
{
    VecQuad old_pos, old_rot, delta;
    MovingPlatformVars *platform = moby->pvars;
    float dist_to_start,dist_to_end,blend;
    qcopy(&old_pos,moby->position);
    qcopy(&old_rot,moby->rot);
    switch(moby->state) {
    case 0:
        platform->sound=-1;
        qcopy(&platform->pos,moby->position);
        qcopy(&platform->rot,moby->rot);
        if(((MovingPlatformVars2 *)platform)->unk_68<g_cuboids_l08[platform->index].position[2]) platform->side=0; else platform->side=1;
        platform->progress=0;
        moby->command=0;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        dist_to_start=math_fabs(((MovingPlatformVars2 *)platform)->unk_68-g_hero.motion.pos[2]);
        dist_to_end=math_fabs(g_cuboids_l08[platform->index].position[2]-g_hero.motion.pos[2]);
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
        blend=(1.0f-FastCos(platform->progress*PI))*0.5f;
        FastVecSub(&delta,g_cuboids_l08[platform->index].position,&platform->pos);
        FastVecScale(&delta,&delta,blend);
        FastVecAdd(moby->position,&platform->pos,&delta);
        moby->rot[2]=math_move_angle_toward_target(((MovingPlatformVars2 *)platform)->unk_78,g_cuboids_l08[platform->index].rotation[2],blend);
        moby->rot[1]=math_move_angle_toward_target(((MovingPlatformVars2 *)platform)->unk_74,g_cuboids_l08[platform->index].rotation[1],blend);
        moby->rot[0]=math_move_angle_toward_target(((MovingPlatformVars2 *)platform)->unk_70,g_cuboids_l08[platform->index].rotation[0],blend);
        if(moby->command ? platform->progress>=1.0f : platform->progress<=0.0f) {
            int i=platform->sound;
            if(i!=-1 && (int)g_sound_state.voices[i].moby==(int)moby && g_sound_state.voices[i].state) snd_stop_voice(i);
            platform->sound=-1;
            if(moby->oclass!=MOBY_CLASS_MOVING_PLATFORM) PlayMobySound(1,0,moby);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if((int)g_hero.ground_moby!=(int)moby) moby_set_state(moby,1,-1);
        break;
    }
    if(moby->state<4) {
        FastVecSub(&delta,moby->position,&old_pos);
        moby_ride_from_poses((u8 *)platform+0x20,&delta,&old_rot,moby->rot);
    }
}
