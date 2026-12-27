#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "structs/camera.h"

#include "structs/moby.h"
extern Moby *cam_moby_create_pal(void *,int,int,int,void *,void *,void *,int,float,float);
extern CameraSystem g_camera __attribute__((nosda));
extern float g_debris_param __attribute__((sda));
extern void moby_fade_out_update_pal(unsigned char *);
typedef struct { unsigned char threshold[16];float previous;} DamageThresholds;
typedef struct {float current;short maximum;} DamageHealth;

/* Spawns debris pieces from a damaged object as its health falls past each threshold (PAL). */
int part_spawn_damage_debris_pal(Moby *moby,DamageThresholds *damage,DamageHealth *health)
{
    float velocity[4];
    int part_flags,unused_flags;
    int any_broke=0;
    float health_left,throw_angle,throw_speed;
    Moby *effect;
    if(damage->previous==0.0f && health->current!=0.0f) {
        int i;
        unsigned char health_fraction;
        moby_get_anim_entry_count(moby,&part_flags,&unused_flags);
        health_left=health->current;
        if(health_left<0.0f)health_left=0.0f;
        health_fraction=FloatToInt(health_left/health->maximum*255.0f);
        for(i=0;i<15;i++) {
            int part_bit=1<<i;
            if((part_bit&part_flags) && damage->threshold[i] && damage->threshold[i]<health_fraction)
                moby->parts_left|=part_bit;
        }
    }
    if(health->current<damage->previous) {
        int part_bit,i;
        unsigned char health_fraction;
        health_left=health->current;
        if(health_left<0.0f)health_left=0.0f;
        part_bit=1;
        health_fraction=FloatToInt(
            health_left/health->maximum*255.0f);
        for(i=0;i<15;i++,part_bit<<=1) {
            if((moby->parts_left&part_bit) && health_fraction<damage->threshold[i]) {
                throw_angle=FastAddRotations(math_random_signed_float_range(90.0f,120.0f)*0.017453294f,g_camera.rot[2]);
                throw_speed=math_random_float_range(2.0f,4.0f)*PAL_SPEED(PER_SEC(1));
                velocity[0]=FastCos(throw_angle)*throw_speed;
                velocity[1]=FastSin(throw_angle)*throw_speed;
                velocity[2]=0;
                velocity[2]=math_random_float_range(5.0f,8.0f)*PAL_SPEED(PER_SEC(1));
                effect=cam_moby_create_pal(moby,1,moby->oclass,i,moby->position,moby->rot,velocity,255,g_debris_param,15.0f);
                if(effect) effect->update=moby_fade_out_update_pal;
                moby->parts_left&=~part_bit;
                if(!any_broke)snd_play_from_global_bank(7,0,0);
                any_broke=1;
            }
        }
    }
    damage->previous=health->current;
    return any_broke;
}
