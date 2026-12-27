#include "common.h"
#include "pal_units.h"
#include "pvars/rise_fall_moby.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "structs/camera.h"
#include "game/render.h"

extern Vec4 g_zero_vector __attribute__((sda));
extern CameraSystem g_camera;
extern Vec4f g_surface_grid_height_points[];
extern void stub_empty_12_any(int, int, float);
extern void hero_reset_speeds_and_vectors_any(void);
extern int hero_record_play_counters_any(void);
extern int FindSurfaceGridCell(char *, void *, int *, int *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
    float, float, float, float, int, float, int, int, int, int, int);

/* Resolve the player onto the surface grid and blend their height into it. */
void surface_grid_update_pal(Moby *moby)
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
            (g_hero.state.current!=HERO_STATE_DYING || *(int *)(((char *)g_hero.moby->pclass)+0x1f0)) &&
            g_hero.state.current!=HERO_STATE_CLANK_BURN_DEATH) {
            if (g_hero.state.current==HERO_STATE_RIDE) {
                SpawnExplosionEffects_pal(g_hero.ship_moby, &g_zero_vector, 0, 0.0f, 0.0f, 10, 3, 16,
                    4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x00810001);
                stub_empty_12_any(0x88,0,0.0f);
                g_hero.ship_moby=0;
                stub_empty_8(0,1);
                hero_reset_speeds_and_vectors_any();
                g_hero.ground_z=g_hero.motion.pos[2];
            }
            if (g_hero.vehicle_mode)
                stub_empty_8(0x7a,1);
            else if (*(int *)(((char *)g_hero.moby->pclass)+0x1f0))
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
            g_surface_grid_height_points[index].z-(float)vars->press_frames*PAL_SPEED(PER_SEC(1)),blend);
        ++vars->press_frames;
    }
}
