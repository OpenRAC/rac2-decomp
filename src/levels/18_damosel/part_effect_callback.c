#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ExtermibotBeamVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ u8 pad_200[0x410];
    /* 0x610 */ f32 unk_610[4];
    /* 0x620 */ f32 unk_620[4];
    /* 0x630 */ u8 pad_630[0x80];
    /* 0x6B0 */ f32 unk_6B0[4];
    /* 0x6C0 */ f32 unk_6C0[4];
    /* 0x6D0 */ u8 pad_6D0[0x90];
    /* 0x760 */ f32 unk_760[4];
    /* 0x770 */ f32 unk_770[4];
    /* 0x780 */ u8 pad_780[0x3C];
    /* 0x7BC */ void *unk_7BC;
    /* 0x7C0 */ u8 pad_7C0[0x8];
    /* 0x7C8 */ void *unk_7C8;
    /* 0x7CC */ u8 pad_7CC[0x14];
    /* 0x7E0 */ f32 unk_7E0;
    /* 0x7E4 */ void *attached;
    /* 0x7E8 */ u8 pad_7E8[0x8];
    /* 0x7F0 */ s32 sound;
    /* 0x7F4 */ u8 pad_7F4[0x10];
    /* 0x804 */ s16 unk_804;
    /* 0x806 */ s16 unk_806;
} ExtermibotBeamVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningTargetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x31];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xA];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 sound;
} SpinningTargetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DestructibleObjectVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xDC];
    /* 0x100 */ s32 voice_index;
} DestructibleObjectVars;

extern float FastAddRotations(float, float);

extern float FastCos(float);

extern float FastSin(float);

extern void render_water_grids(char *, s32);

extern char g_water_l18_grid_data[];

extern float g_camera_l18_position[];

extern float math_random_float_range(float, float);


extern void FastVecSub(float *, const float *, const float *);

extern void vec_scale_to_length(char *, char *, float);

extern void FastVecAdd(char *, char *, char *);

extern int math_random_int_range(int, int);

extern float math_random_angle(void);

extern int g_color_effect_freed_flag;

extern void gfx_draw_aimed_effect_packet(void *, int, float, int, float, int, int);

extern s32 snd_is_voice_playing_for_owner(void *, s32);

extern s32 PlayMobySound(s32, s32, void *);

extern void *moby_get_hit(void *, s32, s32);

extern float moby_update_aim_target_strength(void *, void *);

extern void gfx_start_color_fade(void *, void *);

extern void gfx_update_color_fade(void *, void *);

extern void moby_set_state(void *, int, int);


extern int FloatToInt(float);
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern void DeleteMoby(void *);
extern void cam_mode_noop(void *);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern void SetDeathBits(void *, int, int);
extern char g_sound_state[];
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern int func_001163B0(void);
extern void FastVecScale(void *, void *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; float f[4]; } RibbonVector;
typedef struct RibbonQuad { RibbonVector position[4]; u32 color[4]; float uv[4][2]; u64 clear, texture, giftag, flags; } RibbonQuad;
extern unsigned long GetEffectTextureDescriptor(int);
extern void effect_reset_record(void *);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, void *, int);

/* Runs the shared effect routine with this level's effect data. It is handed to the effect controller as a callback. */
void part_effect_callback(void) {
    render_water_grids(g_water_l18_grid_data, 0x12);
}

/* Updates the two lightning arcs of the Extermibot beam: it eases their angles toward the targets and works out the sideways offsets. */
void extermibot_update_arc_offsets(Moby *moby) {
    ExtermibotBeamVars *state = moby->pvars;
    s32 i;
    for (i = 0; i < 2; i++) {
        u8 *arc_point = &((u8 *)state)[i * 0xA0 + 0x610];
        s32 j;
        for (j = 1; j >= 0; j--) {
            float x;
            *(float *)(arc_point + 0x40) = FastAddRotations(*(float *)(arc_point + 0x40), *(float *)(arc_point + 0x60));
            *(float *)(arc_point + 0x44) = FastAddRotations(*(float *)(arc_point + 0x44), *(float *)(arc_point + 0x64));
            *(float *)(arc_point + 0x48) = FastAddRotations(*(float *)(arc_point + 0x48), *(float *)(arc_point + 0x68));
            x = FastCos(*(float *)(arc_point + 0x40));
            *(float *)(arc_point + 0x20) = x * *(float *)(arc_point + 0x80);
            *(float *)(arc_point + 0x24) = FastSin(*(float *)(arc_point + 0x44)) * *(float *)(arc_point + 0x84);
            *(float *)(arc_point + 0x28) = -FastSin(*(float *)(arc_point + 0x48)) * *(float *)(arc_point + 0x88);
            arc_point += 0x10;
        }
    }
}

