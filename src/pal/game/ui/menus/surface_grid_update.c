#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SurfaceGridVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x2C];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s32 surface;
    /* 0x44 */ s32 cuboid;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x1C];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} SurfaceGridVars;

typedef struct { float x, y, z, w; } V4;
extern s32 log2dim(s32 value);
extern char g_default_effect_vector[] __attribute__((sda));
typedef struct {
    u8 pad000[0x140]; float position[4];
    u8 pad150[0x3C8 - 0x150]; float heightOffset;
} SurfaceCamera;
extern SurfaceCamera g_active_camera;
extern V4 g_surface_grid_height_points[];
extern void ref_00302DA0_00(int, int, float);
extern int ref_00302DA0_01(int, int);
extern void ref_00302DA0_02(void);
extern int ref_00302DA0_03(void);
extern int FindSurfaceGridCell(char *, void *, int *, int *);
extern void moby_set_state(u8 *, u8, s32);
extern float math_lerp_float(float, float, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
    float, float, float, float, int, float, int, int, int, int, int);

/* func_00302A20 uses the quadword-copy profile in 00300618-qcopy.c. */

/* func_00302A88 uses the debug profile in 00300618-state.c. */



/* Resolve the player onto the surface grid and blend their height into it. */
void surface_grid_update_pal(Moby *object)
{
    SurfaceGridVars *state=object->pvars;
    float center, ceiling, blend;
    int index;
    if (state->unk_98==-1) {
        if (FindSurfaceGridCell(object,(&g_hero.motion),(int *)&state->unk_90,(int *)&state->unk_94)) {
            state->unk_98=0;
            moby_set_state((u8 *)object,5,-1);
        }
    }
    if (state->unk_98>=0) {
        center=state->unk_70+state->unk_04;
        ceiling=center+state->unk_34+1.0f;
        if (g_active_camera.position[2]<=ceiling && center-state->unk_34-1.0f<=g_active_camera.position[2])
            g_active_camera.heightOffset=ceiling-g_active_camera.position[2];
        { Hero *player = &g_hero;
        if (player->state.current!=HERO_STATE_BURN_JUMP && player->state.current!=HERO_STATE_BURN_DEATH &&
            (player->state.current!=HERO_STATE_DYING || *(int *)(((char *)player->moby->pclass)+0x1f0)) &&
            player->state.current!=HERO_STATE_CLANK_BURN_DEATH) {
            if (player->state.current==HERO_STATE_RIDE) {
                SpawnExplosionEffects_pal(player->ship_moby, g_default_effect_vector, 0, 0.0f, 0.0f, 10, 3, 16,
                    4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x00810001);
                ref_00302DA0_00(0x88,0,0.0f);
                player->ship_moby=0;
                ref_00302DA0_01(0,1);
                ref_00302DA0_02();
                player->ground_z=player->motion.pos[2];
            }
            if (player->vehicle_mode)
                ref_00302DA0_01(0x7a,1);
            else if (*(int *)(((char *)player->moby->pclass)+0x1f0))
                ref_00302DA0_01(0x79,1);
            else ref_00302DA0_01(0x39,1);
        }
        }
        if (g_hero.state.current==HERO_STATE_RIDE && state->unk_98>5)
            ref_00302DA0_03();
        blend=(float)state->unk_98*0.05f;
        if (blend>1.0f) blend=1.0f;
        index=state->surface*64+state->unk_94*8+state->unk_90;
        g_hero.motion.pos[2]=math_lerp_float(g_hero.motion.pos[2],
            g_surface_grid_height_points[index].z-(float)state->unk_98*0.020000001f,blend);
        ++state->unk_98;
    }
}

