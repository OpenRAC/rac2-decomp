#include "names.h"
/* func_PAL_L01_003C00F0, the PAL copy of func_L01_003BC540: the same C, where func_L01_003BCA38
   becomes func_PAL_L01_003C05E8; func_002A6C58 becomes func_PAL_002A7650; func_002A7470 becomes
   func_PAL_002A7E68. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakableDebrisVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 distance;
    /* 0x54 */ f32 unk_54;
} BreakableDebrisVars;

typedef int BC540Quad __attribute__((mode(TI)));

extern float math_random_float_range(float, float), math_random_angle(void), FastAddRotations(float, float);
extern void DeleteMoby(void *);
extern char *moby_l00_spawn_child(void *, int, int);
extern void vec_scale_to_length(void *, void *, float), FastVecAdd(void *, void *, void *);
extern void *breakable_spawn_copy(void *, void *);
extern int PlayMobySound(int, int, void *);
extern char *moby_get_hit(void *, int, int);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern char *debris_l01_spawn_piece_pal(char *, int, void *, void *, int, int, void *, void *, void *, float);

typedef struct { u8 pad[0x464]; u8 collected[0]; } LevelSaveState;
extern LevelSaveState g_level_save_state_backup;
extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
extern float g_zero_l01_vector[] MACRO_ADDR;

void breakable_l01_debris_update_pal(Moby *moby)
{
    float delta[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float dimensions[4] __attribute__((aligned(16)));
    BreakableDebrisVars *state=moby->pvars;
    char *hit,*piece;
    float step,scale,t,size;
    int i,j,nibble,index;
    float distance;
    if(moby->state==0) {
        moby->scale*=math_random_float_range(0.8f,1.1f);
        if(moby->mission!=MISSION_NONE) {
            if(g_level_save_state_backup.collected[moby->uid]) goto remove_initial;
            nibble=g_moby_nibble_table[(moby->uid>>1)+(g_current_map_index<<10)];
            if(moby->uid&1) {
                if((nibble>>4)&7) goto remove_initial;
                goto initial_path;
            }
            if(!(nibble&7)) goto initial_path;
remove_initial:
            moby_l00_spawn_child(moby,0xA29,0);
            DeleteMoby(moby);
            return;
        }
initial_path:
        distance=state->distance;
        if(distance>0.0f) {
            step=distance/ state->unk_54;
            vec_scale_to_length(delta,moby->rot_rows,step);
            FastVecAdd(position,moby->position,delta);
            for(t=step;t<state->distance;t+=step) {
                breakable_spawn_copy(moby,position);
                FastVecAdd(position,position,delta);
            }
        }
        moby->state=1;
    }
    else {
    hit=moby_get_hit(moby,0x4010000,0);
    if(hit && *(float *)(hit+0x2C)>0.0f) {
        size=moby->scale/ moby->pclass->scale;
        scale=size;
        qcopy(position,moby->rot);
        *(BC540Quad *)rotation=0;
        rotation[1]=-1.3790000f; rotation[2]=0.778f; rotation[3]=0.3f;
        PlayMobySound(0,0,moby);
        for(i=0;i<4;i++) {
            moby_transform_joint_to_world(moby,i,delta);
            position[2]=math_random_angle();
            for(j=2;j>=0;j--) {
                piece=debris_l01_spawn_piece_pal(moby,0xA28,delta,position,0,1,g_zero_l01_vector,g_zero_l01_vector,rotation,0.0f);
                *(float *)(piece+0x2C)*=scale;
                position[2]=FastAddRotations(position[2],2.0943954f);
            }
            scale*=0.85f;
        }
        *(BC540Quad *)dimensions=0;
        dimensions[0]=0.175f;dimensions[1]=0.136f;dimensions[2]=-0.691f;dimensions[3]=0.05f;
        moby_transform_joint_to_world(moby,4,delta);
        qcopy(position,moby->rot);
        for(j=2;j>=0;j--) {
            piece=debris_l01_spawn_piece_pal(moby,0xA27,delta,position,0,1,g_zero_l01_vector,g_zero_l01_vector,dimensions,0.0f);
            *(float *)(piece+0x2C)*=size;
            position[2]=FastAddRotations(position[2],2.0943954f);
        }
        moby_l00_spawn_child(moby,0xA29,0);
        SetDeathBits_pal(moby,0,3);
        if(moby->uid&1) {
            index=(moby->uid>>1)+(g_current_map_index<<10);
            if(((g_moby_nibble_table[index]>>4)&7)!=7) g_moby_nibble_table[index]+=16;
        } else {
            index=(moby->uid>>1)+(g_current_map_index<<10);
            if((g_moby_nibble_table[index]&7)!=7) g_moby_nibble_table[index]++;
        }
        DeleteMoby(moby);
    }
    }
    if(moby->unk_BC) {
        if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,10);
        moby->unk_BC=0;
    } else if((moby->anim_flags&MOBY_ANIM_ENDED) && moby->next_seq!=0) anim_start_blended_pal(moby,0,0,60);
}
