#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakablePickupUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} BreakablePickupUpdateVars;

typedef int Quad __attribute__((mode(TI)));
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void part_explode_object_into_pieces_pal(void *,void *,void *,void *,int,int,int,int,int,unsigned char,int);
extern void *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void DeleteMoby(void *);
extern int g_pickup_piece_lifetime __attribute__((sda));
extern int g_pickup_piece_spread_range __attribute__((sda));
extern int g_pickup_piece_speed_range __attribute__((sda));
extern int g_pickup_piece_offset __attribute__((sda));
extern unsigned char g_breakable_pickup_mask NOT_SDA;
extern struct { char pad[0xA0]; unsigned char bits; } g_game_flag_table;

/* Breakable pickup: when its effect slot is hit, breaks into pieces and explodes, remembering the pickup in the game flags (PAL: 50 Hz speeds). */
void breakable_pickup_update_pal(Moby *moby) {
    BreakablePickupUpdateVars *vars=moby->pvars;
    u8 *hit;
    float lower[4] __attribute__((aligned(16))), upper[4] __attribute__((aligned(16)));
    float spread[4] __attribute__((aligned(16)));
    switch(moby->state) {
    case 0: moby_set_state(moby,1,-1); break;
    case 1:
        hit=moby_get_hit(moby,0x4010000,0);
        if(hit && !*(int *)vars) {
            *(Quad *)spread=0;
            spread[0]=3.0f;
            spread[1]=3.0f;
            *(float *)(hit+0x18)=1.0f;
            FastVecScale(lower,hit+0x10,math_random_float_range(6.0f,8.0f));
            qcopy(upper,lower);
            FastVecSub(lower,lower,spread);
            FastVecAdd(upper,upper,spread);
            part_explode_object_into_pieces_pal(moby,lower,&g_pickup_piece_spread_range,&g_pickup_piece_speed_range,65535,-1,g_pickup_piece_lifetime,9,1,255,0);
            moby_set_state(moby,2,-1);
        }
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        if((unsigned)vars->unk_04>=8 || (((g_breakable_pickup_mask>>vars->unk_04)^1)&1)) {
            part_explode_object_into_pieces_pal(moby,&g_pickup_piece_offset,&g_pickup_piece_spread_range,&g_pickup_piece_speed_range,65535,0,g_pickup_piece_lifetime,16,254,255,0);
            if((unsigned)vars->unk_04<8) g_game_flag_table.bits |= 1<<vars->unk_04;
        } else part_explode_object_into_pieces_pal(moby,&g_pickup_piece_offset,&g_pickup_piece_spread_range,&g_pickup_piece_speed_range,65535,0,g_pickup_piece_lifetime,0,254,255,0);
        SpawnExplosion_pal(moby->position,0,5,5,5,5,5,0,moby->scale*10.0f,20.0f,1,0,1,0);
        DeleteMoby(moby);
        break;
    }
}
