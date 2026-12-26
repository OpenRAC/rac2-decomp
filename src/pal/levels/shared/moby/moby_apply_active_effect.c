#include "common.h"
#include "pal_units.h"
#include "pvars/tracked.h"
#include "game/moby.h"
#include "vector_math.h"
typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;
typedef struct AnalysisConditionalContext {
    unsigned char prefix_00[0x10];
    float vector_10[4];
    unsigned int field_20;
    unsigned int active_24;
} AnalysisConditionalContext;
extern void part_draw_spinning_billboard_pair_pal(float scale, AnalysisConditionalContext *context,
                                    float *vector, int mode);

/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
void moby_apply_active_effect_pal(AnalysisOwner *owner)
{
    AnalysisConditionalContext *context = owner->context_68;
    if (context->active_24 != 0) {
        part_draw_spinning_billboard_pair_pal(1.0f, context, context->vector_10, 0);
    }
}

#include "structs/moby.h"

/* Per-frame update of an object that follows attached transforms and spins about one axis (PAL: 50 Hz rate). */
void tracked_state_update_pal(unsigned char *moby) {
    Moby *self = moby;
    TrackedVars *state = self->pvars;
    switch (self->state) {
    case 0:
        if (state->tie_group == -1) {
            break;
        }
        {
            unsigned char stamp = 0xFF;
            self->update_dist = stamp;
        }
        BuildObjectAttachmentTransforms(self, (unsigned char *)state + 0x30, 0x64, *(int *)((u8 *)state + 0x4), state->tie_group, -1, 7, 0);
        state->unk_C5A = 1;
        self->state = 1;
        break;
    case 1:
        self->rot[1] = FastAddRotations(
            self->rot[1], state->unk_008 * PAL_SPEED(DEG_PER_SEC(1)));
        moby_update_attached_transforms(self, (unsigned char *)state + 0x30);
        break;
    }
}