extern void FastVecSub(float *, const float *, const float *);
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern char g_sound_state[];

extern void vec_random_direction(void *,float,float);
extern float IntToFloat(int);
extern int snd_is_voice_playing_for_owner(void *,int),PlayMobySound(int,int,void *);
extern void snd_stop_voice(int);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern void make_hit_descriptor(void *,void *,int,void *,float);

extern int CollLine(void *,void *,int,void *,void *);
extern void part_spawn_large_spark_smoke(char *,int);

extern struct { u8 pad[24];u8 *object;u8 pad1[4];float position[4] __attribute__((aligned(16))); } g_hero_ground_hit;
extern int g_frame_l18_counter __attribute__((sda));
typedef struct {
 u8 pad[0x7e4]; u8 *attached; u8 gap[0x1c]; s16 timer, mode;
} DamoselBeamState;
/* Runs the Extermibot's electric beam: it charges, shoots out to the target, sticks to what it hits, and then pulls back. It also throws sparks where the beam lands. */
void extermibot_beam_update(Moby *moby) {
 float start_point[4] __attribute__((aligned(16))),end_point[4] __attribute__((aligned(16))),delta[4] __attribute__((aligned(16)));
 struct { float direction[4] __attribute__((aligned(16))); int owner,mode; u8 type,flags;u16 id; float distance;int enabled; } hit;
 ExtermibotBeamVars *vars=moby->pvars;
 u8 *stuck_moby;float progress;
 moby_transform_joint_to_world(vars->unk_7C8,0,start_point);moby_transform_joint_to_world(vars->unk_7C8,1,end_point);vars->unk_7E0=0;
 switch(vars->unk_806) {
 /* Idle: the beam stays folded and its sound is stopped. */
 case 0:
  qcopy(vars->unk_610,start_point);qcopy(vars->unk_620,end_point);qcopy(vars->unk_6B0,end_point);qcopy(vars->unk_6C0,start_point);
  if(vars->sound!=-1) {
   u8 *entry=g_sound_state+vars->sound*0x70;
   if(*(u8 **)((u8 *)entry + 0x88)==moby && entry[0x74])snd_stop_voice(vars->sound);
  }
  vars->sound=-1;break;
 /* Charging. */
 case 1:
  qcopy(vars->unk_610,start_point);qcopy(vars->unk_620,end_point);qcopy(vars->unk_6B0,end_point);qcopy(vars->unk_6C0,start_point);
  coll_sweep_from_object(moby,start_point,0x10001,0,1,0,0.2f,(float)((u8 *)vars)[0x34],1);
  if(vars->unk_804>=6) {
   u8 *target=vars->unk_760;
   u8 *amplitudes_b=(u8 *)vars+0x6a0,*amplitudes_a=(u8 *)vars+0x690,*angle_speeds_b=(u8 *)vars+0x680,*angle_speeds_a=(u8 *)vars+0x670;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(angle_speeds_a,0.232710599899292f,0.290888249874115f);
    vec_random_direction(angle_speeds_b,0.232710599899292f,0.290888249874115f);
    vec_random_direction(amplitudes_a,2,5);vec_random_direction(amplitudes_b,2,5);
    angle_speeds_a+=0xa0;angle_speeds_b+=0xa0;amplitudes_a+=0xa0;amplitudes_b+=0xa0;
   }
   vars->unk_804=0;vars->unk_806=2;
   if(!snd_is_voice_playing_for_owner(moby,vars->sound))vars->sound=PlayMobySound(1,4,moby);
   if(vars->unk_7BC)qcopy(target,((u8 *)vars->unk_7BC)+0x10);else qcopy(target,vars->unk_1F0);
  } else vars->unk_7E0=IntToFloat(vars->unk_804)/IntToFloat(5);
  break;
 /* Shooting out toward the target point until it hits something or runs out of time. */
 case 2:
  qcopy(vars->unk_610,start_point);qcopy(vars->unk_6B0,end_point);
  coll_sweep_from_object(moby,start_point,0x10001,0,1,0,0.2f,(float)((u8 *)vars)[0x34],1);
  if(vars->unk_804<6) {
   progress=IntToFloat(vars->unk_804)/IntToFloat(5);
   vars->unk_620[0]=start_point[0]+(vars->unk_760[0]-start_point[0])*progress;
   vars->unk_620[1]=start_point[1]+(vars->unk_760[1]-start_point[1])*progress;
   vars->unk_620[2]=start_point[2]+(vars->unk_760[2]-start_point[2])*progress;
   qcopy(vars->unk_6C0,vars->unk_620);
   FastVecSub(delta,vars->unk_620,vars->unk_610);vec_scale_to_length(delta,delta,1.0f/30.0f);
   make_hit_descriptor(&hit,moby,0x210001,delta,(float)((u8 *)vars)[0x34]);
   hit.type=5;hit.flags=3;hit.id=(u16)moby->oclass;
   if(CollLine(vars->unk_610,vars->unk_620,0,moby,&hit)) {
    part_spawn_large_spark_smoke(vars->unk_620,15);qcopy(vars->unk_760,vars->unk_620);vars->unk_804=0;
    if(g_hero_ground_hit.object) {
     float *point=g_hero_ground_hit.position;
     u8 *attached;
     vars->unk_806=3;attached=g_hero_ground_hit.object;vars->attached=attached;
     qcopy(vars->unk_620,point);qcopy(vars->unk_770,attached+0x10);
    } else vars->unk_806=4;
   }
  } else {vars->unk_806=4;part_spawn_large_spark_smoke(vars->unk_620,10);}
  break;
 /* Stuck to what it hit, following it. */
 case 3:
  qcopy(vars->unk_610,start_point);qcopy(vars->unk_6B0,end_point);
  if(vars->unk_804<51 && (stuck_moby=vars->attached) && stuck_moby[0x20]!=254 && stuck_moby[0x20]!=253) {
   FastVecSub(delta,stuck_moby+0x10,vars->unk_770);FastVecAdd(vars->unk_620,vars->unk_620,delta);
   qcopy(vars->unk_6C0,vars->unk_620);qcopy(vars->unk_770,((u8 *)vars->attached)+0x10);
   if((g_frame_l18_counter&15)==(((int)moby>>8)&15))part_spawn_large_spark_smoke(vars->unk_620,1);
  } else {
   DamoselBeamState *state=(DamoselBeamState *)vars;
   state->attached=0;state->mode=4;state->timer=0;
  }
  break;
 /* Pulling back. */
 case 4:
  qcopy(vars->unk_610,start_point);qcopy(vars->unk_6B0,end_point);
  if(vars->unk_804<5) {
   progress=IntToFloat(vars->unk_804)/IntToFloat(5);
   vars->unk_620[0]=vars->unk_760[0]+(start_point[0]-vars->unk_760[0])*progress;
   vars->unk_620[1]=vars->unk_760[1]+(start_point[1]-vars->unk_760[1])*progress;
   vars->unk_620[2]=vars->unk_760[2]+(start_point[2]-vars->unk_760[2])*progress;
   vars->unk_6C0[0]=vars->unk_760[0]+(end_point[0]-vars->unk_760[0])*progress;
   vars->unk_6C0[1]=vars->unk_760[1]+(end_point[1]-vars->unk_760[1])*progress;
   vars->unk_6C0[2]=vars->unk_760[2]+(end_point[2]-vars->unk_760[2])*progress;
  } else {
   vars->unk_804=0;vars->unk_806=0;
   { u8 *amplitudes_b=(u8 *)vars+0x6a0,*amplitudes_a=(u8 *)vars+0x690,*angle_speeds_b=(u8 *)vars+0x680,*angle_speeds_a=(u8 *)vars+0x670;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(angle_speeds_a,0.232710599899292f,0.290888249874115f);
    vec_random_direction(angle_speeds_b,0.232710599899292f,0.290888249874115f);
    vec_random_direction(amplitudes_a,1,1.7f);vec_random_direction(amplitudes_b,1,1.7f);
    angle_speeds_a+=0xa0;angle_speeds_b+=0xa0;amplitudes_a+=0xa0;amplitudes_b+=0xa0;
   } }
  }
 }
 extermibot_update_arc_offsets(moby);
}


