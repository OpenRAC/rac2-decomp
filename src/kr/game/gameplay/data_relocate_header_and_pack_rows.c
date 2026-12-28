#include "common.h"
#include "pvars/pickup_flight.h"
#include "structs/water_pool.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/rise_fall_moby.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/miniturret.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/camera.h"
#include "enums/hero_anim.h"

#define RAC2_T_V4_F213135AA
#define RAC2_T_WORKER_F9E2CD219
#define RAC2_T_OWNER_F9E2CD219

extern Vec4 g_zero_vector __attribute__((sda));
extern CameraSystem g_camera;
extern Vec4f g_surface_grid_height_points[];
extern void stub_empty_12(int, int, float);
extern int stub_empty_8(int, int);
extern void hero_reset_speeds_and_vectors_any(void);
extern int hero_record_play_counters_any(void);
extern int FindSurfaceGridCell(char *, void *, int *, int *);

#ifndef RAC2_T_V4_F213135AA
#endif

#ifndef RAC2_T_WORKER_F9E2CD219
#endif

#ifndef RAC2_T_OWNER_F9E2CD219
#endif

/* Resolve the player onto the surface grid and blend their height into it. */
void surface_grid_update_kr(Moby *moby)
{
    RiseFallMobyVars *vars=moby->pvars;
    float center, ceiling, blend;
    int index;
    if (vars->press_frames==-1) {
        if (FindSurfaceGridCell(moby,g_hero.motion.pos,&vars->cell_x,&vars->cell_y)) {
            vars->press_frames=0;
            moby_set_state(moby,5,-1);
        }
    }
    if (vars->press_frames>=0) {
        center=vars->base_z+vars->speed;
        ceiling=center+vars->height_scale+1.0f;
        if (g_camera.pos[2]<=ceiling && center-vars->height_scale-1.0f<=g_camera.pos[2])
            g_camera.water_offset=ceiling-g_camera.pos[2];
        { 
        if (g_hero.state.current!=HERO_STATE_BURN_JUMP && g_hero.state.current!=HERO_STATE_BURN_DEATH &&
            (g_hero.state.current!=HERO_STATE_DYING || (int)g_hero.moby->pclass->seqs[HERO_ANIM_QUICKSAND]) &&
            g_hero.state.current!=HERO_STATE_CLANK_BURN_DEATH) {
            if (g_hero.state.current==HERO_STATE_RIDE) {
                SpawnExplosionEffects(g_hero.ship_moby, &g_zero_vector, 0, 0.0f, 0.0f, 10, 3, 16,
                    4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x00810001);
                stub_empty_12(0x88,0,0.0f);
                g_hero.ship_moby=0;
                stub_empty_8(0,1);
                hero_reset_speeds_and_vectors_any();
                g_hero.ground_z=g_hero.motion.pos[2];
            }
            if (g_hero.vehicle_mode)
                stub_empty_8(0x7a,1);
            else if ((int)g_hero.moby->pclass->seqs[HERO_ANIM_QUICKSAND])
                stub_empty_8(0x79,1);
            else stub_empty_8(0x39,1);
        }
        }
        if (g_hero.state.current==HERO_STATE_RIDE && vars->press_frames>5)
            hero_record_play_counters_any();
        blend=(float)vars->press_frames*0.05f;
        if (blend>1.0f) blend=1.0f;
        index=vars->surface*64+vars->cell_y*8+vars->cell_x;
        g_hero.motion.pos[2]=math_lerp_float(g_hero.motion.pos[2],
            g_surface_grid_height_points[index].z-(float)vars->press_frames*PER_SEC(1),blend);
        ++vars->press_frames;
    }
}
