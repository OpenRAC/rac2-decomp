#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int sceCdReadClock(void *);
extern void clock_to_local_time(u8 *);
extern void euler_rotation_basis(void *, void *);
extern int FloatToInt(float);
extern float fast_fmod(float, float);
extern int snd_start_in_slot(int, int, void *);
extern int fast_dec_word_timer(void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern Moby *g_object_table_base NOT_SDA;
extern u8 *D_L13_001B291C_gp SDATA(D_L13_001B291C);

/* Initialize the clock from the console RTC, then advance its hands and hourly sound.
 * The GP view and ordinary view refer to the same moby-array pointer.
 */
void UpdateBoldanClock_pal(Moby *moby) {
    u8 *vars=*(u8 **)((u8 *)moby + 0x68), *part;
    u8 time[16];
    int sec_low, min_low, hour_low, sec, min, hour, hour12;
    float hour_f, angle;
    if (moby->state==0) {
        int initial_hour;
        *(u16 *)((u8 *)moby + 0x96)=0; moby->state=1; moby->update_dist=255; *(u16 *)((u8 *)moby + 0x32)=800;
        *(int *)((u8 *)vars + 0xC)=0; *(int *)((u8 *)vars + 0x20)=0;
        sceCdReadClock(time); clock_to_local_time(time);
        *(u8 **)((u8 *)vars + 0x10)=CreateMoby(0xE9F);
        if (*(u8 **)((u8 *)vars + 0x10)) {
            (*(u8 **)((u8 *)vars + 0x10))[0x30]=255; *(u16 *)((u8 *)*(u8 **)((u8 *)vars + 0x10) + 0x32)=800;
            (*(u8 **)((u8 *)vars + 0x10))[0x31]=1; (*(u8 **)((u8 *)vars + 0x10))[0x20]=0;
            *(u64 *)(*(u8 **)((u8 *)vars + 0x10)+0x38)=moby->light;
            { u8 *hand=*(u8 **)((u8 *)vars + 0x10); qcopy_nc(hand+0x10,moby->position); qcopy_nc(hand+0xF0,moby->rot);
            euler_rotation_basis(hand+0xC0,hand+0xF0); }
        }
        *(u8 **)((u8 *)vars + 0x14)=CreateMoby(0xEA0);
        if (*(u8 **)((u8 *)vars + 0x14)) {
            (*(u8 **)((u8 *)vars + 0x14))[0x30]=255; *(u16 *)((u8 *)*(u8 **)((u8 *)vars + 0x14) + 0x32)=800;
            (*(u8 **)((u8 *)vars + 0x14))[0x31]=1; (*(u8 **)((u8 *)vars + 0x14))[0x20]=0;
            *(u64 *)(*(u8 **)((u8 *)vars + 0x14)+0x38)=moby->light;
            { u8 *hand=*(u8 **)((u8 *)vars + 0x14); qcopy_nc(hand+0x10,moby->position); qcopy_nc(hand+0xF0,moby->rot);
            euler_rotation_basis(hand+0xC0,hand+0xF0); }
        }
        part=CreateMoby(0xEA1);
        if(part) {
            ((Moby *)part)->update_dist=255; ((Moby *)part)->draw_dist=800; ((Moby *)part)->in_view=1; ((Moby *)part)->state=0;
            ((Moby *)part)->light=moby->light;
            qcopy_nc(((Moby *)part)->position,moby->position); qcopy_nc(((Moby *)part)->rot,moby->rot);
            euler_rotation_basis(((Moby *)part)->rot_rows,*(u8 **)((u8 *)vars + 0x14)+0xF0);
        }
        /* The RTC returns packed BCD hours, minutes and seconds. */
        *(int *)((u8 *)vars + 0)=FloatToInt(time[3]); *(int *)((u8 *)vars + 8)=FloatToInt(time[2]); *(int *)((u8 *)vars + 4)=FloatToInt(time[1]);
        sec_low=FloatToInt(fast_fmod((float)*(int *)((u8 *)vars + 4),16.0f));
        sec=FloatToInt((float)(*(int *)((u8 *)vars + 4)/16))*10+sec_low;
        min_low=FloatToInt(fast_fmod((float)*(int *)((u8 *)vars + 8),16.0f));
        min=FloatToInt((float)(*(int *)((u8 *)vars + 8)/16))*10+min_low;
        hour_low=FloatToInt(fast_fmod((float)*(int *)((u8 *)vars + 0),16.0f));
        initial_hour=FloatToInt((float)(*(int *)((u8 *)vars + 0)/16))*10+hour_low;
        *(int *)((u8 *)vars + 8)=min; *(int *)((u8 *)vars + 4)=sec; *(int *)((u8 *)vars + 0)=initial_hour;
    }
    if(moby->state==1 && *(u16 *)((u8 *)moby + 0x96)==50) {
        if(++*(int *)((u8 *)vars + 4)>=60) { *(int *)((u8 *)vars + 4)=0; ++*(int *)((u8 *)vars + 8); }
        if(*(int *)((u8 *)vars + 8)>=60) { *(int *)((u8 *)vars + 8)=0; ++*(int *)((u8 *)vars + 0); }
        if(*(int *)((u8 *)vars + 0)>=24) *(int *)((u8 *)vars + 0)=0;
        hour_f=(float)*(int *)((u8 *)vars + 0); hour=FloatToInt(hour_f);
        if(hour_f>12.0f) hour_f-=12.0f;
        hour12=FloatToInt(hour_f);
        if(hour12==0 || hour12==2 || hour12==4 || hour12==6 || hour12==8 || hour12==10 || hour12==12) {
            Moby *part=&g_object_table_base[*(int *)((u8 *)vars + 0x28)];
            int collision;

            part->flags=(part->flags&0xFFBE)|0x1000;
            collision=*(int *)((u8 *)((u8 *)part->pclass) + 0x10);
            part->flags&=0xFFFD;
            part->collision=collision;
        } else {
            Moby *part=&g_object_table_base[*(int *)((u8 *)vars + 0x28)];
            part->collision=0; part->flags=(part->flags&0xEFFF)|0x43;
        }
        if(hour==3) {
            if(*(int *)((u8 *)vars + 0x24)!=-1) { u8 *part=*(u8 **)((u8 *)(D_L13_001B291C_gp+(*(int *)((u8 *)vars + 0x24)<<8)) + 0x68); if(!*(int *)((u8 *)part + 0x38)) *(int *)((u8 *)part + 0x38)=1; }
        } else {
            if(*(int *)((u8 *)vars + 0x24)!=-1) { u8 *part=*(u8 **)((u8 *)(D_L13_001B291C_gp+(*(int *)((u8 *)vars + 0x24)<<8)) + 0x68); if(*(int *)((u8 *)part + 0x38)) *(int *)((u8 *)part + 0x38)=0; }
        }
        if(*(int *)((u8 *)vars + 4)==0 && *(int *)((u8 *)vars + 8)==0) {
            *(int *)((u8 *)vars + 0x18)=snd_start_in_slot(0x10,0x21,moby); *(int *)((u8 *)vars + 0xC)=8; *(int *)((u8 *)vars + 0x20)=FloatToInt(hour_f);
        }
        *(u16 *)((u8 *)moby + 0x96)=0;
    }
    *(float *)((u8 *)moby + 0xF0)=(float)(*(int *)((u8 *)vars + 4)*6)*0.01745329424738884f;
    *(float *)((u8 *)*(u8 **)((u8 *)vars + 0x10) + 0xF0)=((float)*(int *)((u8 *)vars + 8)*6.0f+(float)*(int *)((u8 *)vars + 4)*0.1f)*0.01745329424738884f;
    angle=(float)*(int *)((u8 *)vars + 0); if(angle>12.0f) angle-=12.0f;
    angle *= 30.0f;
    angle += (float)*(int *)((u8 *)vars + 8)*0.5f;
    *(float *)((u8 *)*(u8 **)((u8 *)vars + 0x14) + 0xF0)=angle*0.01745329424738884f;
    if(*(u16 *)((u8 *)moby + 0x96)<65535) ++*(u16 *)((u8 *)moby + 0x96);
    if(fast_dec_word_timer(vars+0xC) && *(int *)((u8 *)vars + 0x20) && !snd_is_voice_playing_for_owner(moby,*(int *)((u8 *)vars + 0x18))) {
        *(int *)((u8 *)vars + 0x18)=-1; snd_start_in_slot(0x11,0x21,moby); *(int *)((u8 *)vars + 0xC)=100; --*(int *)((u8 *)vars + 0x20);
    }
}