/* func_L18_00433B70 lives in L18_00433B70.c. */

/* Draws a glowing lightning ribbon along a list of points, as a wide main strip with a thinner inner strip. */
void gfx_l18_draw_lightning_ribbon(RibbonVector *points, int count, int flags, u32 color0, u32 color1, float width, float scale) {
    RibbonVector basis[4];
    RibbonQuad mainQuad, innerQuad;
    RibbonVector template0, template1;
    float tex_u, next_tex_u, step;
    int i;
    mainQuad.texture = GetEffectTextureDescriptor(0x2B);
    mainQuad.flags = ((u64)(u32)flags << 32) | 0x68;
    mainQuad.giftag = 0xFF9000000260ULL;
    mainQuad.color[0] = mainQuad.color[1] = mainQuad.color[2] = mainQuad.color[3] = color0;
    mainQuad.clear = 0;
    effect_reset_record(&mainQuad);
    mainQuad.uv[0][0] = 0.0f; mainQuad.uv[0][1] = 0.0f;
    mainQuad.uv[1][0] = 0.0f; mainQuad.uv[1][1] = 1.0f;
    mainQuad.uv[2][0] = 1.0f; mainQuad.uv[2][1] = 0.0f;
    mainQuad.uv[3][0] = 1.0f; mainQuad.uv[3][1] = 1.0f;
    innerQuad.texture = GetEffectTextureDescriptor(0x2B);
    innerQuad.giftag = 0xFF9000000260ULL;
    innerQuad.clear = 0;
    innerQuad.flags = ((u64)(long)(flags / 3) << 32) | 0x68;
    innerQuad.color[0] = innerQuad.color[1] = innerQuad.color[2] = innerQuad.color[3] = color1;
    effect_reset_record(&innerQuad);
    innerQuad.uv[0][0] = 0.0f; innerQuad.uv[0][1] = 0.0f;
    innerQuad.uv[1][0] = 0.0f; innerQuad.uv[1][1] = 1.0f;
    innerQuad.uv[2][0] = 0.33f; innerQuad.uv[2][1] = 0.0f;
    innerQuad.uv[3][0] = 0.33f; innerQuad.uv[3][1] = 1.0f;
    template0.q = 0;
    template1.q = 0;
    template0.f[3] = 1.0f;
    template1.f[3] = 1.0f;
    template0.f[2] = width;
    template1.f[2] = width * scale;
    FastVecSub((float *)&basis[0], (float *)&points[1], (float *)&points[0]);
    vec_scale_to_length((char *)&basis[0], (char *)&basis[0], 1.0f);
    FastVecSub((float *)&basis[1], g_camera_l18_position, (float *)&points[0]);
    FastVecCross(&basis[2], &basis[1], &basis[0]);
    vec_scale_to_length((char *)&basis[2], (char *)&basis[2], 1.0f);
    FastVecCross(&basis[1], &basis[0], &basis[2]);
    qcopy(&basis[3], &points[0]);
    qcopy(&mainQuad.position[0], &template0);
    FastVecScale(&mainQuad.position[1], &mainQuad.position[0], -1.0f);
    transform_vector(&mainQuad.position[0], &mainQuad.position[0], basis);
    transform_vector(&mainQuad.position[1], &mainQuad.position[1], basis);
    qcopy(&innerQuad.position[0], &template1);
    FastVecScale(&innerQuad.position[1], &innerQuad.position[0], -1.0f);
    transform_vector(&innerQuad.position[0], &innerQuad.position[0], basis);
    transform_vector(&innerQuad.position[1], &innerQuad.position[1], basis);
    for (i = 1; i < count - 1; i++) {
        qcopy(&mainQuad.position[2], &template0);
        FastVecScale(&mainQuad.position[3], &mainQuad.position[2], -1.0f);
        qcopy(&innerQuad.position[2], &template1);
        FastVecScale(&innerQuad.position[3], &innerQuad.position[2], -1.0f);
        FastVecSub((float *)&basis[0], (float *)&points[i + 1], (float *)&points[i]);
        vec_scale_to_length((char *)&basis[0], (char *)&basis[0], 1.0f);
        FastVecSub((float *)&basis[1], g_camera_l18_position, (float *)&points[i]);
        FastVecCross(&basis[2], &basis[1], &basis[0]);
        vec_scale_to_length((char *)&basis[2], (char *)&basis[2], 1.0f);
        FastVecCross(&basis[1], &basis[0], &basis[2]);
        qcopy(&basis[3], &points[i]);
        transform_vector(&mainQuad.position[2], &mainQuad.position[2], basis);
        transform_vector(&mainQuad.position[3], &mainQuad.position[3], basis);
        transform_vector(&innerQuad.position[2], &innerQuad.position[2], basis);
        transform_vector(&innerQuad.position[3], &innerQuad.position[3], basis);
        if (i == count - 2) {
            mainQuad.color[2] = 0; mainQuad.color[3] = 0;
            innerQuad.color[2] = 0; innerQuad.color[3] = 0;
        }
        draw_world_quad(&mainQuad, 0, 0);
        draw_world_quad(&innerQuad, 0, 0);
        step = 0.33f;
        tex_u = step * IntToFloat(i);
        next_tex_u = tex_u + step;
        if (tex_u >= 1.0f) {
            tex_u -= 1.0f;
            next_tex_u -= 1.0f;
        }
        innerQuad.uv[0][0] = tex_u; innerQuad.uv[1][0] = tex_u;
        innerQuad.uv[2][0] = next_tex_u; innerQuad.uv[3][0] = next_tex_u;
        qcopy(&mainQuad.position[0], &mainQuad.position[2]);
        qcopy(&mainQuad.position[1], &mainQuad.position[3]);
        qcopy(&innerQuad.position[0], &innerQuad.position[2]);
        qcopy(&innerQuad.position[1], &innerQuad.position[3]);
    }
}

