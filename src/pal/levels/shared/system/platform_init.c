#include "common.h"
#include "pal_frames.h"
#include "pvars/snd_emitter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"




/* The level's own rate, read $gp-relative. */
extern float g_platform_rotation_speed_degrees __attribute__((sda));

/* Integer duration counter, in PAL read and written $gp-relative. */
extern int g_snd_emitter_cooldown __attribute__((sda));

/* platform_init_pal, the PAL copy of platform_init: the same C, where the rate constant becomes
   0.0003490659f and the duration gets the 50 Hz scale. */
void platform_init_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    SndEmitterVars *vars = moby->pvars;
    VecQuad rotation[2];
    float seconds;

    if (moby->state != 0)
        return;
    vars->unk_09 = 0;
    vars->unk_08 = 3;
    vars->unk_10 = 0;
    moby->flags &= ~MOBY_IS_TARGET;
    moby_set_state(moby, 2, -1);
    rotation[1] = 0;
    *(float *)&rotation[1] = g_platform_rotation_speed_degrees * 0.0003490659f;
    rotation[0] = rotation[1];
    euler_rotation_basis(vars->local_rotation, rotation);
    seconds = 180.0f / g_platform_rotation_speed_degrees;
    moby->flags |= MOBY_OWN_MATRIX;
    g_snd_emitter_cooldown = PAL_FRAMES(seconds * 60.0f);
    moby_find_nearby_record(moby);
    moby_update_attached_transforms(moby, (char *)vars + 0x30);
    vars->is_silent = 0;
    vars->voice_index = -1;
}
