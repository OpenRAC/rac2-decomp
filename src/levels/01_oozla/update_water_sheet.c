#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateWaterSheetVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 unk_28;
} UpdateWaterSheetVars;

typedef int Quad __attribute__((mode(TI)));
extern float g_frame_delta_scale;
extern int IsPointInCuboid(void *,int);
extern void FastVecSub(void *,void *,void *),FastVecScale(void *,void *,float);
extern int FloatToInt(float);
extern float IntToFloat(int),FastSin(float);
extern void gfx_add_draw_callback_second(void (*)(void *),void *);
extern Quad g_ocean_origin_quad SDATA(D_L01_001B2FC0);
extern u8 g_camera_l01_position[];
extern u8 *g_swamp_patrol_positions;
/* Bounded views of the two accessed layers, not whole-global extent claims. */
typedef struct { float u, v; } LayerPair;
extern LayerPair g_water_uv_offsets[] MACRO_ADDR;
typedef struct { float speed[2]; } LayerSpeedPrefix;
extern LayerSpeedPrefix g_wave_layer_uv_scales SDATA(D_L01_001AFDF0);
/* Retail reads the scroll speeds' u through GP and v through an absolute address. */
extern LayerPair g_wave_layer_uv_speeds[] MACRO_ADDR;
extern LayerPair D_L01_001AFE00_gp[] SDATA(D_L01_001AFE00);
extern float g_water_l01_height __attribute__((sda));
extern float g_water_l01_base_height __attribute__((sda));

/* Leading part of the ocean state: two contact moby ids at 0x30. */
typedef struct { char pad0[0x30]; int contacts[2]; } OceanContacts;
extern int g_oozla_intro_stage;
extern float *g_ocean_float_ptr;
extern void DrawWaterSheet(void *);
/*
 * Ocean update, the counterpart of RAC1's ocean_pokitaru_update (homing_missile_and_water_sheet.c):
 * returns early when func_002ACBC8 accepts one of the two ids at state+0x30, takes the tide
 * base from the first accepted region id at state+0x40, scrolls the two wave layers with the
 * camera and the time, keeps their offsets in -1..1, sets the tide height and registers the
 * draw callback func_L01_003BAFB8. The `1.0f < x || x < 1.0f` tests are as written in RAC1.
 */
/* Updates the Oozla water sheet. It scrolls the wave layers, sets the water height and queues the water to be drawn. */
void UpdateWaterSheet(Moby *moby)
{
    UpdateWaterSheetVars *state=moby->pvars;
    float delta[4] __attribute__((aligned(16))),scaled[4] __attribute__((aligned(16)));
    int i,blocked,id;
    int *regions;
    float rate,divisor;
    if(moby->state==0) {
        moby->state=1; moby->update_dist=255;
        state->unk_00=0x80103030; state->unk_04=0x800c1006;
        state->unk_0C=0x50106060; state->unk_10=0x106060;
        state->unk_28=224.0f;
        for(i=0;i<2;i++) { g_water_uv_offsets[i].u=0.0f; g_water_uv_offsets[i].v=0.0f; }
        qcopy(&g_ocean_origin_quad, g_camera_l01_position);
        g_water_l01_base_height=state->unk_14;
        return;
    }
    blocked=0;
    for(i=0;i<2;i++) {
        id=((OceanContacts *)state)->contacts[i];
        if(id!=-1) {
            if(g_hero.state.current==HERO_STATE_VISIBOMB && IsPointInCuboid(g_camera_l01_position,id)) {
                g_hero.dive_lockout=0;
                blocked=1; break;
            }
            if(IsPointInCuboid(&g_hero.motion,((OceanContacts *)state)->contacts[i])) {
                *(short *)(((char *)&g_hero + 0x80) + 0x17e)=0;
                blocked=1; break;
            }
        }
    }
    if(blocked) return;
    g_water_l01_base_height=state->unk_14;
    regions=(int *)((u8 *)state+0x40);
    for(i=0;i<8;i++) {
        if(regions[i]==-1) continue;
        if(g_hero.state.current==HERO_STATE_VISIBOMB && IsPointInCuboid(g_camera_l01_position,regions[i])) {
            g_water_l01_base_height=*(float *)((g_swamp_patrol_positions+regions[i]*128) + 0x38)+0.15f;
            break;
        }
        if(IsPointInCuboid(&g_hero.motion,regions[i])) {
            g_water_l01_base_height=*(float *)((g_swamp_patrol_positions+regions[i]*128) + 0x38)+0.15f;
            break;
        }
    }
    g_hero.dive_lockout=2;
    FastVecSub(delta,g_camera_l01_position,&g_ocean_origin_quad);
    qcopy(&g_ocean_origin_quad, g_camera_l01_position);
    if(!(state->unk_20<*(float *)(g_camera_l01_position + 8))) return;
    for(i=0;i<2;i++) {
        rate=g_wave_layer_uv_scales.speed[i]+g_wave_layer_uv_scales.speed[i];
        divisor=state->unk_18*5.0f;
        rate=rate/divisor;
        FastVecScale(scaled,delta,rate);
        if(1.0f<scaled[0] || scaled[0]<1.0f) scaled[0]-=IntToFloat(FloatToInt(scaled[0]));
        if(1.0f<scaled[1] || scaled[1]<1.0f) scaled[1]-=IntToFloat(FloatToInt(scaled[1]));
        g_water_uv_offsets[i].u+=scaled[0];
        g_water_uv_offsets[i].v+=scaled[1];
        if(1.0f<g_water_uv_offsets[i].u) g_water_uv_offsets[i].u-=1.0f;
        if(g_water_uv_offsets[i].u<-1.0f) g_water_uv_offsets[i].u+=1.0f;
        if(1.0f<g_water_uv_offsets[i].v) g_water_uv_offsets[i].v-=1.0f;
        if(g_water_uv_offsets[i].v<-1.0f) g_water_uv_offsets[i].v+=1.0f;
    }
    g_water_l01_height=g_water_l01_base_height+FastSin(IntToFloat(g_oozla_intro_stage%360)*0.017444445f-3.14f)*0.1f;
    g_ocean_float_ptr=&g_water_l01_height;
    for(i=0;i<2;i++) {
        float sum=g_water_uv_offsets[i].u+D_L01_001AFE00_gp[i].u*g_frame_delta_scale;
        g_water_uv_offsets[i].u=sum;
        if(1.0f<sum) g_water_uv_offsets[i].u=sum-1.0f;
        if(g_water_uv_offsets[i].u<-1.0f) g_water_uv_offsets[i].u=g_water_uv_offsets[i].u+1.0f;
        sum=g_water_uv_offsets[i].v+g_wave_layer_uv_speeds[i].v*g_frame_delta_scale;
        g_water_uv_offsets[i].v=sum;
        if(1.0f<sum) g_water_uv_offsets[i].v=sum-1.0f;
        if(g_water_uv_offsets[i].v<-1.0f) g_water_uv_offsets[i].v=g_water_uv_offsets[i].v+1.0f;
    }
    gfx_add_draw_callback_second(DrawWaterSheet,moby);
}