/* Throws a burst of smoke and spark particles outward from a point. */
void part_spawn_large_spark_smoke(char *pos, int count) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    int i, sign;
    float size, angle, speed;
    u8 *particle;

    *(TI128 *)axis = 0;
    axis[2] = 1.0f;
    FastVecSub(direction, g_camera_l18_position, (float *)pos);
    direction[2] = 0.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(0.05f, 3.0f) * (1.0f / 60.0f);
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (1.0f / 60.0f);
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!(func_001163B0() & 1)) {
            FastVecScale(velocity, velocity, 1.5f);
            particle = part_spawn_ground_effect(point, 60, size * 0.35f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
            if (particle)
                particle[9] = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 60, size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        } else {
            FastVecSub(extra, g_camera_l18_position, point);
            vec_scale_to_length((char *)extra, (char *)extra, speed);
            FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
            particle = part_spawn_ground_effect(point, 40, size * 2.05f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
            if (particle)
                particle[9] = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 40, size * 1.43500006f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        }
        if (particle)
            particle[9] = FloatToInt(4.0f) + 0x70;
    }
}

/* Makes a quick glow flash at a moby's position. */
void part_spawn_glow_flash(u8 *moby) {
    float flash_pos[4];
    float to_camera[4];
    float size;

    size = math_random_float_range(0.5f, 0.8f);
    moby_transform_joint_to_world(moby, 0, flash_pos);
    size = size * 0.5f;
    FastVecSub(to_camera, g_camera_l18_position, flash_pos);
    to_camera[2] = 0.0f;
    vec_scale_to_length((char *)to_camera, (char *)to_camera, 0.2f);
    FastVecAdd((char *)flash_pos, (char *)flash_pos, (char *)to_camera);
    gfx_draw_aimed_effect_packet(flash_pos, 0x807070, size, math_random_int_range(0x50, 0x60), math_random_angle(), 0x31, 2);
    gfx_draw_aimed_effect_packet(flash_pos, 0x802020, 0.56f, math_random_int_range(0x16, 0x32), math_random_angle(), 0xB, 2);
}

