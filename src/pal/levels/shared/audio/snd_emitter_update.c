#include "common.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "pvars/snd_emitter.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern int g_snd_emitter_cooldown __attribute__((sda));
extern void platform_init(void *);
extern void part_spawn_puff_at_moby(void *);
extern void moby_push_nearby_sideways(void *);

/* The level's own sound-emitter update: the kind byte at +0x20 of the object picks the
   work, the shared emitter table at g_sound_state holds the listeners. */
void snd_emitter_update_pal(char *moby)
{
    Moby *self = moby;
    SndEmitterVars *vars;
    unsigned char buf[0x40];

    vars = self->pvars;
    platform_init(moby);

    switch (self->state) {
    case 2:
        if (vars->is_silent == 0)
            return;
        moby_set_state(self, 3, -1);
        vars->cooldown = g_snd_emitter_cooldown;
        break;
    case 1:
        moby_push_nearby_sideways(self);
        if (self->in_view != 0)
            part_spawn_puff_at_moby(self);
        if (vars->is_silent != 0)
            return;
        moby_set_state(self, 4, -1);
        vars->cooldown = g_snd_emitter_cooldown;
        break;
    case 3:
        multiply_matrix3x3(self->rot_rows, vars->local_rotation, self->rot_rows);
        if (vars->cooldown == g_snd_emitter_cooldown)
            PlayMobySound(1, 0, self);
        copy_matrix_rotation(buf, self->rot_rows);
        mat_get_euler_angles(buf, self->rot);
        moby_update_attached_transforms(self, (char *)vars + 0x30);
        moby_push_nearby_sideways(self);
        fast_dec_word_timer(&vars->cooldown);
        if (vars->cooldown == 0)
            moby_set_state(self, 1, -1);
        if (snd_is_voice_playing_for_owner((int)self, vars->voice_index) != 0)
            return;
        vars->voice_index = PlayMobySound(0, 4, self);
        break;
    case 4:
        multiply_matrix3x3(self->rot_rows, vars->local_rotation, self->rot_rows);
        copy_matrix_rotation(buf, self->rot_rows);
        mat_get_euler_angles(buf, self->rot);
        moby_update_attached_transforms(self, (char *)vars + 0x30);
        moby_push_nearby_sideways(self);
        fast_dec_word_timer(&vars->cooldown);
        if (vars->cooldown != 0)
            return;
        if (vars->voice_index != -1) {
            VoicePoolRow *emitter = VOICE_ROW(vars->voice_index);

            if ((int)emitter->voice.moby == (int)self && emitter->voice.state != VOICE_FREE)
                snd_stop_voice(vars->voice_index);
        }
        vars->voice_index = -1;
        moby_set_state(self, 2, -1);
        break;
    }
}
