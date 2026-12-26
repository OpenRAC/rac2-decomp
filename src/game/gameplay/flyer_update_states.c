#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoverEnemy3Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x2C];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1F];
    /* 0x68 */ u8 unk_68;
    /* 0x69 */ u8 pad_69[0x1];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x25];
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 pad_91[0x4];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 pad_96[0x6];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ u8 pad_B8[0x4];
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x4];
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ u8 pad_CC[0xC];
    /* 0xD8 */ f32 unk_D8;
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x1C];
    /* 0xFC */ s32 unk_FC;
    /* 0x100 */ u8 pad_100[0x30];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0x18];
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 pad_164[0x4];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 pad_16C[0xB4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0x8];
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ u8 unk_250;
    /* 0x251 */ u8 unk_251;
    /* 0x252 */ u8 unk_252;
    /* 0x253 */ u8 pad_253[0x1D];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 pad_274[0x18];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ f32 unk_294;
    /* 0x298 */ u8 pad_298[0x24];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad_2D0[0x8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0xC];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x30];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x20];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ u8 pad_374[0x8];
    /* 0x37C */ s32 unk_37C;
} HoverEnemy3Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct GroupPickVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ u8 pad_34[0x31C];
    /* 0x350 */ s32 unk_350;
} GroupPickVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ThreePartVars {
    /* 0x00 */ u8 pad_00[0x270];
    /* 0x270 */ void *unk_270;
    /* 0x274 */ void *unk_274;
    /* 0x278 */ void *unk_278;
} ThreePartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct GfxRecordVars {
    /* 0x00 */ u8 pad_00[0x278];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
} GfxRecordVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SparkSpawn3Vars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} SparkSpawn3Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct Spark2Vars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} Spark2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawn4Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 size;
} PartSpawn4Vars;