/* Throws a small burst of smoke and spark particles outward from a point; a smaller version of the bigger burst. */
void part_spawn_small_spark_smoke(char *pos, int count) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    int i, sign;
    float size, angle, speed;
    u8 *particle;

    *(TI128 *)axis = 0;
    axis[2] = 1.0f;
    FastVecSub(direction, g_camera_l18_position, (float *)pos);
    direction[2] = 0.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(0.05f, 3.0f) * (1.0f / 60.0f);
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (1.0f / 60.0f);
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!(func_001163B0() & 1)) {
            FastVecScale(velocity, velocity, 1.5f);
            particle = part_spawn_ground_effect(point, 60, size * 0.05f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
            if (particle)
                particle[9] = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 60, size * 0.035f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        } else {
            FastVecSub(extra, g_camera_l18_position, point);
            vec_scale_to_length((char *)extra, (char *)extra, speed);
            FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
            particle = part_spawn_ground_effect(point, 40, size * 0.15f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
            if (particle)
                particle[9] = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 40, size * 0.105000004f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        }
        if (particle)
            particle[9] = FloatToInt(4.0f) + 0x70;
    }
}

/* func_L18_004354F8 is defined in L18_004354F8-g8.c. */

/* func_L18_00435B10 is defined in L18_00435B10-g8.c. */

