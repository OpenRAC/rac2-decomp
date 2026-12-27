#include "common.h"
#include "pvars/hero_ship.h"
#include "structs/ship_item.h"
#include "units.h"
#include "pal_frames.h"
#include "vector_math.h"
/* ship_draw_lock_on_reticle_pal, the PAL copy of ship_draw_lock_on_reticle: the same C, where the four timers are scaled for 50 Hz. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/system.h"
#include "game/audio.h"

extern void DrawSpriteRing(u8,u8,float,float,float,float,u8,u8);
extern ShipItem g_ship_items_l05[];
extern int g_ship_lock_threshold_alt __attribute__((sda)), g_ship_lock_duration_alt __attribute__((sda));
extern int g_ship_lock_threshold_normal __attribute__((sda)), g_ship_lock_duration_normal __attribute__((sda));
/* Draws the lock-on reticle ring over the locked target, growing as the lock completes, and plays the lock sounds (PAL: 50 Hz). */
void ship_draw_lock_on_reticle_pal(Moby *object)
{
 int point[2];
 HeroShipVars *state=object->pvars;
 if (state->next_target) {
 int threshold, duration;
 gfx_convert_float_pair_bias_coords(state->next_target->position,point,&point[1],0);
 if (g_ship_items_l05[SHIP_ITEM_MISSILE_2].is_active) {threshold=PAL_FRAMES(g_ship_lock_threshold_alt);duration=PAL_FRAMES(g_ship_lock_duration_alt);}
 else {threshold=PAL_FRAMES(g_ship_lock_threshold_normal);duration=PAL_FRAMES(g_ship_lock_duration_normal);}
 if (state->lock_frames>threshold) {
 float fraction=IntToFloat(state->lock_frames-threshold)/IntToFloat(duration);
 float fade=(1.0f-fraction)*2.0f;
 float size=fraction*5.0f+1.0f;
 unsigned char alpha;
 float x,y;
 VoicePoolRow *effect;
 if(fade>1.0f)fade=1.0f;
 alpha=FloatToInt(fade*96.0f);
 x=IntToFloat(point[0]);y=IntToFloat(point[1]);
 DrawSpriteRing(255,0,x,y,size,state->reticle_angle,0,alpha);
 state->reticle_angle=FastAddRotations(state->reticle_angle,DEG(1));
 state->target=state->next_target;
 effect=VOICE_ROW(state->lock_voice);
 if ((char *)effect->voice.moby!=object || !effect->voice.state)
 state->lock_voice=snd_play_from_class_bank(9,4,object,0xfbf);
 } else {
 float x,y;
 if(!state->lock_sound_played) {snd_play_from_class_bank(8,0,object,0xfbf);state->lock_sound_played=1;}
 x=IntToFloat(point[0]);y=IntToFloat(point[1]);
 DrawSpriteRing(0,255,x,y,1.0f,0.0f,0,96);
 }
 } else {
 int id=state->lock_voice;
 if(id!=-1) {
 VoicePoolRow *effect = VOICE_ROW(id);
 if((char *)effect->voice.moby==object && effect->voice.state)snd_stop_voice(id);
 }
 state->lock_sound_played=0;
 state->lock_voice=-1;
 }
}
