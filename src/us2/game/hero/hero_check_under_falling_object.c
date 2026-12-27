#include "common.h"
#include "structs/collision.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/ui.h"

#include "pvars/falling_chunk.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "game/render.h"
#include "structs/water_pool.h"

extern CollisionHit g_collision_hit;
extern void STUB_printf(const char *, ...);
extern char g_str_hero_under_falling_debug[];
extern int g_ripple_surfaces[] __attribute__((sda));
extern int g_ripple_surface_count[] __attribute__((sda));

/* Checks whether a falling object is above a surface-grid object and records on it whether it landed, sinking or was over water (v2.00 copy). */
void hero_check_under_falling_object_us2(Moby *self)
{
    Moby *hero_slot = g_collision_hit.moby;
    FallingChunkVars *vars = self->pvars;
    Moby *object;
    WaterControl *player_vars;
    FallingChunkVars *player_vars2;
    float aux_vec[4];
    float ground_vec[4];
    int mode;

    if (hero_slot == 0) {
        if (vars->lock_mode != 2)
            return;
    }
    mode = vars->lock_mode;
    object = hero_slot;
    if (mode == 2)
        object = vars->player;
    if (object->pclass->type == MOBY_TYPE_WATER) {
        player_vars = object->pvars;
        if (player_vars != 0) {
            if (player_vars->freeze_timer == 0) {
                *(int *)ground_vec = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(ground_vec, aux_vec, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(ground_vec, aux_vec, vars->wave_position[0], vars->wave_position[1], vars->wave_position[2]);
                player_vars2 = object->pvars;
                if (self->position[2] > ground_vec[0] && player_vars2->velocity[3] == 0.0f) {
                    vars->player = object;
                    vars->lock_mode = 2;
                    return;
                }
                if (player_vars->is_frozen == 0) {
                    RippleDisturb(g_ripple_surfaces[0], g_ripple_surface_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->command += 1;
                        if (object->command >= 25) {
                            if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != MOBY_NO_GROUP)
                            moby_set_group_command(object->group, object->command);
                    }
                }
                vars->has_burst = 0;
            } else {
                vars->has_burst = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        vars->lock_mode = 1;
    } else {
        vars->lock_mode = 0;
    }
}
