#include "common.h"
#include "structs/path.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/launched_projectile.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l01 MACRO_ADDR;
extern LevelPath *g_paths_l01[];
extern f32 g_moby_scale_factor_l01 __attribute__((sda));
extern s32 AdvancePointAlongPolyline(u8 *object, u8 *entry, void *out, s32 current, s32 direction, f32 step);

/* Moves a launched projectile along its path, plays its sounds and removes it at the end of the path (PAL: 50 Hz speed). */
void launched_projectile_update_pal(Moby *moby)
{
    LaunchedProjectileVars *vars = moby->pvars;
    u8 *launcher_vars = *(u8 **)((vars->launcher) + 0x68);
    LevelPath *path_table;
    VoicePoolRow *sound_handle;
    f32 move_delta[4];

    moby->scale = moby->pclass->scale * g_moby_scale_factor_l01;
    qcopy(vars->last_position, moby->position);
    path_table = g_paths_l01[vars->path];
    vars->segment =
        AdvancePointAlongPolyline(moby, path_table, moby->position, vars->segment, 1,
                          *(f32 *)(launcher_vars + 0x20) * 0.020000001f);
    if (moby->position[2] < vars->last_position[2]) {
        if (!(vars->flags & 0x80)) {
            PlayMobySound(1, 0, moby);
            vars->flags = vars->flags | 0x80;
        }
        g_moby_pool_start_l01[*(s32 *)(*(u8 **)((vars->launcher) + 0x68) + 0xC)].command = 1;
    }
    sound_handle = VOICE_ROW(vars->sound);
    if ((u8 *)sound_handle->voice.moby != moby || sound_handle->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(0, 4, moby);
    if (vars->segment == path_table->count - 1) {
        g_moby_pool_start_l01[*(s32 *)(*(u8 **)((vars->launcher) + 0x68) + 0xC)].command = 0;
        DeleteMoby(moby);
    } else {
        FastVecSub(move_delta, moby->position, vars->last_position);
        moby_ride_from_poses(&vars->ride, move_delta, moby->rot, moby->rot);
        qcopy(vars->last_position, moby->position);
    }
}
