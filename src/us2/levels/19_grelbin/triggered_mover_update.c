#include "common.h"
#include "moby_classes.h"
#include "pvars/damosel_triggered_mover.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/cuboid.h"

extern CheckpointState g_level_checkpoint_l18;

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggeredL19MoverUpdateVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 angle_70;
    /* 0x74 */ f32 angle_74;
    /* 0x78 */ f32 angle_78;
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x4];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} TriggeredL19MoverUpdateVars;

typedef union { int i; float f; } Word;
#define R(p,o) (((Word *)((u8 *)(p)+(o)))->f)
extern int g_current_map_index;
extern u8 g_moby_group_flags[];

extern Cuboid *g_cuboids_l18 MACRO_ADDR;
extern Moby *g_moby_pool_start_l18;
extern CameraSystem g_camera_l18 NOT_SDA;
extern void moby_set_state(void *,int,int);
extern void DeleteMoby(void *);
extern void moby_mark_table_entry_flagged(int);
extern Impact *moby_get_hit(void *,int,int);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,float,float,float,int,int,int,int,int,int,int,int,int,float,float);
extern void part_spawn_masked_debris(void *,int,float,float,float,float,void *,int);
extern void hero_detach_from_object_us2(int),moby_ride_from_poses(void *,void *,void *,void *);

/* Updates a mover (moby class 4333): it waits for a trigger or a hit, then glides smoothly to its target spot and turn, and flags a linked object when done (USA v2.00 copy). */
void triggered_mover_update_l19_us2(Moby *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    TriggeredL19MoverUpdateVars *state = moby->pvars;
    float ease_t;
    vec_copy(old_position, moby->position);
    vec_copy(old_rotation, moby->rot);
    switch ((*((u8 *)(moby)+0x20))) {
    case 0:
        if (state->unk_80==-1) {
            moby->flags|=2;
            moby_set_state(moby,4,-1);
            return;
        }
        state->unk_88=0;
        state->unk_5C|=1;
        vec_copy(state->unk_60, moby->position);
        vec_copy(&state->angle_70, moby->rot);
        if (g_level_checkpoint_l18.mobys.gone[state->unk_8C] ||
            ((*((u8 *)(moby)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(moby)+0xB0))+g_current_map_index*16]&128)) ||
            (state->unk_98!=-1 && coll_point_inside_region(g_hero.motion.pos,state->unk_98))) {
            qcopy_nc(moby->position,g_cuboids_l18[state->unk_80].position);
            qcopy_nc(moby->rot,g_cuboids_l18[state->unk_80].rotation);
            moby->flags|=2;
            if (!(*((u8 *)(state)+0x91))) { DeleteMoby(moby); return; }
            moby_set_state(moby,3,-1);
        } else moby_set_state(moby,1,-1);
        break;
    case 1:
        if (!(*((u8 *)(moby)+0xBC)) && !flag_is_third_pending_set(moby) && state->unk_8C!=-1 &&
            (*((u8 *)(&g_moby_pool_start_l18[state->unk_8C])+0x20))!=254 &&
            (*((u8 *)(&g_moby_pool_start_l18[state->unk_8C])+0x20))!=253 &&
            !((*((u8 *)(moby)+0xB0))!=255 && (*((u8 *)(state)+0x92)) && (g_moby_group_flags[(*((u8 *)(moby)+0xB0))+g_current_map_index*16]&128)) &&
            (state->unk_98==-1 || !coll_point_inside_region(g_hero.motion.pos,state->unk_98))) goto effects;
        if (state->unk_94!=-1) (*((u8 *)(&g_moby_pool_start_l18[state->unk_94])+0xBC))=1;
        if ((*((u8 *)(state)+0x93))) moby_mark_table_entry_flagged((*((u8 *)(moby)+0xB0)));
        moby_set_state(moby,2,-1);
    effects:
        if (!(*((u8 *)(state)+0x91)) && moby_get_hit(moby,0x40000,0)) {
            if (state->unk_94!=-1) (*((u8 *)(&g_moby_pool_start_l18[state->unk_94])+0xBC))=1;
            FastVecAdd(delta,moby->rot_rows[1],moby->rot_rows[2]);
            vec_scale_to_length(delta,delta,1.0f/12.0f);
            FastVecAdd(offset,moby->position,moby->rot_rows[2]);
            SpawnExplosionEffects(moby,delta,offset,0,0,4,2,9,10,3,16,-1,1,1,-1,0,0x810001,1,15);
            part_spawn_masked_debris(moby,31,3,6,3,6,delta,255);
            moby->flags|=1;
            (*((u8 *)(moby)+0x31))=0;
            moby->collision=0;
            if (moby->oclass==MOBY_CLASS_TRIGGERED_MOVER) PlayMobySound(0,0,moby);
            if ((*((u8 *)(state)+0x93))) moby_mark_table_entry_flagged((*((u8 *)(moby)+0xB0)));
            moby_set_state(moby,2,-1);
        }
        (*((u8 *)(moby)+0xA8))=255;
        break;
    case 2:
        if (flag_set_first_pending(moby) && (moby->oclass==MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET || moby->oclass==MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET_2)) PlayMobySound(0,0,moby);
        state->unk_88+=1.0f/ state->unk_84;
        if (state->unk_88>1) state->unk_88=1;
        ease_t=1.0f-FastCos(state->unk_88*PI);
        ease_t*=0.5f;
        FastVecSub(delta,g_cuboids_l18[state->unk_80].position,state->unk_60);
        FastVecScale(delta,delta,ease_t);
        FastVecAdd(moby->position,state->unk_60,delta);
        R(moby,0xF8)=math_move_angle_toward_target(state->angle_78,g_cuboids_l18[state->unk_80].rotation[2],ease_t);
        R(moby,0xF4)=math_move_angle_toward_target(state->angle_74,g_cuboids_l18[state->unk_80].rotation[1],ease_t);
        R(moby,0xF0)=math_move_angle_toward_target(state->angle_70,g_cuboids_l18[state->unk_80].rotation[0],ease_t);
        if (state->unk_88>=1) moby_set_state(moby,3,-1);
        break;
    case 3:
        if (state->unk_94!=-1 && (*((u8 *)(&g_moby_pool_start_l18[state->unk_94])+0xBC))) break;
        if ((*((u8 *)(state)+0x90))) { g_camera_l18.in_water=0; hero_detach_from_object_us2(0); }
        moby->flags|=2;
        break;
    }
    if ((*((u8 *)(moby)+0x20))<3) {
        FastVecSub(delta,moby->position,old_position);
        moby_ride_from_poses((u8 *)state+0x20,delta,old_rotation,moby->rot);
    }
}
