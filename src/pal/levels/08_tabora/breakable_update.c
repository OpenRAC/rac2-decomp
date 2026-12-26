#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakableVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2E];
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xA];
    /* 0x64 */ f32 unk_64;
} BreakableVars;

typedef unsigned int u128 __attribute__((mode(TI)));
extern void moby_set_state(void *,int,int);
extern float FastAddRotations(float,float);
extern char *moby_get_hit(void *,int,int);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *);
extern void gfx_update_color_fade_pal(void *,void *);
extern int PlayMobySound(int,int,void *);
extern void set_moby_color(void *,int,int,int);
extern int moby_count_group_not_in_state(int,int);
extern int math_random_int_range(int,int);
extern void part_spawn_bolt_pickups_pal(void *,int,int,int,int,int,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern void DeleteMoby(void *);
extern int g_active_emitter_count __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_breakable_effect_ids[];

/* A breakable object with a few hit points: flashes when hit, and when destroyed it bursts into effects (PAL version). */
/* A breakable object with a few hit points: flashes when hit, and when destroyed it bursts into effects (PAL version). */
void breakable_l08_update_pal(Moby *moby) {
    BreakableVars *vars=moby->pvars;
    float hit;
    float offset[4] __attribute__((aligned(16)));
    int id;
    switch(moby->state) {
    case 0:
        vars->unk_24=5;
        vars->unk_20=5.0f;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        moby->rot[2]=FastAddRotations(moby->rot[2],vars->unk_64*0.0003490659f);
        hit=moby_update_aim_target_strength_pal(moby,moby_get_hit(moby,0x230000,0));
        if(hit>0.0f) {
            vars->unk_57=255;
            vars->unk_58=128;
            vars->unk_59=128;
            gfx_start_color_fade_pal(moby,(char *)vars+0x50);
            if(g_active_emitter_count<4) vars->unk_20-=hit;
        }
        if(vars->unk_20<0.0f) {
            PlayMobySound(0,0,moby);
            moby_set_state(moby,2,-1);
        }
        gfx_update_color_fade_pal(moby,(char *)vars+0x50);
        moby->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        set_moby_color(moby,vars->unk_54,vars->unk_55,vars->unk_56);
        if(moby_count_group_not_in_state(moby->group,-1)==1) {
            id=*(int *)((g_current_map_index << 2)+(char *)g_breakable_effect_ids)*35-1;
            part_spawn_bolt_pickups_pal(moby,id,id,3,-1,math_random_int_range(1,3),0.0f);
        }
        *(u128 *)offset=0;
        offset[0]=0.14000002f; offset[1]=0.080000006f;
        matrix_mul_vec3(offset,offset,moby->rot_rows);
        if(moby->in_view) part_spawn_masked_debris_pal(moby,255,offset,3.0f,6.0f,3.0f,6.0f,255);
        else part_spawn_masked_debris_pal(moby,170,offset,3.0f,6.0f,3.0f,6.0f,255);
        DeleteMoby(moby);
        break;
    }
}
