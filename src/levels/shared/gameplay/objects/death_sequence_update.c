#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/particles.h"


extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void SpawnTintedEffects(void *, void *, float, int, int, void *, float, float, unsigned int, float, void *);
/* Required component/range reads do not establish the complete owning allocations. */
extern float g_death_piece_params_a[] SDATA(D_L09_001AF9E0);
extern float g_death_piece_params_b[] SDATA(D_L09_001AF9D8);
extern float g_death_piece_params_c[] SDATA(D_L09_001AF9D0);

/* Death of a three-state object: it picks its animation, waits for the hit, then spawns the
   closing effects and retires itself. */
/* Per-frame update that plays a death sequence in three steps and then removes the object. */
void death_sequence_update(Moby *self)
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
            part_explode_object_into_pieces(effect, g_death_piece_params_a, g_death_piece_params_b, g_death_piece_params_c, 0xFFFF, 0,
                              -1, 0x16, 0xFFFF, 0xFF, 0);
        SpawnExplosion(self->position, 1.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        v.q = 0;
        v.f[2] = PER_SEC(12);
        SpawnTintedEffects(self, self->position, 6.0f, 0x14, 0, &v, 3.0f, 1.5f, 0x80804040, 7.0f, 0);
        DeleteMoby(effect);
        DeleteMoby(self);
        break;
    }
}
