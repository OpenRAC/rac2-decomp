#include "common.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

extern CheckpointState g_level_checkpoint_l01;
/* breakable_debris_update_l01_pal, the PAL copy of breakable_debris_update_l01: the same C, where debris_spawn_piece_l01
   becomes debris_spawn_piece_l01_pal; SetDeathBits becomes SetDeathBits_pal; anim_start_blended becomes
   anim_start_blended_pal. */
#include "pvars/breakable_debris.h"
#include "structs/moby.h"

extern void *breakable_spawn_copy(void *, void *);
extern void SetDeathBits_pal(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern char *debris_spawn_piece_l01_pal(char *, int, void *, void *, int, int, void *, void *, void *, float);

extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
extern Vec4 g_zero_vector_l01 MACRO_ADDR;

void breakable_debris_update_l01_pal(Moby *moby)
{
    float delta[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    float dimensions[4] __attribute__((aligned(16)));
    BreakableDebrisVars *vars=moby->pvars;
    Moby *debris_piece;
    Impact *hit_moby;
    float step,scale,travelled,size_ratio;
    int i,j,save_byte,save_index;
    float distance;
    if(moby->state==0) {
        moby->scale*=math_random_float_range(0.8f,1.1f);
        if(moby->mission!=MISSION_NONE) {
            if(g_level_checkpoint_l01.mobys.gone[moby->uid]) goto remove_initial;
            save_byte=g_moby_nibble_table[(moby->uid>>1)+(g_current_map_index<<10)];
            if(moby->uid&1) {
                if((save_byte>>4)&7) goto remove_initial;
                goto initial_path;
            }
            if(!(save_byte&7)) goto initial_path;
remove_initial:
            moby_spawn_child_l00(moby,0xA29,0);
            DeleteMoby(moby);
            return;
        }
initial_path:
        distance=vars->distance;
        if(distance>0.0f) {
            step=distance/ vars->frames;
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
    if(hit_moby && hit_moby->damage>0.0f) {
        size_ratio=moby->scale/ moby->pclass->scale;
        scale=size_ratio;
        qcopy(position,moby->rot);
        *(VecQuad *)rotation=0;
        rotation[1]=-1.379f; rotation[2]=0.778f; rotation[3]=0.3f;
        PlayMobySound(0,0,moby);
        for(i=0;i<4;i++) {
            moby_transform_joint_to_world(moby,i,delta);
            position[2]=math_random_angle();
            for(j=2;j>=0;j--) {
                debris_piece=debris_spawn_piece_l01_pal(moby,MOBY_CLASS_DEBRIS_PIECE_2,delta,position,0,1,&g_zero_vector_l01,&g_zero_vector_l01,rotation,0.0f);
                debris_piece->scale*=scale;
                position[2]=FastAddRotations(position[2],DEG(120));
            }
            scale*=0.85f;
        }
        *(VecQuad *)dimensions=0;
        dimensions[0]=0.175f;dimensions[1]=0.136f;dimensions[2]=-0.691f;dimensions[3]=0.05f;
        moby_transform_joint_to_world(moby,4,delta);
        qcopy(position,moby->rot);
        for(j=2;j>=0;j--) {
            debris_piece=debris_spawn_piece_l01_pal(moby,MOBY_CLASS_DEBRIS_PIECE,delta,position,0,1,&g_zero_vector_l01,&g_zero_vector_l01,dimensions,0.0f);
            debris_piece->scale*=size_ratio;
            position[2]=FastAddRotations(position[2],DEG(120));
        }
        moby_spawn_child_l00(moby,0xA29,0);
        SetDeathBits_pal(moby,0,3);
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
    if(moby->command) {
        if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,10);
        moby->command=0;
    } else if((moby->anim_flags&MOBY_ANIM_ENDED) && moby->next_seq!=0) anim_start_blended_pal(moby,0,0,60);
}
