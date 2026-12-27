#include "common.h"
#include "structs/impact.h"
#include "pvars/beam_to_target.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"

extern char g_beam_piece_data_a[8] __attribute__((sda));
extern char g_beam_piece_data_b[8] __attribute__((sda));
extern int g_beam_piece_param __attribute__((sda));
extern void part_explode_object_into_pieces_pal(char *, void *, void *, void *, int, int, int, int, int, int, int);

/* Finds a nearby object, fires a beam toward it with a sound, then removes itself. (PAL) */
void beam_to_target_update_pal(Moby *self) {
    float beamPoints[2][4] __attribute__((aligned(16)));
    BeamToTargetVars *vars = self->pvars;
    Impact *target;

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        target = (char *)moby_get_hit(self, 0x4010000, 0);
        if (target != 0 && vars->unk_00 == 0) {
            float beamOffset[4] __attribute__((aligned(16)));
            *(VecQuad *)beamOffset = 0;
            beamOffset[0] = 3.0f;
            beamOffset[1] = 3.0f;
            vec_scale_to_length(beamPoints[0], target->push, 8.0f);
            vec_scale_to_length(beamPoints[1], target->push, 18.0f);
            FastVecSub(beamPoints[0], beamPoints[0], beamOffset);
            FastVecAdd(beamPoints[1], beamPoints[1], beamOffset);
            part_explode_object_into_pieces_pal(self, beamPoints, g_beam_piece_data_b, g_beam_piece_data_a, 0xFFFF, 0, g_beam_piece_param, 8, 0xFFFF, 0xFF, 0);
            PlayMobySound(0, 0, self);
            moby_set_state(self, 2, -1);
        }
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        DeleteMoby(self);
        break;
    }
}