extern int g_spark_slot_pool MACRO_ADDR;
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern void vec_clear_128(void *), gravity_get_dir_at_object(void *, void *, int);
extern char *moby_get_private_value_0(void *);
extern void FastVecAdd(void *, void *, void *);
extern int FloatToInt(float), math_random_int_range(int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_set_state(void *, int, int), anim_start_blended(void *, int, int, int);
extern float g_coll_ground_height;

typedef int Quadword __attribute__((mode(TI)));
extern u8 g_sound_state[];

extern char g_default_effect_vector[16] MACRO_ADDR;
extern char g_str_hover_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void gfx_register_overlay_draw_callback(void (*)(char *), char *);
extern int fast_dec_word_timer(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits(void *, int, int);
extern int math_random_int_below(int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step(void *, float);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hover_enemy_update_body_group(char *);
extern void hover_enemy_draw_effects(Moby *);
extern void hover_enemy_tick_timers(Moby *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby(char *, void *, void *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* One of the twelve 0xA0-byte records at *D_001B2758 that func_0031DEE8 steps for their
   owner: the boot counterpart of the level records func_L00_003BBB68 updates. */
typedef struct {
    float out0[4];          /* 0x00: ang0 through the two angle helpers, times amp0 */
    float out1[4];          /* 0x10: the same for ang1 */
    float start[4];         /* 0x20: copied from the owner's position each frame */
    float pos[4];           /* 0x30: follows the target */
    float ang0[3];          /* 0x40 */
    float rate0[3];         /* 0x4C */
    float amp0[3];          /* 0x58 */
    float ang1[3];          /* 0x64 */
    float rate1[3];         /* 0x70 */
    float amp1[3];          /* 0x7C */
    int life;               /* 0x88: timer, frees the record when it expires */
    char *owner;            /* 0x8C */
    char *target;           /* 0x90 */
    int time;               /* 0x94: timer, also counts the approach */
    int duration;           /* 0x98 */
    int hit;                /* 0x9C */
} Slot;

/* The 0xE0-byte class records; D_00139568 maps a class number to its record. */
typedef struct {
    char pad_00[0x74];
    float damage;
    char pad_78[0xE0 - 0x78];
} Class;

extern unsigned char g_item_slot_to_record[];
extern Class g_weapon_table[];
extern float FastAddRotations(float angle, float step);
extern float FastCos(float angle);
extern float FastSin(float angle);
extern float IntToFloat(int ticks);
extern int fast_dec_word_timer(void *timer);
extern void lerp_vector(void *out, void *from, void *to, float t);
extern void make_hit_descriptor(void *packet, char *owner, int flags, void *direction, float amount);
extern void QueueMobyImpact(char *target, void *packet);
extern void part_spawn_hit_sparks(void *pos, int count, int mode);
extern int StartAttachedEffect(char *target, int kind, int value);

extern char F669d6320_D_001BAFC0[];

extern void F669d6320_FUN_00282F20(void *out, void *in, float scale);

extern void F669d6320_FUN_00282CC0(void *out, void *in1, void *in2);

extern int F669d6320_FUN_002761F8(void *a, void *b, int mode, void *self, int flag);

extern void F669d6320_FUN_00282D30(void *out, void *in, float scale);

extern void F2c74c194_FUN_00282D30(char *dst, char *src, float scale);

extern void F5a19df7a_FUN_002FC560(unsigned int a, unsigned long b);

extern void F5a19df7a_FUN_0031E2A0(char *p);

extern void F5a19df7a_FUN_0031E560(char *p);

extern s32 F5a19df7a_FUN_002A7820(int a, int b);

extern float F5a19df7a_FUN_002A7940(void);

extern void F5a19df7a_FUN_0031EB00(char *a, int b, float e, char *c, float f, int d, int g);

extern void Fc936841d_FUN_00282CF0(char *local, char *first, char *second);

extern void Fc936841d_FUN_00282CC0(char *target, char *first, char *local);

#ifndef RAC2_T_VEC16_FC936841D
#define RAC2_T_VEC16_FC936841D
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec16;
#endif

/* The four 16-byte blocks the record carries and scales. */
#ifndef RAC2_T_BLOCK_0031A340
#define RAC2_T_BLOCK_0031A340
typedef struct {
    float q[4];
} Block;
#endif

/* The 240-byte record func_0031A340 builds: a scaled matrix, a colour, the
   looked-up handle, the fixed fields and the two computed vectors. */
#ifndef RAC2_T_LOC_0031A340
#define RAC2_T_LOC_0031A340
typedef struct {
    Block b0;
    Block b1;
    Block b2;
    Block b3;
    int k0;
    int k1;
    int k2;
    int k3;
    int z80;
    int z84;
    int z88;
    float f92;
    float f96;
    int z100;
    float f104;
    float f108;
    long long v112;
    long long v120;
    long long v128;
    long long v136;
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float v192;
    float v196;
    float v200;
    float v204;
    float v208;
    float f212;
    float f216;
    float v220;
    float e0;
    float e1;
    float e2;
    float e3;
} Loc;
#endif

/* The state block whose +0x140 holds the position the record is built around. */
#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
typedef struct {
    char pad_000[0x140];
    float pos[3];
} State;
#endif

extern State g_active_camera;

extern void mat_build_rotation_from_angles(void *, float *);

extern int flyer_init_check_death(char *);
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void snd_stop_voice(int);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern int PlayMobySound(int, int, void *);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern void func_002A677C(void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void flyer_tick_timers(Moby *);
extern unsigned char g_sound_state[];
extern char *g_path_table[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");
/* Updates the flying enemy each frame: handles its moods, rises, follows its path and attacks. */
void flyer_update_states(char *self)
{
    char *vars = *(char **)(self + 0x68);
    int flags, n, i;
    char *sound, *path;
    float target[4], delta[4];
    float f, height, savedHeight;
    /* Written out here and at the end of state 3, not shared through a label: cross-jumping
       merges the two after sched1, which has to see func_0029F338 in the same block as the
       explosion's calls for it to set a3..t3 up before a0..a2. */
    if (flyer_init_check_death(self)) {
        DeleteMoby(self);
        return;
    }
    switch (*(unsigned char *)(self + 0x95)) {
    case 0:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.006666667f,0.06666667f,0.8377582f,0.8377582f);
        if (*(int *)(vars + 0x258)==1 && fast_dec_word_timer(vars+0x2A4) && *(int *)(vars + 0x2AC)) {
            if (*(int *)(vars + 0x294)==-1) {
                moby_set_state(self,6,2);
                *(float *)(self + 0x18)=*(float *)(vars + 0x28C);
                if (*(unsigned char *)(self + 0x43)!=2) anim_start_blended(self,2,0,5);
            } else moby_set_state(self,4,2);
        } else if (*(short *)(vars + 0x276)) {
            moby_set_state(self,3,1);
            *(short *)(vars + 0x276)=0;
            if (*(short *)(vars + 0x270)<300) *(short *)(vars + 0x270)=math_random_int_range(480,600);
        }
        *(float *)(self + 0xF8)=FastAddRotations(*(float *)(self + 0xF8),0.03490659f);
        break;
    case 1:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.006666667f,0.06666667f,0.8377582f,0.8377582f);
        if ((*(int *)(vars + 0x258)==1 || *(int *)(vars + 0x25C)==1) && *(int *)(vars + 0x2AC)) {
            if (*(int *)(vars + 0x294)!=-1) moby_set_state(self,4,2);
            else {
                moby_set_state(self,6,2);
                *(float *)(self + 0x18)=*(float *)(vars + 0x28C);
                if (*(unsigned char *)(self + 0x43)!=2) anim_start_blended(self,2,0,5);
            }
        }
        *(float *)(self + 0xF8)=FastAddRotations(*(float *)(self + 0xF8),0.03490659f);
        break;
    case 2:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.006666667f,0.06666667f,0.8377582f,0.8377582f);
        if (*(int *)(vars + 0x258)!=1 && *(int *)(vars + 0x25C)!=1 && *(unsigned char *)(self + 0x20)!=4) {
            moby_set_state(self,1,1);
            if (*(unsigned char *)(self + 0x43)) anim_start_blended(self,0,0,20);
            *(short *)(vars + 0x270)=math_random_int_range(580,600);
        }
        break;
    case 3:
        flags=moby_dispatch_action_by_kind(self,vars+0x60);
        if (flags&1) {
            n=*(int *)(vars + 0x2A8);
            if (n!=-1) {
                sound=(char *)g_sound_state+n*0x70;
                if (*(char **)(sound + 0x88)==self && *(unsigned char *)(sound + 0x74)) snd_stop_voice(n);
            }
            *(int *)(vars + 0x2A8)=-1;
            SpawnExplosion(self+0x10,0,0,0,0,20,45,1,0.3f,20.0f,1,0,0,0);
            PlayMobySound(0,0,self);
            SetDeathBits(self,0,3);
            DeleteMoby(self);
            return;
        }
        if (flags&2) {
            if (*(int *)(vars + 0x258)==1 || *(int *)(vars + 0x25C)==1) {
                moby_set_state(self,5,2);
                if (*(unsigned char *)(self + 0x43)) anim_start_blended(self,0,0,5);
                if (*(int *)(vars + 0x294)!=-1) moby_set_state(self,4,2);
            } else {
                moby_set_state(self,3,1);
                *(short *)(vars + 0x270)=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (*(unsigned char *)(self + 0x20)) {
    case 1:
        if (*(unsigned short *)(self + 0x96)>=26) {
            if (*(unsigned char *)(self + 0x43)) anim_start_blended(self,0,0,5);
            moby_set_state(self,2,-1);
            *(float *)(self + 0x18)=*(float *)(vars + 0x28C);
        } else {
            f=FastSin((float)*(unsigned short *)(self + 0x96)*0.12566361f)*0.02f;
            if (*(float *)(self + 0x18)>*(float *)(vars + 0x28C)) *(float *)(self + 0x18)-=f;
            else *(float *)(self + 0x18)+=f;
        }
        break;
    case 4:
        path=g_path_table[*(int *)(vars + 0x294)];
        if (*(int *)(vars + 0x298)>=*(int *)(path + 0)) {
            *(int *)(vars + 0x294)=-1;
            *(float *)(vars + 0x28C)=coll_probe_ground_height_below(self+0x10,0,0.5f)+0.5f;
            moby_set_state(self,5,-1);
        } else {
            qcopy(target,path+0x10+*(int *)(vars + 0x298)*16);
            FastVecSub(delta,target,self+0x10);
            vec_scale_to_length(delta,delta,*(float *)(vars + 0x1C0));
            FastVecAdd(self+0x10,self+0x10,delta);
            if (vec_distance_xy(self+0x10,target)<0.5f) (*(int *)(vars + 0x298))++;
            if (*(int *)(vars + 0x298)>=*(int *)(path + 0)-6 && *(float *)(vars + 0x1C0)>=0.10000001f)
                *(float *)(vars + 0x1C0)-=0.0022222223f;
            height=coll_probe_ground_height_below(self+0x10,0,0.5f)+0.5f;
            if (*(float *)(self + 0x18)<height) *(float *)(self + 0x18)=height;
            *(float *)(vars + 0x28C)=*(float *)(self + 0x18);
            func_002A677C(self);
        }
        *(float *)(self + 0xF8)=FastAddRotations(*(float *)(self + 0xF8),0.03490659f);
        break;
    case 5:
        savedHeight=*(float *)(self + 0x18);
        moby_turn_toward_target_and_step(self,vars+0x230,*(float *)(vars + 0x290));
        *(float *)(self + 0x18)=savedHeight;
        if (vec_distance_xy(self+0x10,*(char **)(vars + 0x240)+0x10)<1.3f) moby_set_state(self,7,-1);
        *(float *)(self + 0xF8)=FastAddRotations(*(float *)(self + 0xF8),0.03490659f);
        break;
    case 6:
        if (*(unsigned char *)(self + 0x60)&2) {
            if (*(unsigned char *)(self + 0x43)!=3) anim_start_blended(self,3,0,5);
            changeMode3173Six(self,8,-1);
        }
        break;
    case 8:
        height=1.75f;
        *(float *)(self + 0x48)=height;
        for (i=0;i<4;i++) coll_test_hit_at_bone(self,i,0.17f,*(float *)(vars + 0x2B0),1,1.0f,0,1,0);
        if (g_hero.damage_source_moby==self) moby_set_state(self,9,-1);
        if (vec_distance_xy(self+0x10,*(char **)(vars + 0x240)+0x10)>1.3f && (float)*(unsigned short *)(self + 0x96)>120.0f) {
            if (*(unsigned char *)(self + 0x43)) anim_start_blended(self,0,0,15);
            moby_set_state(self,5,-1);
            *(float *)(self + 0x48)=1.0f;
        }
        break;
    case 9:
        if ((float)*(unsigned short *)(self + 0x96)>20.0f) {
            moby_set_state(self,10,-1);
            if (*(unsigned char *)(self + 0x43)!=4) anim_start_blended(self,4,0,5);
            *(float *)(self + 0x48)=1.0f;
        }
        break;
    case 10:
        if (*(unsigned char *)(self + 0x60)&2) {
            if (*(unsigned char *)(self + 0x43)) anim_start_blended(self,0,0,15);
            moby_set_state(self,5,-1);
        }
        break;
    case 7:
        if (*(unsigned short *)(self + 0x96)>=30) {
            moby_set_state(self,6,-1);
            if (*(unsigned char *)(self + 0x43)!=1) anim_start_blended(self,1,0,2);
            *(float *)(self + 0x48)=1.0f;
        }
        break;
    }
    if (*(unsigned char *)(self + 0x20)!=4 && *(unsigned char *)(self + 0x95)==2 && *(float *)(self + 0x18)<*(float *)(vars + 0x28C)) *(float *)(self + 0x18)=*(float *)(vars + 0x28C);
    flyer_tick_timers(self);
}

extern void flyer_alert_group(void *);

/* Called when the enemy dies: wakes up its group mates. */
void flyer_alert_group_on_death(void *object) {
    flyer_alert_group(object);
}

extern void gfx_update_color_fade(char *, char *);
extern int FastDecTimer(void *);
extern void math_update_wrapped_angle_offset(char *, float, float, char *, float, char *);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* Runs the enemy's small timers and counts the frames it has been in this state. */
void flyer_tick_timers(Moby *object)
{
    char *data = object->pvars;
    gfx_update_color_fade(object, data + 0x50);
    FastDecTimer(data + 0x270);
    if (FastDecTimer(data + 0x272)) {
        math_update_wrapped_angle_offset(object, 0.1f, 0.08726647496223449707f, data + 0x27C, -1.0f, data + 0x280);
        moby_scale_owner_words_by_angles(0.13962635397911071777f, 0.026179943233728408813f, object, data + 0x284, 0.026179943233728408813f, data + 0x288);
    }
    if (object->state_time <= 65534)
        (object->state_time)++;
}

/* func_00318340 is in 00318340.c. */
/* func_00319780 is in 00319780-g8.c. */

/* Sets up the hovering enemy the first time it runs: speeds, sizes, start position and first animation. */
void hover_enemy_init(Moby *self)
{
    HoverEnemy3Vars *d = self->pvars;
    d->unk_68 = FloatToInt(15.0f);
    d->unk_6A = FloatToInt(12.0f);
    self->scale *= 1.1f;
    self->flags |= 0x8100;
    d->unk_18 = &d->unk_130;
    d->unk_48=3;
    d->unk_90=17;
    d->unk_C8=4;
    d->unk_FC=d->unk_270;
    d->unk_95=13;
    d->unk_DC=0.30000001192092896f;
    d->unk_D8=0.05000000074505806f;
    d->unk_A0=0.06666667014360428f;
    d->unk_A4=0.004166666883975267f;
    d->unk_A8=0.008333333767950535f;
    d->unk_B0=0.5f;
    d->unk_B4=0.5f;
    d->unk_BC=0.4000000059604645f;
    d->unk_9C=0.10000000894069672f;
    if ((float)d->unk_2E8>0.0f) d->unk_C0=(float)d->unk_2E8;
    d->unk_15C=0.0f;
    d->unk_140=12.56637191772461f;
    d->unk_130=0.800000011920929f;
    d->unk_134=0.5f;
    d->unk_138=0.4f;
    d->unk_13C=0.4000000059604645f;
    d->unk_160=0.523598849773407f;
    d->unk_168|=5;
    moby_set_controller_speed_limits(self,0.0033333334140479565f,0.10000000894069672f,0.0011635529808700085f,0.10471977293491364f);
    qcopy(d->unk_220,self->position);
    d->unk_230=1.0f;
    d->unk_23C=3.0f;
    d->unk_240=10.0f;
    d->unk_2D8=math_random_int_range(120,700);
    d->unk_294*=0.01745329424738884f;
    d->unk_250=176;
    d->unk_251=128;
    d->unk_252=64;
    d->unk_2C4=1;
    d->unk_2BC=0.0f;
    d->unk_2C0=0;
    qcopy(d->unk_340,self->position);
    d->unk_290=0.0f;
    d->unk_2C8=0;
    d->unk_2CC=0;
    d->unk_37C=0;
    moby_transform_joint_to_world(self,0,d->unk_2F0);
    qcopy(d->unk_300,d->unk_2F0);
    d->unk_2F0[2]+=20.0f;
    if (CollLine(d->unk_300,d->unk_2F0,0,self,0))
        d->unk_2F0[2]=g_coll_ground_height;
    d->unk_168|=4;
    self->flags|=0x100;
    d->unk_140=12.56637191772461f;
    d->unk_168|=1;
    if (d->unk_28C==0) {
        if (d->unk_370!=-1) {
            moby_set_state(self,15,3);
            if (self->next_seq!=7) anim_start_blended(self,7,0,0);
        } else {
            moby_set_state(self,1,0);
            if (self->next_seq!=0) anim_start_blended(self,0,0,0);
        }
    } else {
        moby_set_state(self,3,1);
        if (self->next_seq!=11) anim_start_blended(self,11,0,0);
    }
}

extern void gfx_update_color_fade(char *, char *);
extern int FastDecTimer(void *);
extern void value_set_and_smooth(char *, char *, int, int, float);

/* Runs the hovering enemy's timers and counts its frames. */
void hover_enemy_tick_timers(Moby *object)
{
    char *data = object->pvars;
    gfx_update_color_fade(object, data + 0x70);
    FastDecTimer(data + 0x280);
    FastDecTimer(data + 0x282);
    if (object->state_time < 65535)
        (object->state_time)++;
    value_set_and_smooth(object, data + 0x380, 5, 1, 2.0f);
}

extern void gfx_draw_beam_between_points(char *);
extern void gfx_draw_facing_glow_quad(char *, char *, float, int, int, int);

/* Draws the glow effects of the hovering enemy. */
void hover_enemy_draw_effects(Moby *object)
{
    char *data = object->pvars;
    int mode = object->state;
    if (mode == 12 || mode == 14 || mode == 16 || mode == 13 || object->behavior == 1)
        gfx_draw_beam_between_points(object);
    gfx_draw_facing_glow_quad(object, data + 0x310, 0.125f, 0x36F6, 0x20000000, 0x20000000);
    gfx_draw_facing_glow_quad(object, data + 0x320, 0.15f, 0x1050B0, 0x30000000, 0x20000000);
    gfx_draw_facing_glow_quad(object, data + 0x330, 0.15f, 0x1050B0, 0x10000000, 0x30000000);
}

extern void gfx_fill_quad_from_template(void *record);
extern long long func_0027C878_1(int id);
extern float fast_arc_tan(float x, float y);
extern float vec_distance_xy(void *a, void *b);
extern float math_random_angle(void);
extern void euler_to_matrix(void *dst, void *src);
extern void FastVecSub(void *dst, void *a, void *b);
extern void vec_scale_to_length(void *dst, void *src, float scale);
extern void FastVecScale(void *dst, void *src, float scale);
extern void draw_world_quad(void *dst, void *src, int flag);

/* Builds the 240-byte record around a position: the looked-up handle, the colour
   of the object, the position the object sits at and the scaled matrix it keeps.
   The first argument is not read. */
void gfx_draw_facing_glow_quad(char *unused, char *p1, float scale, int col0, int col1, int col2)
{
    Loc local;
    float x;

    gfx_fill_quad_from_template(&local);
    local.v120 = func_0027C878_1(11);
    local.k3 = col0 + col1;
    local.k2 = col0 + col1;
    local.k1 = col0 + col1;
    local.k0 = col0 + col1;
    local.v136 = 0x0000008000000048LL;
    local.v220 = 0.0f;
    local.f216 = fast_arc_tan(g_active_camera.pos[0] - *(float *)p1,
                                g_active_camera.pos[1] - *(float *)(p1 + 4));
    x = fast_arc_tan(vec_distance_xy(p1, &g_active_camera.pos),
                      g_active_camera.pos[2] - *(float *)(p1 + 8));
    local.f212 = -x;
    local.v208 = math_random_angle();
    euler_to_matrix(&local.m00, &local.v208);
    FastVecSub(&local.e0, &g_active_camera.pos, p1);
    vec_scale_to_length(&local.e0, &local.e0, 0.5f);
    local.v192 = *(float *)p1 + local.e0;
    local.v196 = *(float *)(p1 + 4) + local.e1;
    local.v200 = *(float *)(p1 + 8) + local.e2;
    local.v204 = 1.0f;
    FastVecScale(&local.b0, &local.b0, scale);
    FastVecScale(&local.b1, &local.b1, scale);
    FastVecScale(&local.b2, &local.b2, scale);
    FastVecScale(&local.b3, &local.b3, scale);
    draw_world_quad(&local, &local.m00, 0);
    local.k3 = col0 + col2;
    local.k2 = col0 + col2;
    local.k1 = col0 + col2;
    local.k0 = col0 + col2;
    FastVecScale(&local.b0, &local.b0, 0.5f);
    FastVecScale(&local.b1, &local.b1, 0.5f);
    FastVecScale(&local.b2, &local.b2, 0.5f);
    FastVecScale(&local.b3, &local.b3, 0.5f);
    draw_world_quad(&local, &local.m00, 0);
}

/* Tells whether the object belongs to a group. */
int group_is_moby_member(unsigned char *object) {
    return object[0x21] != 255;
}


extern short *g_moby_group_lists[];
extern u8 *g_moby_pool_start MACRO_ADDR;
extern float fast_vec_dist(void *, void *);

/* Picks the nearest live moby on the object's list (skipping 0x9B4 ones) that is closer than
   the hero, and records it as the object's target. */
void group_pick_nearest_target(Moby *self)
{
    GroupPickVars *vars = self->pvars;
    short *list;
    Moby *moby;
    float best;

    best = fast_vec_dist(self->position, g_hero.motion.pos);
    if (self->group == 0xFF && g_moby_group_lists[self->group] == 0 && vars->unk_350 == 0)
        return;
    list = g_moby_group_lists[self->group];
    do {
        moby = g_moby_pool_start + ((*list & 0x7FFF) << 8);
        if ((s8)moby->state >= 0 && moby->oclass != 0x9B4 /* moby class 2484 */) {
            if (fast_vec_dist(self->position, moby->position) < best) {
                vars->unk_30 = moby;
                best = fast_vec_dist(self->position, moby->position);
            }
        }
    } while (*list++ >= 0);
}


/* Works out which way to push the object, away from a wall if one is just ahead. */
void moby_compute_push_direction(char *self, char *out_dir, int flip)
{
    float a[4];
    float b[4];

    F669d6320_FUN_00282F20(a, self + 224, 0.1f);
    F669d6320_FUN_00282F20(b, self + 224, -3.0f);
    F669d6320_FUN_00282CC0(a, a, self + 16);
    F669d6320_FUN_00282CC0(b, b, self + 16);

    if (F669d6320_FUN_002761F8(a, b, 2, self, 0))
        F669d6320_FUN_00282F20(out_dir, F669d6320_D_001BAFC0, 1.0f);
    else
        F669d6320_FUN_00282F20(out_dir, self + 224, -1.0f);

    if (flip == 0)
        F669d6320_FUN_00282D30(out_dir, out_dir, -1.0f);
}

extern void FastVecSub(void *, void *, void *);
extern unsigned int moby_get_motion_params(unsigned int);
extern float moby_turn_toward_direction(void *, unsigned int, void *, int);

/* func_0031AAB0 is matched in 0031AAB0.c. */


/* Gets the movement settings the object keeps in its private data. */
unsigned int moby_get_motion_params(unsigned int moby)
{
    unsigned int vars;
    unsigned int result;

    vars = *(unsigned int *)(moby + 0x68);
    result = *(unsigned int *)(vars + 0x18);
    return result;
}

/* func_0031AB18 is defined in 0031AB18-zero-ti.c. */


/* func_0031BCC8 is in 0031BCC8-g8.c. */

/* func_0031C498 is in 0031C498.c. */

extern void gfx_draw_beam_quad_between_points(char *);
extern void gfx_draw_facing_glow_flare(char *, char *, int, int, int, float);
extern void gfx_draw_facing_glow_two_textures(char *, char *, float, int, int);

/* Refresh the auxiliary state for modes 4, 5, 10 or flag 2, then issue
   three calls with the embedded vectors and three with the referenced vectors. */
/* Draws the glow effects of the hovering enemy and its three parts. */
void three_part_turret_draw_effects(Moby *self)
{
    ThreePartVars *data = self->pvars;
    unsigned char mode = (s8)self->state;

    if (mode == 4 || mode == 5 || (unsigned char)(s8)self->behavior == 2 || mode == 10)
        gfx_draw_beam_quad_between_points(self);

    gfx_draw_facing_glow_flare(self, (char *)data + 0x370, 0x41DE, 0x10000000, 0x20000000, 0.125f);
    gfx_draw_facing_glow_flare(self, (char *)data + 0x380, 0x00800000, 0x10000000, 0x30000000, 0.125f);
    gfx_draw_facing_glow_flare(self, (char *)data + 0x390, 0x00800000, 0x10000000, 0x30000000, 0.125f);

    gfx_draw_facing_glow_two_textures(self, ((char *)data->unk_270) + 0x10, 0.075f, 0x204080, 0x204080);
    gfx_draw_facing_glow_two_textures(self, ((char *)data->unk_274) + 0x10, 0.075f, 0x204080, 0x204080);
    gfx_draw_facing_glow_two_textures(self, ((char *)data->unk_278) + 0x10, 0.075f, 0x204080, 0x204080);
}

/* Resets a draw packet to a large square (size 2) with white colour. */
void gfx_init_large_quad_packet(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -2.0f;
    *(float *)(packet + 24) = 2.0f;
    *(float *)(packet + 40) = -2.0f;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 4) = -2.0f;
    *(float *)(packet + 36) = 2.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -2.0f;
    *(float *)(packet + 52) = 2.0f;
    *(float *)(packet + 60) = 1.0f;
}


/* func_0031CB78 is in its own unit: func_0031C7A0 has different placements. */

/* func_0031CDF8 is defined in 0031CDF8.c. */

/* Saves the current position as the newest point of the trail behind the object. */
void gfx_record_trail_point(Moby *moby) {
    GfxRecordVars *state = moby->pvars;

    state->unk_288 = 0;
    state->unk_284 = (state->unk_284 + 1) % 4;
    if (state->unk_280 < 4)
        (state->unk_280)++;
    mat_build_rotation_from_angles((char *)state + (state->unk_284 * 16 + 0x4A0), moby->rot);
    qcopy((char *)state + state->unk_284 * 16 + 0x3A0,
          (char *)(state->unk_278 + 0x10));
}


/* func_0031D308 is in the -G8 sibling. */

/* func_0031D3E0 is in 0031D3E0.c. */

/* func_0031D588 is in 0031D588-g8.c. */


/* Starts a new spark on a free slot, flying toward the target with random spin and speed. */
void spark_spawn_targeted(Moby *self, char *target, int count)
{
    int pool = g_spark_slot_pool;
    char *position = self->position;
    char *target_position = target + 0x10;
    SparkSpawn3Vars *data = self->pvars;
    char *p;
    char *info;
    float v[4];
    int i;
    for (i = 0; i < 12; i++) {
        p = (char *)(pool + i * 0xA0);
        if (*(int *)(p + 0x8C) == 0) {
            *(char **)(p + 0x8C) = self;
            (data->unk_1C)++;
            qcopy(p + 0x20, position);
            *(float *)(p + 64) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 68) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 72) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 100) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 104) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 108) = math_random_float_range(-3.14159274101257324219f, 3.14159274101257324219f);
            *(float *)(p + 76) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 80) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 84) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 112) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 116) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 120) = math_random_signed_float_range(0.001f, 0.05f);
            *(float *)(p + 88) = math_random_float_range(3.25f, 6.75f);
            *(float *)(p + 92) = math_random_float_range(3.25f, 6.75f);
            *(float *)(p + 96) = math_random_float_range(3.25f, 6.75f);
            *(float *)(p + 124) = math_random_float_range(1.25f, 4.75f);
            *(float *)(p + 128) = math_random_float_range(1.25f, 4.75f);
            *(float *)(p + 132) = math_random_float_range(1.25f, 4.75f);
            vec_clear_128(p);
            vec_clear_128(p + 0x10);
            *(int *)(p + 0x94) = count;
            *(int *)(p + 0x98) = count;
            *(char **)(p + 0x90) = target;
            *(int *)(p + 0x9C) = 0;
            *(int *)(p + 0x88) = 20;
            info = moby_get_private_value_0(target);
            if (info) {
                gravity_get_dir_at_object(target, v, 1);
                FastVecScale(v, v, *(float *)(info + 0x10));
                FastVecAdd(p + 0x30, v, target + 0x10);
            } else {
                qcopy(p + 0x30, target_position);
            }
            break;
        }
    }
}

