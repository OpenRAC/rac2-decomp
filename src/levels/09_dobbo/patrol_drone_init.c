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
/* Sets up the moby's starting values, then either prepares it as a parent object or starts it at the first point of its path. */
void patrol_drone_init(Moby *moby) {
 PatrolDroneVars *vars = moby->pvars;
 moby_get_private_value_0(moby)[14] = 1;
 ((unsigned char *)vars)[0x170]=2; vars->unk_1A8=2; ((unsigned char *)vars)[0x171]=1; ((unsigned char *)vars)[0x172]=1; ((unsigned char *)vars)[0x176]=1; ((unsigned char *)vars)[0x177]=1;
 vars->unk_17C=0.016666668f; vars->unk_180=0.016666668f;
 vars->unk_184=0.004166667f; vars->unk_188=0.008333334f;
 vars->unk_18C=0.004166667f; vars->unk_190=1.0f;
 vars->unk_194=-0.25f; vars->unk_19C=0.4f;

 ((unsigned char *)vars)[0x1CC]=7; ((unsigned char *)vars)[0x1CD]=12; ((unsigned char *)vars)[0x1CE]=3; ((unsigned char *)vars)[0x1CF]=5;
 ((unsigned char *)vars)[0x1D2]=10; ((unsigned char *)vars)[0x1D3]=17; ((unsigned char *)vars)[0x1D6]=1; ((unsigned char *)vars)[0x441]=0;
 if (vars->unk_3D6==1) {
  moby->collision=0; moby->update_dist=255;
  moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
  moby_set_state(moby,5,-1);
  ((unsigned char *)vars)[0x48]=FloatToInt(17.0f); ((unsigned char *)vars)[0x4A]=FloatToInt(6.0f);
  vars->unk_424=track_count_entries(moby);
 } else {
  if (vars->unk_314==-1 || !*(int *)g_path_l09_table[vars->unk_314] || vars->unk_318==-1 || !*(int *)g_path_l09_table[vars->unk_318]) {DeleteMoby(moby);return;}
  ((unsigned char *)vars)[0x28]=3;
  qcopy_nc(moby->position,g_path_l09_table[vars->unk_314]+0x10);
  qcopy_nc(vars->unk_390,g_path_l09_table[vars->unk_318]+0x10);
  path_measure_start_followers(moby);
  vars->unk_328=1; vars->unk_43C=-1.0f;
  vars->unk_380=vars->unk_3B4=vars->unk_3B8=
  vars->unk_3BC=vars->unk_3A0=vars->unk_3A4=vars->unk_3A8=0.0f;
  vars->unk_42C=0;
  vars->unk_3CC=vars->unk_3C8=vars->unk_3C4=vars->unk_3C0=vars->unk_384=0.0f;
  vars->unk_3D0=moby->rot[2]; vars->unk_3D4=0; vars->unk_3AC=0;
  vars->unk_3E8=vars->unk_3E4=vars->unk_3D8=0.0f;
  moby_set_state(moby,1,-1);
  {VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
   if ((unsigned char *)sound_entry->voice.moby!=moby || !sound_entry->voice.state) vars->sound=PlayMobySound(g_patrol_drone_sound_primary,4,moby);
  }
 }
}