/* func_L18_00436B80 is in L18_00433460-f7-g8.c. */

/* func_L18_00437190 is defined in L18_00437190-g8.c. */

/* func_L18_00439960 lives in L18_00437AA0.c. */

extern int g_color_effect_freed_flag;

extern float FastAddRotations(float, float);

extern s32 snd_is_voice_playing_for_owner(void *, s32);

extern s32 PlayMobySound(s32, s32, void *);

extern void *moby_get_hit(void *, s32, s32);

extern float moby_update_aim_target_strength(void *, void *);

extern void gfx_start_color_fade(void *, void *);

extern void gfx_update_color_fade(void *, void *);


/* A spinning target: it turns slowly, flashes and loses health when hit, and plays a sound while it is being hit. */
void spinning_target_update(Moby *obj) {
    SpinningTargetVars *state;
    u8 *hit_flash;
    float hit_damage;

    if (g_color_effect_freed_flag != 0) return;
    state = obj->pvars;
    switch (obj->state) {
    case 0:
        state->unk_24 = 0x12;
        state->unk_20 = 18.0f;
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (snd_is_voice_playing_for_owner(obj, state->sound) == 0) {
            state->sound = PlayMobySound(0, 4, obj);
        }
        hit_flash = (u8 *)state + 0x50;
        obj->rot[2] = FastAddRotations(obj->rot[2],
                                               state->unk_64 * 0.000290888245f);
        hit_damage = moby_update_aim_target_strength(obj, moby_get_hit(obj, 0x230000, 0));
        if (hit_damage > 0.0f) {
            state->unk_57 = 0xFF;
            state->unk_58 = 0x40;
            state->unk_59 = 0;
            gfx_start_color_fade(obj, hit_flash);
            state->unk_20 = state->unk_20 - hit_damage;
        }
        gfx_update_color_fade(obj, hit_flash);
        obj->hit_slot = MOBY_NO_HIT;
        return;
    }
}


/* func_L18_0043C258 lives in L18_0043C258-g8.c. */

/* func_L18_0043C778 is defined in L18_0043C778-g64.c. */

/* func_L18_0043CAF8 is defined in L18_0043CAF8-g8.c. */

/* func_L18_0043F130 is defined in L18_0043F130-qcopy-barrier.c. */

