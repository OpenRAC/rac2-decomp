#include "names.h"
/* func_PAL_L05_0044AED0, the PAL copy of func_L05_00444B20: the same C, where the four timers are scaled for 50 Hz. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShipDrawVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x24C];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ f32 unk_27C;
} ShipDrawVars;

extern void gfx_convert_float_pair_bias_coords(void *,int *,int *,int);
extern void DrawSpriteRing(u8,u8,float,float,float,float,u8,u8);
extern float IntToFloat(int),FastAddRotations(float,float);
extern int FloatToInt(float);
extern int ref_L05_00444B20_00(int,int,void *,int);
extern void ref_L05_00444B20_01(int);
extern int g_lock_on_reticle_enabled[];
extern int g_ship_lock_threshold_alt __attribute__((sda)), g_ship_lock_duration_alt __attribute__((sda));
extern int g_ship_lock_threshold_normal __attribute__((sda)), g_ship_lock_duration_normal __attribute__((sda));
extern SoundVoices g_sound_state;
/* Draws the lock-on reticle ring over the locked target, growing as the lock completes, and plays the lock sounds (PAL: 50 Hz). */
void ship_draw_lock_on_reticle_pal(Moby *object)
{
 int point[2];
 ShipDrawVars *state=object->pvars;
 if (state->unk_14) {
 int threshold, duration;
 gfx_convert_float_pair_bias_coords(((char *)state->unk_14)+0x10,point,&point[1],0);
 if (g_lock_on_reticle_enabled[0]) {threshold=(g_ship_lock_threshold_alt*5+2)/6;duration=(g_ship_lock_duration_alt*5+2)/6;}
 else {threshold=(g_ship_lock_threshold_normal*5+2)/6;duration=(g_ship_lock_duration_normal*5+2)/6;}
 if (state->unk_1C>threshold) {
 float fraction=IntToFloat(state->unk_1C-threshold)/IntToFloat(duration);
 float fade=(1.0f-fraction)*2.0f;
 float size=fraction*5.0f+1.0f;
 unsigned char alpha;
 float x,y;
 VoicePoolRow *effect;
 if(fade>1.0f)fade=1.0f;
 alpha=FloatToInt(fade*96.0f);
 x=IntToFloat(point[0]);y=IntToFloat(point[1]);
 DrawSpriteRing(255,0,x,y,size,state->unk_27C,0,alpha);
 state->unk_27C=FastAddRotations(state->unk_27C,0.01745329424738884f);
 state->unk_18=state->unk_14;
 effect=VOICE_ROW(state->unk_270);
 if ((char *)effect->voice.moby!=object || !effect->voice.state)
 state->unk_270=ref_L05_00444B20_00(9,4,object,0xfbf);
 } else {
 float x,y;
 if(!state->unk_26C) {ref_L05_00444B20_00(8,0,object,0xfbf);state->unk_26C=1;}
 x=IntToFloat(point[0]);y=IntToFloat(point[1]);
 DrawSpriteRing(0,255,x,y,1.0f,0.0f,0,96);
 }
 } else {
 int id=state->unk_270;
 if(id!=-1) {
 VoicePoolRow *effect = VOICE_ROW(id);
 if((char *)effect->voice.moby==object && effect->voice.state)ref_L05_00444B20_01(id);
 }
 state->unk_26C=0;
 state->unk_270=-1;
 }
}
