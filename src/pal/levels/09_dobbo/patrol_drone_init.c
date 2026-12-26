#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PatrolDroneVars {
    /* 0x00 */ u8 pad_00[0x17C];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 pad_198[0x4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x8];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x168];
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0xC];
    /* 0x328 */ s16 unk_328;
    /* 0x32A */ u8 pad_32A[0x56];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ u8 pad_388[0x8];
    /* 0x390 */ f32 unk_390[4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 pad_3B0[0x4];
    /* 0x3B4 */ f32 unk_3B4;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ f32 unk_3BC;
    /* 0x3C0 */ f32 unk_3C0;
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ f32 unk_3C8;
    /* 0x3CC */ f32 unk_3CC;
    /* 0x3D0 */ f32 unk_3D0;
    /* 0x3D4 */ s16 unk_3D4;
    /* 0x3D6 */ s16 unk_3D6;
    /* 0x3D8 */ f32 unk_3D8;
    /* 0x3DC */ u8 pad_3DC[0x8];
    /* 0x3E4 */ f32 unk_3E4;
    /* 0x3E8 */ f32 unk_3E8;
    /* 0x3EC */ u8 pad_3EC[0x4];
    /* 0x3F0 */ s32 sound;
    /* 0x3F4 */ u8 pad_3F4[0x30];
    /* 0x424 */ s16 unk_424;
    /* 0x426 */ u8 pad_426[0x6];
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ u8 pad_430[0xC];
    /* 0x43C */ f32 unk_43C;
} PatrolDroneVars;

extern unsigned char *moby_get_private_value_0(unsigned char *);
extern void moby_set_state(unsigned char *, int, int);
extern int FloatToInt(float);
extern int track_count_entries(unsigned char *);
extern void DeleteMoby(unsigned char *);
extern void path_measure_start_followers(unsigned char *);
extern int PlayMobySound(void *, int, unsigned char *);
extern unsigned char *g_patrol_drone_sound_primary __attribute__((sda));
extern unsigned char *g_path_l09_table[];
extern SoundVoices g_sound_state;

/* Initializes the record channels and selects its initial track state. */
void patrol_drone_init_pal(Moby *obj) {
 PatrolDroneVars *s = obj->pvars;
 moby_get_private_value_0(obj)[14] = 1;
 ((unsigned char *)s)[0x170]=2; s->unk_1A8=2; ((unsigned char *)s)[0x171]=1; ((unsigned char *)s)[0x172]=1; ((unsigned char *)s)[0x176]=1; ((unsigned char *)s)[0x177]=1;
 s->unk_17C=0.020000001f; s->unk_180=0.020000001f;
 s->unk_184=0.006f; s->unk_188=0.012f;
 s->unk_18C=0.006f; s->unk_190=1.0f;
 s->unk_194=-0.25f; s->unk_19C=0.4f;

 ((unsigned char *)s)[0x1CC]=7; ((unsigned char *)s)[0x1CD]=12; ((unsigned char *)s)[0x1CE]=3; ((unsigned char *)s)[0x1CF]=5;
 ((unsigned char *)s)[0x1D2]=10; ((unsigned char *)s)[0x1D3]=17; ((unsigned char *)s)[0x1D6]=1; ((unsigned char *)s)[0x441]=0;
 if (s->unk_3D6==1) {
  obj->collision=0; obj->update_dist=255;
  obj->flags=(obj->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(obj,5,-1);
  ((unsigned char *)s)[0x48]=FloatToInt(17.0f); ((unsigned char *)s)[0x4A]=FloatToInt(6.0f);
  s->unk_424=track_count_entries(obj);
 } else {
  if (s->unk_314==-1 || !*(int *)g_path_l09_table[s->unk_314] || s->unk_318==-1 || !*(int *)g_path_l09_table[s->unk_318]) {DeleteMoby(obj);return;}
  ((unsigned char *)s)[0x28]=3;
  qcopy_nc(obj->position,g_path_l09_table[s->unk_314]+0x10);
  qcopy_nc(s->unk_390,g_path_l09_table[s->unk_318]+0x10);
  path_measure_start_followers(obj);
  s->unk_328=1; s->unk_43C=-1.0f;
  s->unk_380=s->unk_3B4=s->unk_3B8=
  s->unk_3BC=s->unk_3A0=s->unk_3A4=s->unk_3A8=0.0f;
  s->unk_42C=0;
  s->unk_3CC=s->unk_3C8=s->unk_3C4=s->unk_3C0=s->unk_384=0.0f;
  s->unk_3D0=obj->rot[2]; s->unk_3D4=0; s->unk_3AC=0;
  s->unk_3E8=s->unk_3E4=s->unk_3D8=0.0f;
  moby_set_state(obj,1,-1);
  {VoicePoolRow *r = VOICE_ROW(s->sound);
   if ((unsigned char *)r->voice.moby!=obj || !r->voice.state) s->sound=PlayMobySound(g_patrol_drone_sound_primary,4,obj);
  }
 }
}