/* Works out a point on a smooth curve between two points, using the points before and after them to shape the curve. */
void math_cubic_spline_point(float *out, float *start, float *end, float *before, float *after, float amount)
{
    float amount_squared, amount_cubed, cubic_coeff, quadratic_coeff, linear_coeff;

    if (amount == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (amount == 1.0f) {
        qcopy(out, end);
        return;
    }
    amount_squared = amount * amount;
    amount_cubed = amount_squared * amount;

    cubic_coeff = (after[0] - end[0]) - (before[0] - start[0]);
    quadratic_coeff = (before[0] - start[0]) - cubic_coeff;
    linear_coeff = end[0] - before[0];
    out[0] = cubic_coeff * amount_cubed + quadratic_coeff * amount_squared + linear_coeff * amount + start[0];

    cubic_coeff = (after[1] - end[1]) - (before[1] - start[1]);
    quadratic_coeff = (before[1] - start[1]) - cubic_coeff;
    linear_coeff = end[1] - before[1];
    out[1] = cubic_coeff * amount_cubed + quadratic_coeff * amount_squared + linear_coeff * amount + start[1];

    cubic_coeff = (after[2] - end[2]) - (before[2] - start[2]);
    quadratic_coeff = (before[2] - start[2]) - cubic_coeff;
    linear_coeff = end[2] - before[2];
    out[2] = cubic_coeff * amount_cubed + quadratic_coeff * amount_squared + linear_coeff * amount + start[2];
    out[3] = 0.0f;
}



/* func_L18_0043FC70 is defined in L18_0043FC70-g8.c. */

/* func_L18_00440718 is defined in L18_00440718-g8.c. */

/* func_L18_00441050 is defined in L18_00441050-g8.c. */

typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; void *owner; } DamoselSoundAnchor;
extern char g_sound_state[];
extern int flag_set_first_pending(void *);
extern void snd_stop_voice(int);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void vec_transform_and_set_height(void *, void *, void *, void *, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern void SetDeathBits(void *, int, int), DeleteMoby(void *);
extern void cam_mode_noop(void *);

/* A destructible object that takes damage from most hits, flashes, and explodes when its health runs out. Hits from a Protopet or a fireball are ignored. */
void destructible_object_update(Moby *object)
{
    DestructibleObjectVars *state = object->pvars;
    char *hit;
    Moby *owner;
    int excluded;
    float zero, damage;
    float direction[4];
    switch (object->state) {
    case 0:
        state->voice_index = -1;
        object->flags |= MOBY_IS_TARGET;
        ((char *)state)[0x48] = FloatToInt(15.0f);
        ((char *)state)[0x4a] = FloatToInt(6.0f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(object)) {
            if (state->voice_index != -1 && ((DamoselSoundAnchor *)(g_sound_state + state->voice_index * 112))->owner == object && ((DamoselSoundAnchor *)(g_sound_state + state->voice_index * 112))->active)
                snd_stop_voice(state->voice_index);
            state->voice_index = -1;
        }
        hit = moby_get_hit(object, 0x10000, 0);
        if (!hit) goto intact;
        owner = *(char **)(hit + 0x20);
        excluded = 0;
        if (owner && (owner->oclass == MOBY_CLASS_PROTOPET || owner->oclass == 0xf9e /* moby class 3998 */)) excluded = 1;
        if (excluded) break;
        zero = 0.0f;
        damage = moby_update_aim_target_strength(object, hit);
        object->hit_slot = MOBY_NO_HIT;
        state->unk_20 -= damage;
        if (state->unk_20 <= zero) {
            SpawnExplosionEffects(object, object->position, 0, zero, zero, 10, 3, 9,
                         4.0f, 2.0f, 9.0f, zero, -1, 15.0f, 1, 1, -1, 0, 0x810001);
            PlayMobySound(0, 0, object);
            FastVecSub(direction, object->position, g_hero.motion.pos);
            vec_transform_and_set_height(object, direction, direction, 0, zero);
            vec_scale_to_length((char *)direction, (char *)direction, 0.10000001f);
            part_spawn_masked_debris(object, 0x1fff, direction, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            SetDeathBits(object, 0, 3);
            DeleteMoby(object);
        }
        break;
intact:
        cam_mode_noop(object);
        break;
    }
}

/* func_L18_00447128 is defined in L18_00447128-g8.c. */
