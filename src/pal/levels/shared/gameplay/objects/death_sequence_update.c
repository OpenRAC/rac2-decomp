#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void part_spawn_glow_fade_effects_pal(void *, void *, int, int, void *, unsigned int, void *, float, float, float, float);
extern float g_death_piece_params_a[] SDATA(D_L09_001AF9E0);
extern float g_death_piece_params_b[] SDATA(D_L09_001AF9D8);
extern float g_death_piece_params_c[] SDATA(D_L09_001AF9D0);

/* Death of a three-state object: it picks its animation, waits for the hit, then spawns the
   closing effects and retires itself. */
void death_sequence_update_pal(Moby *self)
{
    Vec4 v;
    u8 *effect;

    switch (self->state) {
    case 0:
        anim_start_immediate(self, 0, math_random_int_below(self->pclass->seqs[0]->nframes));
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (self->oclass == MOBY_CLASS_DEATH_SEQUENCE) {
            if (moby_get_hit(self, 0x4010000, 0)) {
                PlayMobySound(0, 0, self);
                moby_set_state(self, 2, -1);
            }
            self->hit_slot = MOBY_NO_HIT;
        }
        break;
    case 2:
        effect = moby_spawn_child_l00(self, 0x12A1, 0);
        if (effect)
            part_explode_object_into_pieces_pal(effect, g_death_piece_params_a, g_death_piece_params_b, g_death_piece_params_c, 0xFFFF, 0,
                              -1, 0x16, 0xFFFF, 0xFF, 0);
        SpawnExplosion_pal(self->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        v.q = 0;
        v.f[2] = 0.24000001f;
        part_spawn_glow_fade_effects_pal(self, self->position, 0x14, 0, &v, 0x80804040, 0, 6.0f, 3.0f, 1.5f, 7.0f);
        DeleteMoby(effect);
        DeleteMoby(self);
        break;
    }
}