/* Returns the weapon table record at the given index. */
static inline Class *Class31DEE8At(int index)
{
    return &g_weapon_table[index];
}

/* Steps every record the owner holds: refreshes its start from the owner, advances the two
   angle triples (faster while the approach timer runs), and while it has a target moves its
   position towards it. When the approach timer expires and the target is still live, it
   sends one hit packet (func_002A8C00/func_002A8E20) and marks the record; when the life
   timer expires the record is released and the owner's count drops. */
void spark_update_targeted(Moby *owner)
{
    float v[4];
    struct {
        char pad_00[0x18];
        unsigned char kind;
        unsigned char mode;
        short id;
        char pad_1c[0x14];
    } packet;
    Spark2Vars *ctx = owner->pvars;
    Slot *slot;
    char *other;
    float ratio;
    float damage;
    float boost = 100.0f;
    int i;

    for (i = 0; i < 12; i++) {
        if (((Slot *)g_spark_slot_pool)[i].owner != owner)
            continue;
        slot = &((Slot *)g_spark_slot_pool)[i];
        qcopy(slot->start, owner->position);
        if (slot->time) {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0] * boost);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1] * boost);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2] * boost);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0] * boost);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1] * boost);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2] * boost);
        } else {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0]);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1]);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2]);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0]);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1]);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2]);
        }
        slot->out0[0] = FastCos(slot->ang0[0]) * slot->amp0[0];
        slot->out0[1] = FastSin(slot->ang0[1]) * slot->amp0[1];
        slot->out0[2] = -FastSin(slot->ang0[2]) * slot->amp0[2];
        slot->out1[0] = FastCos(slot->ang1[0]) * slot->amp1[0];
        slot->out1[1] = FastSin(slot->ang1[1]) * slot->amp1[1];
        slot->out1[2] = -FastSin(slot->ang1[2]) * slot->amp1[2];
        if (slot->target) {
            other = moby_get_private_value_0(slot->target);
            if (other) {
                gravity_get_dir_at_object(slot->target, v, 1);
                FastVecScale(v, v, *(float *)(other + 0x10));
                FastVecAdd(slot->pos, v, slot->target + 0x10);
            } else {
                qcopy(slot->pos, slot->target + 0x10);
            }
            ratio = IntToFloat(slot->time);
            ratio /= IntToFloat(slot->duration);
            lerp_vector(slot->pos, slot->start, slot->pos, 1.0f - ratio);
        }
        if (!fast_dec_word_timer(&slot->time))
            continue;
        if (*(int *)(slot->target + 0x98) && !slot->hit) {
            FastVecSub(v, slot->pos, slot->start);
            vec_scale_to_length(v, v, 0.033333335f);
            damage = Class31DEE8At(g_item_slot_to_record[0x1C])->damage;
            make_hit_descriptor(&packet, owner, 0x210000, v, damage);
            packet.kind = 1;
            packet.mode = 3;
            packet.id = owner->oclass;
            QueueMobyImpact(slot->target, &packet);
            slot->hit = 1;
            part_spawn_hit_sparks(slot->pos, 10, 1);
            StartAttachedEffect(slot->target, 28, (int)owner->parent);
        }
        if (fast_dec_word_timer(&slot->life)) {
            slot->owner = 0;
            --ctx->unk_1C;
        }
    }
}

