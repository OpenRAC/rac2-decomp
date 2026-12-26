#include "names.h"
/* func_PAL_L11_00467118, the PAL copy of func_L11_00461308: the same C, where func_002A7470
   becomes func_PAL_002A7E68; func_L11_003DD068 becomes func_PAL_L11_003E0F10; 0.00027777778f
   becomes 0.00040000002f; 0.034906592f becomes 0.04188791f; func_002A05A8 becomes
   func_PAL_002A0F68; 1.0f / 60.0f becomes 0.020000001f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CompanionCarrierVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *child;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} CompanionCarrierVars;

typedef int TI128 __attribute__((mode(TI)));
extern void moby_init_child_from_parent(char *, char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(void *, int);
extern void transform_vector(void *, void *, void *);
extern u8 *hoverbike_bomb_spawn_pal(u8 *, u8 *, u8 *, float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void func_PAL_002A0F68(char *);
extern void func_002A0F48(char *);
extern void *part_spawn_object_relative_particle(char *, void *, void *, void *, int);
extern int g_l11_companion_record_index[] NOT_SDA __attribute__((sda));
typedef struct { int unused; int flags; char pad[56]; } Entry61308;
extern Entry61308 g_carrier_entry_table[];
extern char *g_moby_l11_table[] NOT_SDA __attribute__((sda));
extern char *g_arena_camera_table[] NOT_SDA __attribute__((sda));
extern float g_carrier_float_params SDATA(D_L11_001B2388);
extern float D_L11_001B2388_block[] __asm__("D_L11_001B2388") __attribute__((sda));
extern char g_carrier_particle_c[] NOT_SDA __attribute__((sda));
extern char g_carrier_particle_b[] NOT_SDA __attribute__((sda));
extern char g_carrier_particle_a[] SDATA(D_L11_001B2358);
/* Per-frame update of the level-11 companion carrier: it spawns its companion, bobs while the player is inside its area, and fires three shots (PAL: 50 Hz timings). */
void companion_carrier_update_pal(Moby *moby)
{
    float vec[4], pos[4], world_dir[4], local_dir[4];
    CompanionCarrierVars *vars = moby->pvars;
    int active=0, i, ready;
    float t, sin_value, cos_value;
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->child=CreateMoby(0xCF6);
        vars->unk_14=0; vars->unk_18=0;
        if(vars->child) {
            moby_init_child_from_parent(vars->child,0);
            *(unsigned short *)((u8 *)((char *)vars->child) + 0x34)|=6;
            anim_start_blended_pal(vars->child,0x10,0,0);
        }
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if ((g_carrier_entry_table[g_l11_companion_record_index[0]].flags&0x10) && !vars->unk_08) {
            moby->flags|=0x41;
            *(unsigned short *)((u8 *)((char *)vars->child) + 0x34)|=0x41;
            moby->collision=0;
            return;
        }
        active=1;
        moby->flags&=0xFFBE;
        *(unsigned short *)((u8 *)((char *)vars->child) + 0x34)&=0xFFBE;
        moby->collision=moby->pclass->collision;
        ready=1;
        if(vars->unk_0C!=-1) { char *target=g_moby_l11_table[0]+(vars->unk_0C<<8); ready=0; if((unsigned char)target[0x20]!=3) ready=active; }
        if (ready && IsPointInCuboid(&g_hero.motion,vars->cuboid_index))
            moby_set_state(moby,2,-1);
        break;
    case 2:
        active=1;
        t=math_random_float_range(0.0f,0.333f);
        for(i=0;i<3;i++) {
            moby_transform_joint_to_world(moby,i==0?3:i==1?2:4,vec);
            *(TI128 *)local_dir = 0;
            local_dir[0]=math_random_float_range(-1.0f,1.0f);
            local_dir[3]=1.0f;
            local_dir[1]=t+t-1.0f;
            t+=0.333f;
            *(TI128 *)world_dir=*(TI128 *)local_dir;
            transform_vector(world_dir,world_dir,g_arena_camera_table[0]+(vars->unk_04<<7));
            {
                float high = D_L11_001B2388_block[1];
                float low = g_carrier_float_params;
                hoverbike_bomb_spawn_pal(moby,vec,world_dir,math_random_float_range(low,high)*0.00040000002f);
            }
        }
        moby_set_state(moby,3,-1);
        break;
    case 3:
        active=1;
        if(!IsPointInCuboid(&g_hero.motion,vars->cuboid_index)) moby_set_state(moby,1,-1);
        break;
    }
    if(active) {
        vars->unk_14=FastAddRotations(vars->unk_14,0.04188791f);
        sin_value=FastCos(vars->unk_14);
        cos_value=FastSin(vars->unk_14);
        moby->position[2]-=vars->unk_18;
        vars->unk_18=cos_value*0.1f;
        moby->position[2]+=vars->unk_18;
        moby->rot[1]+=cos_value*0.0015f;
        moby->rot[0]+=sin_value*0.0015f;
        *(TI128 *)(((char *)vars->child)+0xF0)=*(TI128 *)moby->rot;
        FastVecScale(vec,moby->rot_rows[2],1.46f);
        FastVecAdd(((char *)vars->child)+0x10,moby->position,vec);
        func_PAL_002A0F68(vars->child);
        func_002A0F48(vars->child);
        FastVecScale(vec,moby->rot_rows[2],0.59f);
        FastVecAdd(pos,moby->position,vec);
        vec[0]=vec[1]=0.0f;
        vec[2]=-(math_random_float_range(2.25f,3.5f)*(0.020000001f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_c,1);
        vec[2]=-(math_random_float_range(3.0f,5.0f)*(0.020000001f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_b,1);
        vec[2]=-(math_random_float_range(4.0f,8.0f)*(0.020000001f));
        part_spawn_object_relative_particle(moby,pos,vec,g_carrier_particle_a,1);
    }
}
