#include "common.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "pvars/boldan_clock.h"
extern int sceCdReadClock(void *);
extern void clock_to_local_time(u8 *);
extern Moby *g_object_table_base NOT_SDA;
extern u8 *g_object_table_base_gp SDATA(D_L13_001B291C);
/* Initialize the clock from the console RTC, then advance its hands and hourly sound.
 * The GP view and ordinary view refer to the same moby-array pointer.
 */
void UpdateBoldanClock(Moby *moby) {
    BoldanClockVars *vars=moby->pvars;
    u8 *a;
    u8 time[16];
    int slo, mlo, hlo, sec, min, hour, hour12;
    float hour_value, hour_angle;
    if (moby->state==0) {
        int initialHour;
        moby->state_time=0; moby->state=1; moby->update_dist=255; moby->draw_dist=800;
        vars->chime_delay=0; vars->chimes_left=0;
        sceCdReadClock(time); clock_to_local_time(time);
        *(u8 **)(&vars->minute_hand)=CreateMoby(0xE9F);
        if (*(u8 **)(&vars->minute_hand)) {
            (*(u8 **)(&vars->minute_hand))[0x30]=255; *(u16 *)((u8 *)*(u8 **)(&vars->minute_hand) + 0x32)=800;
            (*(u8 **)(&vars->minute_hand))[0x31]=1; (*(u8 **)(&vars->minute_hand))[0x20]=0;
            *(u64 *)(*(u8 **)(&vars->minute_hand)+0x38)=moby->light;
            { u8 *hand=*(u8 **)(&vars->minute_hand); qcopy_nc(hand+0x10,moby->position); qcopy_nc(hand+0xF0,moby->rot);
            euler_rotation_basis(hand+0xC0,hand+0xF0); }
        }
        *(u8 **)(&vars->hour_hand)=CreateMoby(0xEA0);
        if (*(u8 **)(&vars->hour_hand)) {
            (*(u8 **)(&vars->hour_hand))[0x30]=255; *(u16 *)((u8 *)*(u8 **)(&vars->hour_hand) + 0x32)=800;
            (*(u8 **)(&vars->hour_hand))[0x31]=1; (*(u8 **)(&vars->hour_hand))[0x20]=0;
            *(u64 *)(*(u8 **)(&vars->hour_hand)+0x38)=moby->light;
            { u8 *hand=*(u8 **)(&vars->hour_hand); qcopy_nc(hand+0x10,moby->position); qcopy_nc(hand+0xF0,moby->rot);
            euler_rotation_basis(hand+0xC0,hand+0xF0); }
        }
        a=CreateMoby(0xEA1);
        if(a) {
            ((Moby *)a)->update_dist=255; ((Moby *)a)->draw_dist=800; ((Moby *)a)->in_view=1; ((Moby *)a)->state=0;
            ((Moby *)a)->light=moby->light;
            qcopy_nc(((Moby *)a)->position,moby->position); qcopy_nc(((Moby *)a)->rot,moby->rot);
            euler_rotation_basis(((Moby *)a)->rot_rows,*(u8 **)(&vars->hour_hand)+0xF0);
        }
        /* The RTC returns packed BCD hours, minutes and seconds. */
        vars->hour=FloatToInt(time[3]); vars->minute=FloatToInt(time[2]); vars->second=FloatToInt(time[1]);
        slo=FloatToInt(fast_fmod((float)*(int *)(&vars->second),16.0f));
        sec=FloatToInt((float)(vars->second/16))*10+slo;
        mlo=FloatToInt(fast_fmod((float)*(int *)(&vars->minute),16.0f));
        min=FloatToInt((float)(vars->minute/16))*10+mlo;
        hlo=FloatToInt(fast_fmod((float)*(int *)(&vars->hour),16.0f));
        initialHour=FloatToInt((float)(vars->hour/16))*10+hlo;
        vars->minute=min; vars->second=sec; vars->hour=initialHour;
    }
    if(moby->state==1 && moby->state_time==60) {
        if(++vars->second>=60) { vars->second=0; ++vars->minute; }
        if(vars->minute>=60) { vars->minute=0; ++vars->hour; }
        if(vars->hour>=24) vars->hour=0;
        hour_value=(float)*(int *)(&vars->hour); hour=FloatToInt(hour_value);
        if(hour_value>12.0f) hour_value-=12.0f;
        hour12=FloatToInt(hour_value);
        if(hour12==0 || hour12==2 || hour12==4 || hour12==6 || hour12==8 || hour12==10 || hour12==12) {
            Moby *a=&g_object_table_base[vars->even_hour_moby];
            int collision;

            a->flags=(a->flags&0xFFBE)|0x1000;
            collision=a->pclass->collision;
            a->flags&=0xFFFD;
            a->collision=collision;
        } else {
            Moby *a=&g_object_table_base[vars->even_hour_moby];
            a->collision=0; a->flags=(a->flags&0xEFFF)|0x43;
        }
        if(hour==3) {
            if(vars->three_oclock_moby!=-1) { u8 *a=*(u8 **)((u8 *)(g_object_table_base_gp+(vars->three_oclock_moby<<8)) + 0x68); if(!*(int *)((u8 *)a + 0x38)) *(int *)((u8 *)a + 0x38)=1; }
        } else {
            if(vars->three_oclock_moby!=-1) { u8 *a=*(u8 **)((u8 *)(g_object_table_base_gp+(vars->three_oclock_moby<<8)) + 0x68); if(*(int *)((u8 *)a + 0x38)) *(int *)((u8 *)a + 0x38)=0; }
        }
        if(vars->second==0 && vars->minute==0) {
            vars->chime_voice=snd_start_in_slot(0x10,0x21,moby); vars->chime_delay=10; vars->chimes_left=FloatToInt(hour_value);
        }
        moby->state_time=0;
    }
    moby->rot[0]=(float)(vars->second*6)*0.01745329424738884f;
    *(float *)((u8 *)*(u8 **)(&vars->minute_hand) + 0xF0)=((float)*(int *)(&vars->minute)*6.0f+(float)*(int *)(&vars->second)*0.1f)*0.01745329424738884f;
    hour_angle=(float)*(int *)(&vars->hour); if(hour_angle>12.0f) hour_angle-=12.0f;
    hour_angle *= 30.0f;
    hour_angle += (float)*(int *)(&vars->minute)*0.5f;
    *(float *)((u8 *)*(u8 **)(&vars->hour_hand) + 0xF0)=hour_angle*0.01745329424738884f;
    if(moby->state_time<65535) ++moby->state_time;
    if(fast_dec_word_timer(&vars->chime_delay) && vars->chimes_left && !snd_is_voice_playing_for_owner(moby,vars->chime_voice)) {
        vars->chime_voice=-1; snd_start_in_slot(0x11,0x21,moby); vars->chime_delay=120; --vars->chimes_left;
    }
}