/* func_0031E3A8 is defined in 0031E3A8-update.c. */


/* func_0031E560 is defined in 0031E560-dbg.c (-g). */



/* Resets a draw packet to a small square (size 1) with white colour. */
void gfx_init_small_quad_packet(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -1.0f;
    *(float *)(packet + 24) = 1.0f;
    *(float *)(packet + 40) = -1.0f;
    *(float *)(packet + 56) = 1.0f;
    *(float *)(packet + 4) = -1.0f;
    *(float *)(packet + 36) = 1.0f;
    *(float *)(packet + 52) = 1.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 280993940374112LL;
    *(float *)(packet + 20) = -1.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* Finds a point along a smooth curve between two points, given by how far along it is (0 to 1). */
void math_interpolate_cubic_curve(float *out, float *start, float *end, float *before_start, float *after_end, float fraction)
{
    float fraction_sq, fraction_cubed, square_coef, cubic_coef, linear_coef;
    if (fraction == 0.0f) { qcopy(out, start); return; }
    if (fraction == 1.0f) { qcopy(out, end); return; }
    fraction_sq = fraction*fraction;
    fraction_cubed = fraction_sq*fraction;
    cubic_coef = after_end[0]-end[0]-(before_start[0]-start[0]); square_coef = before_start[0]-start[0]-cubic_coef; linear_coef = end[0]-before_start[0];
    out[0] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[0];
    cubic_coef = after_end[1]-end[1]-(before_start[1]-start[1]); square_coef = before_start[1]-start[1]-cubic_coef; linear_coef = end[1]-before_start[1];
    out[1] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[1];
    cubic_coef = after_end[2]-end[2]-(before_start[2]-start[2]); square_coef = before_start[2]-start[2]-cubic_coef; linear_coef = end[2]-before_start[2];
    out[2] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[2];
    out[3] = 0.0f;
}

/* Scales all four corners of a draw packet. */
void gfx_scale_quad_corners(char *packet, float scale)
{
    F2c74c194_FUN_00282D30(packet, packet, scale);
    F2c74c194_FUN_00282D30(packet + 16, packet + 16, scale);
    F2c74c194_FUN_00282D30(packet + 32, packet + 32, scale);
    F2c74c194_FUN_00282D30(packet + 48, packet + 48, scale);
}

/* Draws the glow of a flying shot: four sprites of different colors and sizes at the moby's
   position, sized from the float at pvars+0x18, each with a random opacity and roll. */
void part_spawn_spark_burst(Moby *moby)
{
    char *position;
    PartSpawn4Vars *pvars;
    char *alpha;
    float size;
    float roll;

    position = moby->position;
    pvars = moby->pvars;
    F5a19df7a_FUN_002FC560(0x47, 0x53001UL);
    F5a19df7a_FUN_0031E2A0(moby);
    F5a19df7a_FUN_0031E560(moby);

    size = pvars->size;
    size = size * 0.5f;
    alpha = F5a19df7a_FUN_002A7820(80, 96);
    roll = F5a19df7a_FUN_002A7940();
    F5a19df7a_FUN_0031EB00(position, 0x103080, size, alpha, roll, 49, 2);

    size = pvars->size;
    size = size * 3.00000011920928955078125e-01f;
    alpha = F5a19df7a_FUN_002A7820(80, 96);
    roll = F5a19df7a_FUN_002A7940();
    F5a19df7a_FUN_0031EB00(position, 0xFFFFFF, size, alpha, roll, 49, 2);

    size = pvars->size;
    size = size * 6.99999988079071044921875e-01f;
    alpha = F5a19df7a_FUN_002A7820(8, 22);
    roll = F5a19df7a_FUN_002A7940();
    F5a19df7a_FUN_0031EB00(position, 0x803010, size, alpha, roll, 11, 2);

    size = pvars->size;
    size = size * 4.49999988079071044921875e-01f;
    alpha = F5a19df7a_FUN_002A7820(32, 64);
    roll = F5a19df7a_FUN_002A7940();
    F5a19df7a_FUN_0031EB00(position, 0x803010, size, alpha, roll, 11, 2);

    F5a19df7a_FUN_002FC560(0x47, 0x5360bUL);
}

extern float D_FLT_001B5200[];
extern long long GetEffectTextureDescriptor(int);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern void euler_to_matrix(void *, void *);
extern void draw_world_quad(void *, void *, int);

/* Draws one glowing sprite at a position, turned to face the hero. */
void gfx_draw_glow_sprite(char *position, int color, float scale, char *opacity, float roll, int texture_id, int flag)
{
    unsigned char work[0xE0];
    unsigned int rgba;
    unsigned long long mode_bits;
    float first_angle;
    float second_angle;
    float distance;

    gfx_init_small_quad_packet((char *)work);
    *(long long *)(work + 0x78) = GetEffectTextureDescriptor(texture_id);

    mode_bits = ((unsigned long long)flag << 2) | 0x0000008000000040ULL;
    *(long long *)(work + 0x88) = mode_bits;
    *(long long *)(work + 0x80) = 0x0000FF9000000260ULL;

    rgba = (unsigned int)color + ((unsigned int)opacity << 24);
    *(int *)(work + 0x4C) = rgba;
    *(int *)(work + 0x48) = rgba;
    *(int *)(work + 0x44) = rgba;
    *(int *)(work + 0x40) = rgba;
    *(long long *)(work + 0x70) = 0;

    *(int *)(work + 0xDC) = 0;
    first_angle = fast_arc_tan(D_FLT_001B5200[0x140 / 4] - *(float *)(position + 0),
                                D_FLT_001B5200[0x144 / 4] - *(float *)(position + 4));
    *(float *)(work + 0xD8) = first_angle;

    distance = vec_distance_xy(position, &D_FLT_001B5200[0x140 / 4]);
    second_angle = fast_arc_tan(distance, D_FLT_001B5200[0x148 / 4] - *(float *)(position + 8));
    *(float *)(work + 0xD0) = roll;
    *(float *)(work + 0xD4) = -second_angle;

    euler_to_matrix(work + 0x90, work + 0xD0);
    *(float *)(work + 0xC0) = *(float *)(position + 0);
    *(float *)(work + 0xC4) = *(float *)(position + 4);
    *(float *)(work + 0xC8) = *(float *)(position + 8);
    *(float *)(work + 0xCC) = 1.0f;
    gfx_scale_quad_corners((char *)work, scale);
    draw_world_quad(work, work + 0x90, 0);
}


/* func_0031EFC8 uses the profile in 003173B0-qcopy.c. */

/* Adds the next ribbon point by continuing the line of the last two points. */
void gfx_extrapolate_ribbon_point(Vec16 *object, int index)
{
    char local[16];

    Fc936841d_FUN_00282CF0(local, (char *)&object[index - 2], (char *)&object[index - 3]);
    Fc936841d_FUN_00282CC0((char *)&object[index - 1], (char *)&object[index - 2], local);
}
