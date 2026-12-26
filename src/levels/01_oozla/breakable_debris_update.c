#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakableDebrisVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 distance;
    /* 0x54 */ f32 unk_54;
} BreakableDebrisVars;

/* Debris burst of an Oozla moby: kept in its own -G8 -g unit. */
typedef int BC540Quad __attribute__((mode(TI)));

extern float math_random_float_range(float, float), math_random_angle(void), FastAddRotations(float, float);
extern void DeleteMoby(void *);
extern char *moby_l00_spawn_child(void *, int, int);
extern void vec_scale_to_length(void *, void *, float), FastVecAdd(void *, void *, void *);
extern void *breakable_spawn_copy(void *, void *);
extern int PlayMobySound(int, int, void *);
extern char *moby_get_hit(void *, int, int);
extern void SetDeathBits(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern char *debris_l01_spawn_piece(char *, int, void *, void *, int, int, void *, void *, void *, float);

/* Level save state: collected[] is indexed by a moby's save id (s16 at +0xB2). */
typedef struct { u8 pad[0x464]; u8 collected[0]; } LevelSaveState;
extern LevelSaveState g_level_save_state_backup;
extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
/* Its address is rebuilt (unsplit la) before each spawn call, as in L01_00388FD0-tether-g8.c. */
extern float g_zero_l01_vector[] MACRO_ADDR;

/* Updates the breakable Oozla object. When it is hit it bursts into spinning debris pieces, plays a sound, removes itself and records that it was destroyed. */
void breakable_l01_debris_update(Moby *moby)
{
    float delta[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float dimensions[4] __attribute__((aligned(16)));
    BreakableDebrisVars *vars=moby->pvars;
    char *hit_moby,*debris_piece;
    float step,scale,travelled,size_ratio;
    int i,j,save_byte,save_index;
    float distance;
    if(moby->state==0) {
        moby->scale*=math_random_float_range(0.8f,1.1f);
        if(moby->mission!=MISSION_NONE) {
            if(g_level_save_state_backup.collected[moby->uid]) goto remove_initial;
            save_byte=g_moby_nibble_table[(moby->uid>>1)+(g_current_map_index<<10)];
            if(moby->uid&1) {
                if((save_byte>>4)&7) goto remove_initial;
                goto initial_path;
            }
            if(!(save_byte&7)) goto initial_path;
remove_initial:
            moby_l00_spawn_child(moby,0xA29,0);
            DeleteMoby(moby);
            return;
        }
initial_path:
        distance=vars->distance;
        if(distance>0.0f) {
            step=distance/ vars->unk_54;
            vec_scale_to_length(delta,moby->rot_rows,step);
            FastVecAdd(position,moby->position,delta);
            for(travelled=step;travelled<vars->distance;travelled+=step) {
                breakable_spawn_copy(moby,position);
                FastVecAdd(position,position,delta);
            }
        }
        moby->state=1;
    }
    else {
    hit_moby=moby_get_hit(moby,0x4010000,0);
    if(hit_moby && *(float *)(hit_moby+0x2C)>0.0f) {
        size_ratio=moby->scale/ moby->pclass->scale;
        scale=size_ratio;
        qcopy(position,moby->rot);
        *(BC540Quad *)rotation=0;
        rotation[1]=-1.3790000f; rotation[2]=0.778f; rotation[3]=0.3f;
        PlayMobySound(0,0,moby);
        for(i=0;i<4;i++) {
            moby_transform_joint_to_world(moby,i,delta);
            position[2]=math_random_angle();
            for(j=2;j>=0;j--) {
                debris_piece=debris_l01_spawn_piece(moby,0xA28 /* moby class 2600 */,delta,position,0,1,g_zero_l01_vector,g_zero_l01_vector,rotation,0.0f);
                *(float *)(debris_piece+0x2C)*=scale;
                position[2]=FastAddRotations(position[2],2.0943954f);
            }
            scale*=0.85f;
        }
        *(BC540Quad *)dimensions=0;
        dimensions[0]=0.175f;dimensions[1]=0.136f;dimensions[2]=-0.691f;dimensions[3]=0.05f;
        moby_transform_joint_to_world(moby,4,delta);
        qcopy(position,moby->rot);
        for(j=2;j>=0;j--) {
            debris_piece=debris_l01_spawn_piece(moby,0xA27 /* moby class 2599 */,delta,position,0,1,g_zero_l01_vector,g_zero_l01_vector,dimensions,0.0f);
            *(float *)(debris_piece+0x2C)*=size_ratio;
            position[2]=FastAddRotations(position[2],2.0943954f);
        }
        moby_l00_spawn_child(moby,0xA29,0);
        SetDeathBits(moby,0,3);
        if(moby->uid&1) {
            save_index=(moby->uid>>1)+(g_current_map_index<<10);
            if(((g_moby_nibble_table[save_index]>>4)&7)!=7) g_moby_nibble_table[save_index]+=16;
        } else {
            save_index=(moby->uid>>1)+(g_current_map_index<<10);
            if((g_moby_nibble_table[save_index]&7)!=7) g_moby_nibble_table[save_index]++;
        }
        DeleteMoby(moby);
    }
    }
    if(moby->unk_BC) {
        if(moby->next_seq!=1) anim_start_blended(moby,1,0,10);
        moby->unk_BC=0;
    } else if((moby->anim_flags&MOBY_ANIM_ENDED) && moby->next_seq!=0) anim_start_blended(moby,0,0,60);
}
